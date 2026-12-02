//! Apple Health export.
//!
//! Produces `healthkit.json`, which maps 1:1 onto HealthKit objects so a companion
//! iOS app (or Shortcut) can save them without interpretation:
//!   * HKQuantityTypeIdentifierHeartRate        count/min, per-minute median
//!   * HKQuantityTypeIdentifierOxygenSaturation %, as a 0..1 fraction (HealthKit's percent unit)
//!   * HKCorrelationTypeIdentifierBloodPressure systolic + diastolic mmHg, per NIBP result
//! Each object carries a deterministic `sync_identifier` (use it as
//! HKMetadataKeySyncIdentifier, with sync_version 1). Re-importing the same session
//! updates the existing samples instead of duplicating them.
//!
//! `patient` ({id, name} or null) is who the session was recorded for. The iPhone app
//! only writes the sessions of its owner's patient id to Health (see patients.rs).
//!
//! HealthKit does not let third-party apps write ECG waveforms or pleth, so those
//! stay in the session files only.

use std::collections::BTreeMap;
use std::fs;
use std::io;
use std::path::{Path, PathBuf};

use chrono::{DateTime, FixedOffset, Timelike};
use serde_json::{json, Value};

use crate::protocol as p;
use crate::store::outbox_dir;

fn sync_id(parts: &str) -> String {
    // two FNV-1a 64 hashes -> UUID-shaped, stable across exports
    let h = |seed: u64| {
        let mut x = seed;
        for b in parts.bytes() {
            x ^= b as u64;
            x = x.wrapping_mul(0x100000001b3);
        }
        x
    };
    let (a, b) = (h(0xcbf29ce484222325), h(0x84222325cbf29ce4));
    format!(
        "{:08x}-{:04x}-5{:03x}-{:04x}-{:012x}",
        a >> 32,
        (a >> 16) & 0xFFFF,
        a & 0xFFF,
        ((b >> 48) & 0x3FFF) | 0x8000,
        b & 0xFFFF_FFFF_FFFF
    )
}

fn minute_of(t: &DateTime<FixedOffset>) -> DateTime<FixedOffset> {
    t.with_second(0).and_then(|t| t.with_nanosecond(0)).unwrap_or(*t)
}

fn median(v: &mut [f64]) -> f64 {
    v.sort_by(|a, b| a.partial_cmp(b).unwrap());
    let n = v.len();
    if n % 2 == 1 { v[n / 2] } else { (v[n / 2 - 1] + v[n / 2]) / 2.0 }
}

/// Write `<dir>/healthkit.json` and a copy in the outbox; returns the outbox path.
pub fn export_session(dir: &Path) -> io::Result<PathBuf> {
    let doc = build(dir);
    let session = doc["session"].as_str().unwrap_or("session").to_string();
    let bytes = serde_json::to_vec_pretty(&doc)?;
    fs::write(dir.join("healthkit.json"), &bytes)?;
    let out = outbox_dir();
    fs::create_dir_all(&out)?;
    let path = out.join(format!("{session}.json"));
    fs::write(&path, &bytes)?;
    Ok(path)
}

/// Build the export document for one session directory.
pub fn build(dir: &Path) -> Value {
    let session = dir.file_name().and_then(|s| s.to_str()).unwrap_or("session").to_string();

    // per-minute buckets: (type, minute) -> (values, first, last)
    type Bucket = (Vec<f64>, DateTime<FixedOffset>, DateTime<FixedOffset>);
    let mut buckets: BTreeMap<(u8, DateTime<FixedOffset>), Bucket> = BTreeMap::new();
    if let Ok(text) = fs::read_to_string(dir.join("numerics.jsonl")) {
        for line in text.lines() {
            let Ok(v) = serde_json::from_str::<Value>(line) else { continue };
            let Some(wall) = v["wall"].as_str().and_then(|s| DateTime::parse_from_rfc3339(s).ok()) else {
                continue;
            };
            for it in v["items"].as_array().into_iter().flatten() {
                let (Some(code), Some(st), Some(val)) = (it[0].as_u64(), it[1].as_u64(), it[2].as_i64()) else {
                    continue;
                };
                let code = code as u8;
                // only live values (0xDC). 0xC4 = an old value being repeated, e.g. HR
                // holding the last NIBP pulse, which must not become a per-minute sample
                if !(code == 0x01 || code == 0x0E) || !p::status_fresh(st as u8) || val <= 0 {
                    continue;
                }
                let b = buckets.entry((code, minute_of(&wall))).or_insert((Vec::new(), wall, wall));
                b.0.push(val as f64);
                b.1 = b.1.min(wall);
                b.2 = b.2.max(wall);
            }
        }
    }

    let mut samples = Vec::new();
    for ((code, minute), (mut vals, first, last)) in buckets {
        let (ty, unit, value) = match code {
            0x01 => ("HKQuantityTypeIdentifierHeartRate", "count/min", median(&mut vals)),
            _ => ("HKQuantityTypeIdentifierOxygenSaturation", "%", median(&mut vals) / 100.0),
        };
        samples.push(json!({
            "type": ty, "unit": unit, "value": value,
            "start": first.to_rfc3339(), "end": last.to_rfc3339(),
            "count": vals.len(),
            "sync_identifier": sync_id(&format!("{ty}|{}", minute.to_rfc3339())),
        }));
    }

    let mut correlations = Vec::new();
    if let Ok(text) = fs::read_to_string(dir.join("nibp.jsonl")) {
        for line in text.lines() {
            let Ok(v) = serde_json::from_str::<Value>(line) else { continue };
            let (Some(wall), Some(sys), Some(dia)) = (v["wall"].as_str(), v["sys"].as_i64(), v["dia"].as_i64()) else {
                continue;
            };
            let ty = "HKCorrelationTypeIdentifierBloodPressure";
            correlations.push(json!({
                "type": ty, "start": wall, "end": wall,
                "sync_identifier": sync_id(&format!("{ty}|{wall}")),
                "mean_mmHg": v["map"], "pulse": v["pulse"],
                "objects": [
                    {"type": "HKQuantityTypeIdentifierBloodPressureSystolic", "unit": "mmHg", "value": sys},
                    {"type": "HKQuantityTypeIdentifierBloodPressureDiastolic", "unit": "mmHg", "value": dia},
                ],
            }));
        }
    }

    let patient = fs::read(dir.join("meta.json"))
        .ok()
        .and_then(|b| serde_json::from_slice::<Value>(&b).ok())
        .map(|m| m["patient"].clone())
        .filter(|p| p["id"].is_string())
        .unwrap_or(Value::Null);

    json!({
        "format": "propaq-healthkit-v1",
        "session": session,
        "patient": patient,
        "source_device": {"name": "Propaq Encore", "manufacturer": "Welch Allyn", "model": "Propaq Encore"},
        "metadata": {"HKMetadataKeyWasUserEntered": false, "sync_version": 1},
        "samples": samples,
        "correlations": correlations,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    fn write_test_session(dir: &Path) {
        fs::create_dir_all(dir).unwrap();
        fs::write(
            dir.join("meta.json"),
            r#"{"patient": {"id": "3f1c2a9e-5b7d-4e2a-9c1b-0d8e6f4a2b17", "name": "Test Patient"}}"#,
        )
        .unwrap();
        fs::write(
            dir.join("numerics.jsonl"),
            r#"{"t":1.0,"wall":"2026-12-01T22:03:10-08:00","items":[[1,220,62],[14,220,96],[2,128,0]]}
{"t":2.0,"wall":"2026-12-01T22:03:40-08:00","items":[[1,220,64],[14,128,0]]}
{"t":3.0,"wall":"2026-12-01T22:04:05-08:00","items":[[1,220,70]]}
{"t":4.0,"wall":"2026-12-01T22:05:05-08:00","items":[[1,196,61]]}
"#,
        )
        .unwrap();
        fs::write(
            dir.join("nibp.jsonl"),
            r#"{"wall":"2026-12-01T22:03:31.8-08:00","sys":135,"dia":87,"map":105,"pulse":62}
"#,
        )
        .unwrap();
    }

    #[test]
    fn export_from_files() {
        let dir = std::env::temp_dir().join(format!("pm_health_test_{}", std::process::id()));
        write_test_session(&dir);
        let doc = build(&dir);
        let s = doc["samples"].as_array().unwrap();
        assert_eq!(s.len(), 3); // HR 22:03, SpO2 22:03, HR 22:04
        assert_eq!(s[0]["value"], 63.0);
        let spo2 = s.iter().find(|x| x["type"] == "HKQuantityTypeIdentifierOxygenSaturation").unwrap();
        assert_eq!(spo2["value"], 0.96);
        let c = &doc["correlations"][0];
        assert_eq!(c["objects"][0]["value"], 135);
        assert_eq!(c["objects"][1]["value"], 87);
        assert_eq!(doc["patient"]["name"], "Test Patient");
        fs::remove_file(dir.join("meta.json")).unwrap();
        assert!(build(&dir)["patient"].is_null()); // old sessions: unassigned
        // stable ids
        assert_eq!(sync_id("a|b"), sync_id("a|b"));
        assert_ne!(sync_id("a|b"), sync_id("a|c"));
        let _ = fs::remove_dir_all(&dir);
    }

    /// The iOS app's unit tests decode this same file, so a format change here
    /// fails until the fixture is regenerated (UPDATE_IOS_FIXTURE=1 cargo test)
    /// and the iOS tests are re-run on the Mac.
    #[test]
    fn ios_fixture_matches_exporter() {
        let root = std::env::temp_dir().join(format!("pm_fixture_{}", std::process::id()));
        let dir = root.join("2026-12-01_22-03-00");
        write_test_session(&dir);
        let doc = build(&dir);
        let _ = fs::remove_dir_all(&root);

        let fixture = Path::new(env!("CARGO_MANIFEST_DIR"))
            .join("../ios/PropaqHealth/PropaqHealthTests/sample_export.json");
        if std::env::var_os("UPDATE_IOS_FIXTURE").is_some() {
            let mut bytes = serde_json::to_vec_pretty(&doc).unwrap();
            bytes.push(b'\n');
            fs::write(&fixture, bytes).unwrap();
        }
        let on_disk: Value = serde_json::from_slice(&fs::read(&fixture).expect("iOS fixture missing")).unwrap();
        assert_eq!(on_disk, doc, "iOS fixture is stale: run UPDATE_IOS_FIXTURE=1 cargo test");
    }
}
