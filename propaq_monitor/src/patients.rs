//! Patients: who a recording belongs to.
//!
//! `Documents/PropaqMonitor/patients.json` holds the list and the current selection.
//! The patient chosen when recording starts is written into the session's meta.json
//! and its Health export. The iPhone app writes to Apple Health only the sessions of the
//! patient set as that phone's owner. It keeps other patients' sessions in the app,
//! and holds unassigned sessions for review.

use std::fs;
use std::io;
use std::path::PathBuf;

use serde::{Deserialize, Serialize};

use crate::store::base_dir;

#[derive(Clone, Debug, PartialEq, Serialize, Deserialize)]
pub struct Patient {
    /// Stable across renames; this is what the phone matches on.
    pub id: String,
    pub name: String,
}

#[derive(Default, Serialize, Deserialize)]
pub struct Roster {
    pub patients: Vec<Patient>,
    /// id of the patient new recordings are assigned to; None = unassigned
    pub selected: Option<String>,
}

fn path() -> PathBuf {
    base_dir().join("patients.json")
}

impl Roster {
    pub fn load() -> Self {
        fs::read(path())
            .ok()
            .and_then(|b| serde_json::from_slice::<Roster>(&b).ok())
            .map(|mut r| {
                if r.selected.as_ref().is_some_and(|id| !r.patients.iter().any(|p| &p.id == id)) {
                    r.selected = None;
                }
                r
            })
            .unwrap_or_default()
    }

    pub fn save(&self) -> io::Result<()> {
        fs::create_dir_all(base_dir())?;
        let tmp = path().with_extension("json.tmp");
        fs::write(&tmp, serde_json::to_vec_pretty(self)?)?;
        fs::rename(tmp, path())
    }

    pub fn selected_patient(&self) -> Option<&Patient> {
        let id = self.selected.as_ref()?;
        self.patients.iter().find(|p| &p.id == id)
    }

    /// Adds a patient and returns its id. Names are trimmed; empty names are refused.
    pub fn add(&mut self, name: &str) -> Option<String> {
        let name = name.trim();
        if name.is_empty() {
            return None;
        }
        let id = uuid::Uuid::new_v4().to_string();
        self.patients.push(Patient { id: id.clone(), name: name.to_string() });
        Some(id)
    }

    pub fn remove(&mut self, id: &str) {
        self.patients.retain(|p| p.id != id);
        if self.selected.as_deref() == Some(id) {
            self.selected = None;
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn roster_basics() {
        let mut r = Roster::default();
        assert!(r.add("   ").is_none());
        let a = r.add(" Alice ").unwrap();
        let b = r.add("Bob").unwrap();
        assert_ne!(a, b);
        r.selected = Some(b.clone());
        assert_eq!(r.selected_patient().unwrap().name, "Bob");
        r.remove(&b);
        assert!(r.selected.is_none());
        assert_eq!(r.patients, vec![Patient { id: a, name: "Alice".into() }]);
    }
}
