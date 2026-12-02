//! Serial worker thread: wake, keepalive, auto-reconnect, decoding into shared state.

use std::collections::{BTreeMap, VecDeque};
use std::io::{Read, Write};
use std::sync::mpsc::{Receiver, RecvTimeoutError};
use std::sync::{Arc, Mutex};
use std::time::{Duration, Instant};

use chrono::{DateTime, Local};

use crate::protocol::{self as p, FrameParser, PASS_HZ};
use crate::patients::Patient;
use crate::store::Recorder;

/// Seconds of waveform kept in memory per channel.
pub const KEEP_SECONDS: f64 = 600.0;

#[derive(Clone, Debug, PartialEq)]
pub enum LinkState {
    Disconnected,
    Waking,
    Connected,
    Error(String),
}

pub enum Cmd {
    Connect(String),
    Disconnect,
    /// Start recording for this patient (None = unassigned).
    StartRecording(Option<Patient>),
    StopRecording,
}

#[derive(Default)]
pub struct Channel {
    /// (stream time s, value)
    pub pts: VecDeque<[f64; 2]>,
    /// stream times of flagged samples (cuff events / pleth beat markers)
    pub events: VecDeque<f64>,
    pub last_flags: u8,
    pub samples: u64,
}

#[derive(Clone, Copy)]
pub struct Numeric {
    pub status: u8,
    pub value: i16,
}

#[derive(Clone, Debug, serde::Serialize, serde::Deserialize)]
pub struct NibpReading {
    pub wall: DateTime<Local>,
    pub sys: i16,
    pub dia: i16,
    pub map: i16,
    pub pulse: Option<i16>,
}

#[derive(Default)]
pub struct Stats {
    pub frames: u64,
    pub stream_frames: u64,
    pub dropped_frames: u64,
    pub crc_errors: u64,
    pub bytes: u64,
}

pub struct Live {
    pub state: LinkState,
    pub port: Option<String>,
    pub chans: [Channel; 9], // index = channel number 1..8
    pub t_now: f64,
    pub numerics: BTreeMap<u8, Numeric>,
    pub nibp: Vec<NibpReading>,
    pub stats: Stats,
    pub recording: Option<std::path::PathBuf>,
    /// patient of the recording in progress
    pub recording_patient: Option<Patient>,
    pub messages: VecDeque<String>,
}

impl Default for Live {
    fn default() -> Self {
        Self {
            state: LinkState::Disconnected,
            port: None,
            chans: Default::default(),
            t_now: 0.0,
            numerics: BTreeMap::new(),
            nibp: Vec::new(),
            stats: Stats::default(),
            recording: None,
            recording_patient: None,
            messages: VecDeque::new(),
        }
    }
}

impl Live {
    pub fn note(&mut self, s: impl Into<String>) {
        let s = format!("{} {}", Local::now().format("%H:%M:%S"), s.into());
        if self.messages.len() >= 50 {
            self.messages.pop_front();
        }
        self.messages.push_back(s);
    }

    /// Valid numeric value, if any.
    pub fn num(&self, code: u8) -> Option<i16> {
        self.numerics.get(&code).filter(|n| p::status_valid(n.status)).map(|n| n.value)
    }

    fn reset_stream(&mut self) {
        self.chans = Default::default();
        self.t_now = 0.0;
        self.numerics.clear();
        self.stats = Stats::default();
    }
}

pub type Shared = Arc<Mutex<Live>>;

/// Spawn the worker; `repaint` is called whenever new data has arrived.
pub fn spawn(live: Shared, rx: Receiver<Cmd>, repaint: impl Fn() + Send + 'static) {
    std::thread::Builder::new()
        .name("acuity-link".into())
        .spawn(move || Worker::new(live, rx, Box::new(repaint)).run())
        .expect("spawn link thread");
}

struct Worker {
    live: Shared,
    rx: Receiver<Cmd>,
    repaint: Box<dyn Fn() + Send>,
    port: Option<Box<dyn serialport::SerialPort>>,
    port_name: String,
    parser: FrameParser,
    connected: bool,
    last_tx_wake: Instant,
    last_keepalive: Instant,
    last_rx_frame: Instant,
    frame_idx: u64,
    last_seq: Option<u8>,
    recorder: Option<Recorder>,
    want_recording: bool,
    record_patient: Option<Patient>,
    last_nibp_status: u8,
}

impl Worker {
    fn new(live: Shared, rx: Receiver<Cmd>, repaint: Box<dyn Fn() + Send>) -> Self {
        let now = Instant::now();
        Self {
            live,
            rx,
            repaint,
            port: None,
            port_name: String::new(),
            parser: FrameParser::default(),
            connected: false,
            last_tx_wake: now - Duration::from_secs(10),
            last_keepalive: now,
            last_rx_frame: now,
            frame_idx: 0,
            last_seq: None,
            recorder: None,
            want_recording: false,
            record_patient: None,
            last_nibp_status: 0,
        }
    }

    fn set_state(&self, s: LinkState) {
        let mut l = self.live.lock().unwrap();
        if l.state != s {
            let msg = format!("link: {s:?}");
            l.state = s;
            l.note(msg);
        }
        (self.repaint)();
    }

    fn run(mut self) {
        let mut buf = vec![0u8; 4096];
        let mut frames = Vec::new();
        loop {
            // commands (block when idle)
            let cmd = if self.port.is_none() {
                match self.rx.recv_timeout(Duration::from_millis(200)) {
                    Ok(c) => Some(c),
                    Err(RecvTimeoutError::Timeout) => None,
                    Err(RecvTimeoutError::Disconnected) => return,
                }
            } else {
                self.rx.try_recv().ok()
            };
            if let Some(c) = cmd {
                self.handle(c);
                continue;
            }
            if self.port.is_none() {
                continue;
            }

            let now = Instant::now();
            // keep the session up / (re)wake
            if self.connected {
                if now.duration_since(self.last_keepalive) >= Duration::from_secs(1) {
                    self.write(&p::keepalive());
                    self.last_keepalive = now;
                }
                if now.duration_since(self.last_rx_frame) > Duration::from_secs(3) {
                    self.connected = false;
                    self.set_state(LinkState::Waking);
                }
            } else if now.duration_since(self.last_tx_wake) >= Duration::from_secs(1) {
                self.write(&p::WAKE);
                self.write(&p::keepalive()); // answered too if the device is still framed
                self.last_tx_wake = now;
            }

            // read only what is buffered (blocking reads can hang on Prolific drivers)
            let n = match self.port.as_mut().unwrap().bytes_to_read() {
                Ok(n) => n as usize,
                Err(e) => {
                    self.fail(format!("read: {e}"));
                    continue;
                }
            };
            if n == 0 {
                std::thread::sleep(Duration::from_millis(4));
                continue;
            }
            let n = n.min(buf.len());
            let got = match self.port.as_mut().unwrap().read(&mut buf[..n]) {
                Ok(k) => k,
                Err(e) if e.kind() == std::io::ErrorKind::TimedOut => 0,
                Err(e) => {
                    self.fail(format!("read: {e}"));
                    continue;
                }
            };
            frames.clear();
            self.parser.feed(&buf[..got], &mut frames);
            if !frames.is_empty() {
                self.last_rx_frame = now;
                if !self.connected {
                    self.connected = true;
                    self.last_seq = None;
                    self.write(&p::enable_channels(0xFF));
                    self.write(&p::keepalive());
                    self.last_keepalive = now;
                    self.set_state(LinkState::Connected);
                }
                self.process(&frames, got); // the UI ticker redraws while connected
            }
        }
    }

    fn handle(&mut self, c: Cmd) {
        match c {
            Cmd::Connect(name) => {
                self.close();
                match serialport::new(&name, 38400)
                    .timeout(Duration::from_millis(20))
                    .open()
                {
                    Ok(mut port) => {
                        let _ = port.write_data_terminal_ready(true);
                        let _ = port.write_request_to_send(true);
                        let _ = port.clear(serialport::ClearBuffer::All);
                        self.port = Some(port);
                        self.port_name = name.clone();
                        self.parser = FrameParser::default();
                        self.connected = false;
                        self.frame_idx = 0;
                        self.last_seq = None;
                        self.last_tx_wake = Instant::now() - Duration::from_secs(10);
                        {
                            let mut l = self.live.lock().unwrap();
                            l.reset_stream();
                            l.port = Some(name);
                        }
                        self.set_state(LinkState::Waking);
                        if self.want_recording {
                            self.start_recording();
                        }
                    }
                    Err(e) => self.set_state(LinkState::Error(format!("open {name}: {e}"))),
                }
            }
            Cmd::Disconnect => {
                self.close();
                self.set_state(LinkState::Disconnected);
            }
            Cmd::StartRecording(patient) => {
                if self.recorder.is_none() {
                    self.record_patient = patient;
                }
                self.want_recording = true;
                self.start_recording();
            }
            Cmd::StopRecording => {
                self.want_recording = false;
                self.stop_recording();
            }
        }
    }

    fn start_recording(&mut self) {
        if self.recorder.is_some() {
            return;
        }
        match Recorder::create(&self.port_name, self.record_patient.as_ref()) {
            Ok(r) => {
                let mut l = self.live.lock().unwrap();
                let who = self.record_patient.as_ref().map_or("unassigned".to_string(), |p| p.name.clone());
                l.note(format!("recording ({who}) to {}", r.dir.display()));
                l.recording = Some(r.dir.clone());
                l.recording_patient = self.record_patient.clone();
                self.recorder = Some(r);
            }
            Err(e) => self.live.lock().unwrap().note(format!("recording failed: {e}")),
        }
        (self.repaint)();
    }

    fn stop_recording(&mut self) {
        if let Some(r) = self.recorder.take() {
            let dir = r.dir.clone();
            let res = r.finish();
            let mut l = self.live.lock().unwrap();
            l.recording = None;
            l.recording_patient = None;
            match res {
                Ok(()) => l.note(format!("saved {}", dir.display())),
                Err(e) => l.note(format!("saving failed: {e}")),
            }
        }
        (self.repaint)();
    }

    fn close(&mut self) {
        if self.port.is_some() {
            self.stop_recording();
        }
        self.port = None;
        self.connected = false;
    }

    fn fail(&mut self, msg: String) {
        self.close();
        self.set_state(LinkState::Error(msg));
    }

    fn write(&mut self, data: &[u8]) {
        if let Some(port) = self.port.as_mut() {
            if let Err(e) = port.write_all(data) {
                if e.kind() != std::io::ErrorKind::TimedOut {
                    self.fail(format!("write: {e}"));
                }
            }
        }
    }

    fn process(&mut self, frames: &[Vec<u8>], nbytes: usize) {
        let live = self.live.clone();
        let mut l = live.lock().unwrap();
        l.stats.bytes += nbytes as u64;
        l.stats.crc_errors = self.parser.crc_errors;
        for f in frames {
            l.stats.frames += 1;
            match f[0] {
                0x35 => self.stream(&mut l, f),
                0x24 | 0x34 => self.numerics(&mut l, f),
                _ => {}
            }
        }
    }

    fn stream(&mut self, l: &mut Live, f: &[u8]) {
        let seq = f[1];
        let delta = match self.last_seq {
            Some(s) => seq.wrapping_sub(s) as u64,
            None => 1,
        };
        if delta > 1 && delta < 128 {
            l.stats.dropped_frames += delta - 1;
        }
        if delta >= 128 {
            // a resync or an unexpected jump: just continue the timeline
            self.frame_idx += 1;
        } else {
            self.frame_idx += delta;
        }
        self.last_seq = Some(seq);
        l.stats.stream_frames += 1;
        let frame_idx = self.frame_idx;
        let rec = &mut self.recorder;
        let mut t_max = l.t_now;
        p::decode_stream(f, |r| {
            let pass = (frame_idx * 2 + r.half as u64) as f64;
            let n = r.samples.len() as f64;
            let ch = &mut l.chans[r.ch as usize];
            for (k, &(v, fl)) in r.samples.iter().enumerate() {
                let t = (pass + k as f64 / n) / PASS_HZ;
                ch.pts.push_back([t, v as f64]);
                if fl & p::F_EVENT != 0 {
                    ch.events.push_back(t);
                }
                ch.last_flags = fl;
                t_max = t_max.max(t);
                if let Some(rec) = rec.as_mut() {
                    rec.sample(r.ch, t, v, fl);
                }
            }
            ch.samples += r.samples.len() as u64;
        });
        l.t_now = t_max;
        let cutoff = t_max - KEEP_SECONDS;
        for ch in l.chans.iter_mut() {
            while ch.pts.front().is_some_and(|p| p[0] < cutoff) {
                ch.pts.pop_front();
            }
            while ch.events.front().is_some_and(|&t| t < cutoff) {
                ch.events.pop_front();
            }
        }
    }

    fn numerics(&mut self, l: &mut Live, f: &[u8]) {
        let wall = Local::now();
        let items = p::decode_numerics(f);
        for &(code, status, value) in &items {
            l.numerics.insert(code, Numeric { status, value });
        }
        if let Some(rec) = self.recorder.as_mut() {
            rec.numerics(l.t_now, wall, &items);
        }
        // a new NIBP result = item 02 status edge into "fresh" (0xDC)
        if let Some(&(_, st, _)) = items.iter().find(|i| i.0 == 0x02) {
            let fresh = p::status_fresh(st);
            if fresh && !p::status_fresh(self.last_nibp_status) {
                if let (Some(sys), Some(dia), Some(map)) = (l.num(0x02), l.num(0x03), l.num(0x04)) {
                    let r = NibpReading { wall, sys, dia, map, pulse: l.num(0x10) };
                    l.note(format!("NIBP {sys}/{dia} ({map})"));
                    if let Some(rec) = self.recorder.as_mut() {
                        rec.nibp(&r);
                    }
                    l.nibp.push(r);
                }
            }
            self.last_nibp_status = st;
        }
    }
}
