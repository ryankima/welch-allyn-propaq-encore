//! Session recording.
//!
//! <Documents>/PropaqMonitor/sessions/<YYYY-MM-DD_HH-MM-SS>/
//!   meta.json          session info
//!   wave_chN.bin       per sample: f64 LE stream time (s) + f32 LE value
//!   events.csv         ch,t  (cuff bit-14 events, pleth beat markers)
//!   numerics.jsonl     one line per group-4 report: {"t","wall","items":[[code,status,value],..]}
//!   nibp.jsonl         one line per NIBP result
//!   healthkit.json     written when the recording stops (see health.rs)

use std::fs::{self, File};
use std::io::{self, BufWriter, Write};
use std::path::PathBuf;
use std::time::{Duration, Instant};

use chrono::{DateTime, Local};
use serde_json::json;

use crate::link::NibpReading;
use crate::patients::Patient;
use crate::protocol::{self as p, PASS_HZ};

pub fn base_dir() -> PathBuf {
    dirs::document_dir().unwrap_or_else(|| PathBuf::from(".")).join("PropaqMonitor")
}

/// Where Health exports go for the iPhone app (ios/PropaqHealth) to pick up.
///
/// 1. `PROPAQ_OUTBOX` if set.
/// 2. iCloud Drive, if this machine has it: `PropaqMonitor/health_outbox` inside
///    `%USERPROFILE%\iCloudDrive` (iCloud for Windows) or
///    `~/Library/Mobile Documents/com~apple~CloudDocs` (macOS).
/// 3. `Documents/PropaqMonitor/health_outbox`.
pub fn outbox_dir() -> PathBuf {
    if let Some(p) = std::env::var_os("PROPAQ_OUTBOX").filter(|p| !p.is_empty()) {
        return PathBuf::from(p);
    }
    if let Some(home) = dirs::home_dir() {
        for icloud in [home.join("iCloudDrive"), home.join("Library/Mobile Documents/com~apple~CloudDocs")] {
            if icloud.is_dir() {
                return icloud.join("PropaqMonitor").join("health_outbox");
            }
        }
    }
    base_dir().join("health_outbox")
}

pub struct Recorder {
    pub dir: PathBuf,
    waves: [Option<BufWriter<File>>; 9],
    events: BufWriter<File>,
    numerics: BufWriter<File>,
    nibp: BufWriter<File>,
    last_flush: Instant,
    err: Option<io::Error>,
}

impl Recorder {
    pub fn create(port: &str, patient: Option<&Patient>) -> io::Result<Self> {
        let start = Local::now();
        let dir = base_dir().join("sessions").join(start.format("%Y-%m-%d_%H-%M-%S").to_string());
        fs::create_dir_all(&dir)?;
        let meta = json!({
            "app": concat!("propaq_monitor ", env!("CARGO_PKG_VERSION")),
            "device": "Welch Allyn Propaq Encore (AcuityLink)",
            "port": port,
            "patient": patient,
            "start_local": start.to_rfc3339(),
            "pass_hz": PASS_HZ,
            "wave_format": "wave_chN.bin: repeated {f64 LE stream time s, f32 LE value}",
            "channels": {
                "1": {"name": "ECG", "unit": "raw counts (scale unverified)"},
                "5": {"name": "NIBP cuff", "unit": "mmHg"},
                "6": {"name": "SpO2 pleth", "unit": "raw 0..255"}
            }
        });
        fs::write(dir.join("meta.json"), serde_json::to_vec_pretty(&meta)?)?;
        let open = |n: &str| File::create(dir.join(n)).map(BufWriter::new);
        let mut events = open("events.csv")?;
        writeln!(events, "ch,t")?;
        Ok(Self {
            waves: Default::default(),
            events,
            numerics: open("numerics.jsonl")?,
            nibp: open("nibp.jsonl")?,
            dir,
            last_flush: Instant::now(),
            err: None,
        })
    }

    fn keep(&mut self, r: io::Result<()>) {
        if let Err(e) = r {
            self.err.get_or_insert(e);
        }
    }

    pub fn sample(&mut self, ch: u8, t: f64, v: f32, flags: u8) {
        let ch = ch as usize;
        if ch >= self.waves.len() {
            return;
        }
        if self.waves[ch].is_none() {
            match File::create(self.dir.join(format!("wave_ch{ch}.bin"))) {
                Ok(f) => self.waves[ch] = Some(BufWriter::with_capacity(64 * 1024, f)),
                Err(e) => return self.keep(Err(e)),
            }
        }
        let w = self.waves[ch].as_mut().unwrap();
        let mut rec = [0u8; 12];
        rec[..8].copy_from_slice(&t.to_le_bytes());
        rec[8..].copy_from_slice(&v.to_le_bytes());
        let r = w.write_all(&rec);
        self.keep(r);
        if flags & p::F_EVENT != 0 {
            let r = writeln!(self.events, "{ch},{t:.4}");
            self.keep(r);
        }
    }

    pub fn numerics(&mut self, t: f64, wall: DateTime<Local>, items: &[(u8, u8, i16)]) {
        let line = json!({"t": (t * 1000.0).round() / 1000.0, "wall": wall.to_rfc3339(), "items": items});
        let r = writeln!(self.numerics, "{line}");
        self.keep(r);
        if self.last_flush.elapsed() > Duration::from_secs(2) {
            self.flush();
        }
    }

    pub fn nibp(&mut self, r: &NibpReading) {
        let res = serde_json::to_string(r)
            .map_err(io::Error::other)
            .and_then(|s| writeln!(self.nibp, "{s}"));
        self.keep(res);
        self.flush();
    }

    fn flush(&mut self) {
        self.last_flush = Instant::now();
        let mut res = Ok(());
        for w in self.waves.iter_mut().flatten() {
            res = res.and(w.flush());
        }
        res = res.and(self.events.flush()).and(self.numerics.flush()).and(self.nibp.flush());
        self.keep(res);
    }

    /// Flush everything and write the Health export (session dir + outbox).
    pub fn finish(mut self) -> io::Result<()> {
        self.flush();
        if let Some(e) = self.err.take() {
            return Err(e);
        }
        let dir = self.dir.clone();
        drop(self);
        crate::health::export_session(&dir).map(|_| ())
    }
}
