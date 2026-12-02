//! Propaq Monitor: live waveforms + numerics from a Propaq Encore over AcuityLink.

#![cfg_attr(not(debug_assertions), windows_subsystem = "windows")]

mod health;
mod link;
mod patients;
mod protocol;
mod relay;
mod store;

use std::collections::VecDeque;
use std::sync::mpsc::{self, Sender};
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::{Arc, Mutex};
use std::time::Duration;

use eframe::egui::{self, Color32, RichText};
use egui_plot::{Line, MarkerShape, Plot, Points};

use link::{Cmd, LinkState, NibpReading};
use protocol as p;

const ECG_COLOR: Color32 = Color32::from_rgb(0, 230, 118);
const PLETH_COLOR: Color32 = Color32::from_rgb(0, 200, 255);
const CUFF_COLOR: Color32 = Color32::from_rgb(255, 214, 0);
const OTHER_COLOR: Color32 = Color32::from_rgb(220, 120, 255);
const DIM: Color32 = Color32::from_gray(110);
/// Redraw requests per second while streaming. egui draws one extra frame per
/// request, so 30 gives about 60 fps on screen.
const UI_TICK_HZ: u64 = 30;

fn color_for(ch: u8) -> Color32 {
    match ch {
        p::CH_ECG => ECG_COLOR,
        p::CH_PLETH => PLETH_COLOR,
        p::CH_CUFF => CUFF_COLOR,
        _ => OTHER_COLOR,
    }
}

/// Points of `pts` within [t0, t1], min/max-decimated to about `max_pts`.
fn window_points(pts: &VecDeque<[f64; 2]>, t0: f64, t1: f64, max_pts: usize) -> Vec<[f64; 2]> {
    let a = pts.partition_point(|q| q[0] < t0).saturating_sub(1);
    let b = pts.partition_point(|q| q[0] <= t1);
    let n = b.saturating_sub(a);
    if n <= max_pts {
        return pts.range(a..b).copied().collect();
    }
    let buckets = (max_pts / 2).max(1);
    let mut out = Vec::with_capacity(buckets * 2);
    let mut i = a;
    for k in 0..buckets {
        let end = a + (n * (k + 1)) / buckets;
        if end <= i {
            continue;
        }
        let (mut lo, mut hi) = (pts[i], pts[i]);
        for q in pts.range(i..end) {
            if q[1] < lo[1] {
                lo = *q;
            }
            if q[1] > hi[1] {
                hi = *q;
            }
        }
        if lo[0] <= hi[0] {
            out.extend([lo, hi]);
        } else {
            out.extend([hi, lo]);
        }
        i = end;
    }
    out
}

struct Wave {
    ch: u8,
    pts: Vec<[f64; 2]>,
    events: Vec<[f64; 2]>,
}

/// Everything the UI needs from one frame, copied out under a short lock.
struct Snapshot {
    state: LinkState,
    waves: Vec<Wave>,
    hr: Option<i16>,
    spo2: Option<i16>,
    spo2_pr: Option<i16>,
    nibp: Option<(i16, i16, i16)>,
    nibp_pr: Option<i16>,
    nibp_hist: Vec<NibpReading>,
    cuff_active: Option<f64>,
    others: Vec<(u8, i16)>,
    stream_frames: u64,
    dropped: u64,
    crc: u64,
    recording: Option<std::path::PathBuf>,
    recording_patient: Option<patients::Patient>,
    messages: Vec<String>,
}

struct MonitorApp {
    live: link::Shared,
    tx: Sender<Cmd>,
    ports: Vec<(String, String)>,
    port: String,
    window_s: f64,
    frozen: bool,
    disp_t: f64,
    last_frames: (f64, u64),
    frame_rate: f64,
    ui_frames: u32,
    ui_fps: f64,
    animating: Arc<AtomicBool>,
    roster: patients::Roster,
    new_patient: String,
    show_patients: bool,
}

impl MonitorApp {
    fn new(cc: &eframe::CreationContext<'_>, autoconnect: Option<String>) -> Self {
        cc.egui_ctx.set_visuals(egui::Visuals::dark());
        let live: link::Shared = Arc::new(Mutex::new(link::Live::default()));
        let (tx, rx) = mpsc::channel();
        let ctx = cc.egui_ctx.clone();
        link::spawn(live.clone(), rx, move || ctx.request_repaint());
        let ctx = cc.egui_ctx.clone();
        relay::spawn(live.clone(), move || ctx.request_repaint());
        // fixed-rate redraw while streaming; the worker only wakes the UI on state changes
        let animating = Arc::new(AtomicBool::new(false));
        {
            let (ctx, animating) = (cc.egui_ctx.clone(), animating.clone());
            std::thread::Builder::new()
                .name("ui-ticker".into())
                .spawn(move || loop {
                    std::thread::sleep(Duration::from_millis(1000 / UI_TICK_HZ));
                    if animating.load(Ordering::Relaxed) {
                        ctx.request_repaint();
                    }
                })
                .expect("spawn ticker");
        }
        let mut app = Self {
            live,
            tx,
            ports: Vec::new(),
            port: String::new(),
            window_s: 10.0,
            frozen: false,
            disp_t: 0.0,
            last_frames: (0.0, 0),
            frame_rate: 0.0,
            ui_frames: 0,
            ui_fps: 0.0,
            animating,
            roster: patients::Roster::load(),
            new_patient: String::new(),
            show_patients: false,
        };
        app.refresh_ports();
        if let Some(port) = autoconnect {
            app.port = port.clone();
            let _ = app.tx.send(Cmd::Connect(port));
        }
        app
    }

    fn refresh_ports(&mut self) {
        self.ports = serialport::available_ports()
            .unwrap_or_default()
            .into_iter()
            .map(|pi| {
                let desc = match &pi.port_type {
                    serialport::SerialPortType::UsbPort(u) => {
                        u.product.clone().unwrap_or_else(|| "USB serial".into())
                    }
                    _ => String::new(),
                };
                (pi.port_name, desc)
            })
            .collect();
        if !self.ports.iter().any(|(n, _)| *n == self.port) {
            // prefer a USB adapter
            self.port = self
                .ports
                .iter()
                .find(|(_, d)| !d.is_empty())
                .or(self.ports.last())
                .map(|(n, _)| n.clone())
                .unwrap_or_default();
        }
    }

    fn snapshot(&self, t0: f64, t1: f64, max_pts: usize) -> Snapshot {
        let l = self.live.lock().unwrap();
        let mut waves = Vec::new();
        for ch in [p::CH_ECG, p::CH_PLETH, p::CH_CUFF, 2, 3, 4, 7, 8] {
            let c = &l.chans[ch as usize];
            let fixed = matches!(ch, p::CH_ECG | p::CH_PLETH | p::CH_CUFF);
            if !fixed && c.samples == 0 {
                continue;
            }
            let pts = window_points(&c.pts, t0, t1, max_pts);
            let a = c.events.partition_point(|&t| t < t0);
            let events = c
                .events
                .range(a..)
                .filter(|&&t| t <= t1)
                .filter_map(|&t| {
                    let i = c.pts.partition_point(|q| q[0] < t);
                    c.pts.get(i).map(|q| [t, q[1]])
                })
                .collect();
            waves.push(Wave { ch, pts, events });
        }
        let cuff = &l.chans[p::CH_CUFF as usize];
        let cuff_active = (cuff.last_flags & p::F_CUFF_ACTIVE != 0)
            .then(|| cuff.pts.back().map(|q| q[1]))
            .flatten();
        let nibp = match (l.num(0x02), l.num(0x03), l.num(0x04)) {
            (Some(s), Some(d), Some(m)) => Some((s, d, m)),
            _ => None,
        };
        let others = l
            .numerics
            .iter()
            .filter(|(c, n)| p::numeric_name(**c).is_none() && p::status_valid(n.status))
            .map(|(c, n)| (*c, n.value))
            .collect();
        Snapshot {
            state: l.state.clone(),
            waves,
            hr: l.num(0x01),
            spo2: l.num(0x0E),
            spo2_pr: l.num(0x0F),
            nibp,
            nibp_pr: l.num(0x10),
            nibp_hist: l.nibp.iter().rev().take(12).cloned().collect(),
            cuff_active,
            others,
            stream_frames: l.stats.stream_frames,
            dropped: l.stats.dropped_frames,
            crc: l.stats.crc_errors,
            recording: l.recording.clone(),
            recording_patient: l.recording_patient.clone(),
            messages: l.messages.iter().rev().take(8).cloned().collect(),
        }
    }

    fn top_bar(&mut self, ui: &mut egui::Ui, s: &Snapshot) {
        ui.horizontal(|ui| {
            let busy = !matches!(s.state, LinkState::Disconnected | LinkState::Error(_));
            ui.add_enabled_ui(!busy, |ui| {
                egui::ComboBox::from_id_salt("port")
                    .selected_text(if self.port.is_empty() { "no port" } else { &self.port })
                    .show_ui(ui, |ui| {
                        for (n, d) in &self.ports {
                            let label = if d.is_empty() { n.clone() } else { format!("{n}  {d}") };
                            ui.selectable_value(&mut self.port, n.clone(), label);
                        }
                    });
                if ui.button("⟳").on_hover_text("Refresh ports").clicked() {
                    self.refresh_ports();
                }
            });
            if busy {
                if ui.button("Disconnect").clicked() {
                    let _ = self.tx.send(Cmd::Disconnect);
                }
            } else if ui.add_enabled(!self.port.is_empty(), egui::Button::new("Connect")).clicked() {
                let _ = self.tx.send(Cmd::Connect(self.port.clone()));
            }
            let (txt, col) = match &s.state {
                LinkState::Disconnected => ("● disconnected".to_string(), DIM),
                LinkState::Waking => ("● waking monitor…".to_string(), CUFF_COLOR),
                LinkState::Connected => ("● connected".to_string(), ECG_COLOR),
                LinkState::Error(e) => (format!("● {e}"), Color32::LIGHT_RED),
            };
            ui.label(RichText::new(txt).color(col));
            ui.separator();

            let rec = s.recording.is_some();
            ui.label("Patient");
            if rec {
                // fixed for the whole recording
                let name = s.recording_patient.as_ref().map_or("Unassigned", |p| p.name.as_str());
                ui.label(RichText::new(name).strong());
            } else {
                let current = self.roster.selected_patient().map_or("Unassigned".to_string(), |p| p.name.clone());
                let mut sel = self.roster.selected.clone();
                egui::ComboBox::from_id_salt("patient")
                    .selected_text(current)
                    .show_ui(ui, |ui| {
                        ui.selectable_value(&mut sel, None, "Unassigned");
                        for p in &self.roster.patients {
                            ui.selectable_value(&mut sel, Some(p.id.clone()), p.name.as_str());
                        }
                    })
                    .response
                    .on_hover_text(
                        "Saved with the recording. The iPhone app sends only its owner's sessions to Apple Health. \
                         Unassigned sessions wait for review on the phone.",
                    );
                if sel != self.roster.selected {
                    self.roster.selected = sel;
                    self.save_roster();
                }
                if ui.button("Patients…").clicked() {
                    self.show_patients = true;
                }
            }
            let label = if rec { "■ Stop recording" } else { "● Record" };
            let btn = egui::Button::new(RichText::new(label).color(if rec { Color32::LIGHT_RED } else { Color32::WHITE }));
            if ui.add(btn).clicked() {
                let cmd = if rec {
                    Cmd::StopRecording
                } else {
                    Cmd::StartRecording(self.roster.selected_patient().cloned())
                };
                let _ = self.tx.send(cmd);
            }
            if ui.button("Open data folder").clicked() {
                let dir = store::base_dir();
                let _ = std::fs::create_dir_all(&dir);
                let _ = std::process::Command::new("explorer").arg(dir).spawn();
            }
            ui.separator();
            ui.label("Window");
            ui.add(egui::Slider::new(&mut self.window_s, 3.0..=60.0).suffix(" s").logarithmic(true));
            ui.checkbox(&mut self.frozen, "Freeze");
            ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                ui.label(
                    RichText::new(format!(
                        "{:.1} frames/s · {:.0} fps · dropped {} · CRC err {}",
                        self.frame_rate, self.ui_fps, s.dropped, s.crc
                    ))
                    .color(DIM),
                );
            });
        });
    }

    fn numerics_panel(&self, ui: &mut egui::Ui, s: &Snapshot) {
        let big = |v: Option<i16>| v.map(|x| x.to_string()).unwrap_or_else(|| "--".into());
        let block = |ui: &mut egui::Ui, title: &str, value: String, unit: &str, col: Color32| {
            ui.label(RichText::new(title).color(col).size(14.0));
            ui.horizontal(|ui| {
                ui.label(RichText::new(value).color(col).size(54.0).strong());
                ui.label(RichText::new(unit).color(col).size(14.0));
            });
            ui.add_space(6.0);
        };
        block(ui, "HR", big(s.hr), "bpm", ECG_COLOR);
        block(ui, "SpO2", big(s.spo2), "%", PLETH_COLOR);
        ui.label(RichText::new(format!("pulse {}", big(s.spo2_pr))).color(PLETH_COLOR));
        ui.add_space(10.0);

        ui.label(RichText::new("NIBP").color(CUFF_COLOR).size(14.0));
        if let Some(c) = s.cuff_active {
            ui.label(RichText::new(format!("cuff {c:.0}")).color(CUFF_COLOR).size(40.0).strong());
            ui.label(RichText::new("measuring…").color(CUFF_COLOR));
        } else {
            let txt = s.nibp.map(|(a, b, _)| format!("{a}/{b}")).unwrap_or_else(|| "--/--".into());
            ui.label(RichText::new(txt).color(CUFF_COLOR).size(46.0).strong());
            let mut sub = String::new();
            if let Some((_, _, m)) = s.nibp {
                sub += &format!("mean {m}  ");
            }
            if let Some(pr) = s.nibp_pr {
                sub += &format!("pulse {pr}");
            }
            ui.label(RichText::new(sub).color(CUFF_COLOR));
        }
        ui.add_space(8.0);
        if !s.nibp_hist.is_empty() {
            ui.label(RichText::new("NIBP this session").color(DIM));
            for r in &s.nibp_hist {
                ui.label(format!("{}  {}/{} ({})", r.wall.format("%H:%M"), r.sys, r.dia, r.map));
            }
        }
        if !s.others.is_empty() {
            ui.add_space(8.0);
            ui.label(RichText::new("Other numerics").color(DIM));
            for (c, v) in &s.others {
                ui.label(format!("item {c:02X}: {v}"));
            }
        }
        ui.with_layout(egui::Layout::bottom_up(egui::Align::Min), |ui| {
            for m in &s.messages {
                ui.label(RichText::new(m).color(DIM).small());
            }
            if let Some(d) = &s.recording {
                ui.label(RichText::new(format!("recording → {}", d.display())).color(Color32::LIGHT_RED).small());
            }
        });
    }

    fn plots(&self, ui: &mut egui::Ui, s: &Snapshot, t0: f64, t1: f64) {
        let n = s.waves.len().max(1);
        let gap = 4.0;
        let h = ((ui.available_height() - gap * n as f32) / n as f32).max(60.0);
        for (idx, w) in s.waves.iter().enumerate() {
            let col = color_for(w.ch);
            let (mut lo, mut hi) = w
                .pts
                .iter()
                .filter(|q| q[0] >= t0)
                .fold((f64::INFINITY, f64::NEG_INFINITY), |(a, b), q| (a.min(q[1]), b.max(q[1])));
            if w.ch == p::CH_CUFF {
                lo = 0.0;
                hi = if hi.is_finite() { hi.max(200.0) } else { 200.0 };
            } else if !lo.is_finite() {
                (lo, hi) = (0.0, 1.0);
            } else if hi - lo < 1.0 {
                (lo, hi) = (lo - 1.0, hi + 1.0);
            }
            let pad = (hi - lo) * 0.08;
            let last = idx + 1 == s.waves.len();
            let unit = match w.ch {
                p::CH_CUFF => "mmHg",
                p::CH_PLETH => "raw",
                _ => "raw counts",
            };
            let name = p::channel_name(w.ch);
            let has = !w.pts.is_empty();
            Plot::new(("wave", w.ch))
                .height(h)
                .allow_drag(false)
                .allow_zoom(false)
                .allow_scroll(false)
                .allow_boxed_zoom(false)
                .allow_double_click_reset(false)
                .show_x(false)
                .show_y(true)
                .show_axes([last, true])
                .y_axis_min_width(44.0)
                .x_axis_formatter(move |m, _| format!("{:.0}s", m.value - t1))
                .show(ui, |pu| {
                    pu.set_plot_bounds_x(t0..=t1);
                    pu.set_plot_bounds_y((lo - pad)..=(hi + pad));
                    pu.line(Line::new(name, w.pts.clone()).color(col).width(1.5));
                    if !w.events.is_empty() {
                        pu.points(
                            Points::new("events", w.events.clone())
                                .shape(MarkerShape::Down)
                                .radius(4.0)
                                .color(Color32::LIGHT_RED),
                        );
                    }
                    let label = if has { format!("{name}  ({unit})") } else { format!("{name}  (no signal)") };
                    pu.text(
                        egui_plot::Text::new(
                            "label",
                            egui_plot::PlotPoint::new(t0 + (t1 - t0) * 0.005, hi + pad * 0.5),
                            RichText::new(label).color(col).size(13.0),
                        )
                        .anchor(egui::Align2::LEFT_TOP),
                    );
                });
            ui.add_space(gap);
        }
    }
}

impl MonitorApp {
    fn save_roster(&mut self) {
        for p in &mut self.roster.patients {
            if p.name.trim().is_empty() {
                p.name = "Unnamed".into();
            }
        }
        if let Err(e) = self.roster.save() {
            self.live.lock().unwrap().note(format!("couldn't save patients: {e}"));
        }
    }

    fn patients_window(&mut self, ctx: &egui::Context) {
        let mut open = true;
        let mut changed = false;
        let mut remove: Option<String> = None;
        egui::Window::new("Patients")
            .open(&mut open)
            .collapsible(false)
            .resizable(false)
            .show(ctx, |ui| {
                ui.label(
                    RichText::new(
                        "The patient selected when you press Record is saved with the session.\n\
                         On the iPhone, only the sessions of the patient set as the phone's owner go to Apple Health.",
                    )
                    .small()
                    .color(DIM),
                );
                ui.separator();
                egui::Grid::new("patients_grid").num_columns(2).striped(true).show(ui, |ui| {
                    for p in &mut self.roster.patients {
                        if ui.text_edit_singleline(&mut p.name).lost_focus() {
                            changed = true;
                        }
                        if ui.small_button("Remove").on_hover_text("Past recordings keep their patient").clicked() {
                            remove = Some(p.id.clone());
                        }
                        ui.end_row();
                    }
                });
                ui.horizontal(|ui| {
                    let r = ui.add(egui::TextEdit::singleline(&mut self.new_patient).hint_text("New patient name"));
                    let enter = r.lost_focus() && ui.input(|i| i.key_pressed(egui::Key::Enter));
                    if ui.button("Add").clicked() || enter {
                        if let Some(id) = self.roster.add(&self.new_patient) {
                            self.roster.selected = Some(id);
                            self.new_patient.clear();
                            changed = true;
                        }
                    }
                });
            });
        if let Some(id) = remove {
            self.roster.remove(&id);
            changed = true;
        }
        if changed {
            self.save_roster();
        }
        self.show_patients = open;
    }
}

impl eframe::App for MonitorApp {
    fn update(&mut self, ctx: &egui::Context, _frame: &mut eframe::Frame) {
        // smooth scrolling: advance at wall-clock speed, never past the newest data
        let t_now = self.live.lock().unwrap().t_now;
        if !self.frozen {
            let dt = ctx.input(|i| i.stable_dt).min(0.1) as f64;
            let target = t_now - 0.12; // hide the 2-pass frame granularity
            self.disp_t += dt;
            if (self.disp_t - target).abs() > 0.5 {
                self.disp_t = target;
            } else {
                self.disp_t += (target - self.disp_t) * 0.05; // gentle drift correction
            }
            self.disp_t = self.disp_t.min(t_now);
        }
        let t1 = self.disp_t.max(self.window_s);
        let t0 = t1 - self.window_s;
        let width = ctx.screen_rect().width() as usize;
        let s = self.snapshot(t0, t1, (width * 2).max(400));

        let now = ctx.input(|i| i.time);
        self.ui_frames += 1;
        if now - self.last_frames.0 >= 1.0 {
            self.ui_fps = self.ui_frames as f64 / (now - self.last_frames.0);
            self.ui_frames = 0;
            self.frame_rate = (s.stream_frames.saturating_sub(self.last_frames.1)) as f64 / (now - self.last_frames.0);
            self.last_frames = (now, s.stream_frames);
        }

        egui::TopBottomPanel::top("top").show(ctx, |ui| {
            ui.add_space(3.0);
            self.top_bar(ui, &s);
            ui.add_space(3.0);
        });
        egui::SidePanel::right("numerics")
            .exact_width(250.0)
            .resizable(false)
            .show(ctx, |ui| self.numerics_panel(ui, &s));
        egui::CentralPanel::default().show(ctx, |ui| self.plots(ui, &s, t0, t1));
        if self.show_patients {
            self.patients_window(ctx);
        }

        // The ticker thread paces redraws. request_repaint_after() repainted
        // immediately here (~1500 fps), so it is not used.
        let animate = matches!(s.state, LinkState::Connected) && !self.frozen;
        self.animating.store(animate, Ordering::Relaxed);
    }

    fn on_exit(&mut self, _gl: Option<&eframe::glow::Context>) {
        let _ = self.tx.send(Cmd::StopRecording);
        let _ = self.tx.send(Cmd::Disconnect);
        std::thread::sleep(Duration::from_millis(300)); // let the worker flush files
    }
}

/// `propaq_monitor --probe COM3 [seconds] [--record]`: run the link headless and print stats.
fn probe(args: &[String]) {
    let port = args.get(2).cloned().unwrap_or_else(|| "COM3".into());
    let secs: u64 = args.get(3).and_then(|s| s.parse().ok()).unwrap_or(10);
    let live: link::Shared = Arc::new(Mutex::new(link::Live::default()));
    let (tx, rx) = mpsc::channel();
    link::spawn(live.clone(), rx, || {});
    tx.send(Cmd::Connect(port)).unwrap();
    if args.iter().any(|a| a == "--record") {
        tx.send(Cmd::StartRecording(patients::Roster::load().selected_patient().cloned())).unwrap();
    }
    for i in 1..=secs {
        std::thread::sleep(Duration::from_secs(1));
        let l = live.lock().unwrap();
        let counts: Vec<String> = (1..=8)
            .filter(|&c| l.chans[c].samples > 0)
            .map(|c| format!("ch{c}={}", l.chans[c].samples))
            .collect();
        let nums: Vec<String> = l
            .numerics
            .iter()
            .filter(|(_, n)| p::status_valid(n.status))
            .map(|(c, n)| format!("{}={}", p::numeric_name(*c).unwrap_or("?"), n.value))
            .collect();
        println!(
            "{i:3}s {:?} t={:.1} frames={} drop={} crc={} [{}] [{}]",
            l.state,
            l.t_now,
            l.stats.stream_frames,
            l.stats.dropped_frames,
            l.stats.crc_errors,
            counts.join(" "),
            nums.join(" ")
        );
    }
    tx.send(Cmd::StopRecording).unwrap();
    tx.send(Cmd::Disconnect).unwrap();
    std::thread::sleep(Duration::from_millis(500));
    for m in &live.lock().unwrap().messages {
        println!("{m}");
    }
}

fn main() -> eframe::Result {
    let args: Vec<String> = std::env::args().collect();
    if args.get(1).is_some_and(|a| a == "--probe") {
        probe(&args);
        return Ok(());
    }
    if args.get(1).is_some_and(|a| a == "--relay") {
        std::process::exit(relay::cli());
    }
    let opts = eframe::NativeOptions {
        viewport: egui::ViewportBuilder::default()
            .with_title("Propaq Monitor")
            .with_inner_size([1360.0, 820.0])
            .with_min_inner_size([800.0, 500.0]),
        vsync: false, // redraws are paced by the ticker thread
        ..Default::default()
    };
    // `propaq_monitor --port COM3` connects on startup
    let autoconnect = args.iter().position(|a| a == "--port").and_then(|i| args.get(i + 1).cloned());
    eframe::run_native(
        "Propaq Monitor",
        opts,
        Box::new(move |cc| Ok(Box::new(MonitorApp::new(cc, autoconnect)))),
    )
}
