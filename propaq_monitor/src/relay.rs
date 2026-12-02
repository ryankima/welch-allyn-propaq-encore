//! Uploads Health exports to the relay on your server (../relay/propaq_relay.py),
//! where the iPhone app picks them up.
//!
//! Configured by `Documents/PropaqMonitor/relay.json`:
//!   {"url": "https://example.com/propaq", "token": "..."}
//! or the env vars PROPAQ_RELAY_URL / PROPAQ_RELAY_TOKEN (these win).
//! Without a configuration nothing happens.
//!
//! A background thread checks the outbox every 30 s (a single directory listing)
//! and uploads every `*.json` there. Each upload that succeeds moves the file to
//! `health_outbox/uploaded/`. Failures wait 5 minutes, so an offline PC catches up later
//! without retrying constantly.

use std::fs;
use std::io;
use std::path::{Path, PathBuf};
use std::thread;
use std::time::Duration;

use serde::Deserialize;

use crate::link::Shared;
use crate::store::{base_dir, outbox_dir};

#[derive(Deserialize, Clone)]
pub struct Config {
    pub url: String,
    pub token: String,
}

pub fn config_path() -> PathBuf {
    base_dir().join("relay.json")
}

/// The relay configuration, if any. Err if a config exists but is unusable.
pub fn load_config() -> Result<Option<Config>, String> {
    let mut cfg: Option<Config> = match fs::read(config_path()) {
        Ok(bytes) => Some(
            serde_json::from_slice(&bytes).map_err(|e| format!("{}: {e}", config_path().display()))?,
        ),
        Err(e) if e.kind() == io::ErrorKind::NotFound => None,
        Err(e) => return Err(format!("{}: {e}", config_path().display())),
    };
    let env = |k: &str| std::env::var(k).ok().filter(|v| !v.trim().is_empty());
    if let (Some(url), Some(token)) = (env("PROPAQ_RELAY_URL"), env("PROPAQ_RELAY_TOKEN")) {
        cfg = Some(Config { url, token });
    }
    let Some(mut cfg) = cfg else { return Ok(None) };
    cfg.url = cfg.url.trim().trim_end_matches('/').to_string();
    cfg.token = cfg.token.trim().to_string();
    let local = cfg.url.starts_with("http://127.0.0.1") || cfg.url.starts_with("http://localhost");
    if !cfg.url.starts_with("https://") && !local {
        return Err(format!("relay url must start with https:// (got {})", cfg.url));
    }
    if cfg.token.len() < 24 {
        return Err("relay token is shorter than 24 characters".into());
    }
    Ok(Some(cfg))
}

fn agent() -> ureq::Agent {
    ureq::AgentBuilder::new()
        .timeout_connect(Duration::from_secs(10))
        .timeout(Duration::from_secs(60))
        .user_agent(concat!("propaq_monitor/", env!("CARGO_PKG_VERSION")))
        .build()
}

/// Files waiting in the outbox, oldest name first (names are session timestamps).
fn pending(outbox: &Path) -> Vec<PathBuf> {
    let mut files: Vec<PathBuf> = fs::read_dir(outbox)
        .into_iter()
        .flatten()
        .flatten()
        .map(|e| e.path())
        .filter(|p| p.is_file() && p.extension().is_some_and(|x| x.eq_ignore_ascii_case("json")))
        .collect();
    files.sort();
    files
}

pub struct Report {
    pub uploaded: Vec<String>,
    /// Files the relay will never accept (not an export, too big, bad name).
    pub rejected: Vec<String>,
    pub error: Option<String>,
}

/// Upload everything pending. Stops at the first failure (usually: offline).
pub fn upload_pending(cfg: &Config) -> Report {
    let outbox = outbox_dir();
    let done_dir = outbox.join("uploaded");
    let agent = agent();
    let mut report = Report { uploaded: Vec::new(), rejected: Vec::new(), error: None };
    for path in pending(&outbox) {
        let name = path.file_name().unwrap().to_string_lossy().to_string();
        let body = match fs::read(&path) {
            Ok(b) => b,
            Err(e) => {
                report.error = Some(format!("{name}: {e}"));
                break;
            }
        };
        let url = format!("{}/v1/exports/{}", cfg.url, name);
        let res = agent
            .put(&url)
            .set("Authorization", &format!("Bearer {}", cfg.token))
            .set("Content-Type", "application/json")
            .send_bytes(&body);
        match res {
            Ok(_) => {
                let moved = fs::create_dir_all(&done_dir).and_then(|_| fs::rename(&path, done_dir.join(&name)));
                if let Err(e) = moved {
                    // uploading again later is harmless (same name, same content)
                    report.error = Some(format!("{name} uploaded, but couldn't move it: {e}"));
                    break;
                }
                report.uploaded.push(name);
            }
            Err(ureq::Error::Status(code, resp)) => {
                let detail = resp.into_string().unwrap_or_default();
                let detail = format!("HTTP {code} {}", detail.trim());
                if matches!(code, 400 | 413 | 422) {
                    // this file will never be accepted: set it aside so it doesn't block the rest
                    let dir = outbox.join("rejected");
                    let _ = fs::create_dir_all(&dir).and_then(|_| fs::rename(&path, dir.join(&name)));
                    report.rejected.push(format!("{name} ({detail}), moved to health_outbox/rejected"));
                    continue;
                }
                report.error = Some(format!("relay refused {name}: {detail}"));
                break;
            }
            Err(e) => {
                report.error = Some(format!("relay unreachable: {e}"));
                break;
            }
        }
    }
    report
}

/// Background uploader for the GUI. Messages go to the app's message list.
pub fn spawn(live: Shared, repaint: impl Fn() + Send + 'static) {
    thread::Builder::new()
        .name("relay".into())
        .spawn(move || {
            let mut last_error: Option<String> = None;
            loop {
                let wait = match load_config() {
                    Ok(None) => 30,
                    Err(e) => {
                        if last_error.as_deref() != Some(&e) {
                            live.lock().unwrap().note(format!("relay: {e}"));
                            repaint();
                            last_error = Some(e);
                        }
                        30
                    }
                    Ok(Some(_)) if pending(&outbox_dir()).is_empty() => 30,
                    Ok(Some(cfg)) => {
                        let r = upload_pending(&cfg);
                        let mut l = live.lock().unwrap();
                        for name in &r.uploaded {
                            l.note(format!("relay: uploaded {name}"));
                        }
                        for what in &r.rejected {
                            l.note(format!("relay: rejected {what}"));
                        }
                        let wait = match r.error {
                            Some(e) => {
                                if last_error.as_deref() != Some(&e) {
                                    l.note(format!("relay: {e} (retrying every 5 min)"));
                                }
                                last_error = Some(e);
                                300
                            }
                            None => {
                                last_error = None;
                                30
                            }
                        };
                        drop(l);
                        repaint();
                        wait
                    }
                };
                thread::sleep(Duration::from_secs(wait));
            }
        })
        .expect("spawn relay thread");
}

/// `propaq_monitor --relay` : upload pending exports once and report (for setup/testing).
pub fn cli() -> i32 {
    match load_config() {
        Ok(None) => {
            eprintln!("No relay configured. Create {} with {{\"url\": ..., \"token\": ...}}", config_path().display());
            2
        }
        Err(e) => {
            eprintln!("{e}");
            2
        }
        Ok(Some(cfg)) => {
            let ping = agent()
                .get(&format!("{}/v1/ping", cfg.url))
                .set("Authorization", &format!("Bearer {}", cfg.token))
                .call();
            if let Err(e) = ping {
                eprintln!("relay check failed at {}/v1/ping: {e}", cfg.url);
                return 1;
            }
            println!("relay ok: {}", cfg.url);
            let r = upload_pending(&cfg);
            for n in &r.uploaded {
                println!("uploaded {n}");
            }
            for what in &r.rejected {
                eprintln!("rejected {what}");
            }
            println!("{} uploaded, {} still pending", r.uploaded.len(), pending(&outbox_dir()).len());
            match r.error {
                Some(e) => {
                    eprintln!("{e}");
                    1
                }
                None => 0,
            }
        }
    }
}
