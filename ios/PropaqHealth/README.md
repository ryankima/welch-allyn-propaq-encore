# Propaq Health (iPhone)

Companion app for [propaq_monitor](../../propaq_monitor). It receives the sessions the PC records,
charts them per patient, and saves **only the phone owner's** readings to Apple Health:

| reading | Health type |
|---|---|
| heart rate, per-minute median | Heart Rate |
| SpO₂, per-minute median | Blood Oxygen |
| each NIBP result | Blood Pressure (systolic + diastolic; mean and pulse as metadata) |

ECG and pleth waveforms can't be written to Health by third-party apps; they stay in the PC session files.

**Status:** the platform-independent core (export parsing, the patient rule, the session store) compiles and
passes its unit tests with Swift 6 on Linux: `./scripts/linux-check.sh`. The SwiftUI, HealthKit and Charts files
need Xcode and **have not been compiled yet**, so expect a few fixes on the first Mac build. The parser is tested
against a fixture that the Rust exporter's own test generates, so both sides agree on the file format.

## Patients: keeping other people's data out of your Health

* On the PC, pick the patient before pressing **● Record** (*Patients…* adds and renames them). The patient is saved
  with the session and can't change during a recording.
* In the app, **Settings › Apple Health owner** says whose phone this is. **Only sessions assigned to that
  patient are written to Apple Health.** Other patients' sessions are kept and charted in the app only.
* Sessions recorded as *Unassigned* wait in the **Review** tab until you assign or delete them.
* Mistakes can be undone. Moving a session that's in Health to another patient, or deleting it, removes its readings
  from Health (the app can only delete samples it wrote itself). It asks first.
  Changing the owner works the same way, after a confirmation listing what will be removed.

## Tabs

* **Patients:** each patient's heart rate, SpO₂ and blood pressure over 24 h / 7 d / 30 d / all, plus their sessions.
  Touch and drag a chart to read exact values. A session shows its own charts, every reading, its patient, and
  whether it's in Health.
* **Review:** unassigned sessions.
* **Settings:** Health access, owner, server, folder/files, sync.

## How data gets to the phone

```
Propaq ─serial─▶ propaq_monitor (PC) ──HTTPS──▶ relay on your server ──HTTPS──▶ Propaq Health ─▶ Apple Health
```

* **Server (recommended):** [../../relay](../../relay). Enter its URL and token under *Settings › Server*.
  Each file is deleted from the server once it is stored on the phone.
* **Folder / files:** a Files folder the PC's `health_outbox` syncs to, or single `.json` files via AirDrop, Files or *Import files…*.

The app syncs when it opens, when you pull to refresh, and in the background when iOS allows.
The iPhone must be unlocked for Health to accept data. Anything missed is retried on the next sync.

## Build and install on your iPhone (first time)

On the MacBook Air (M1 is fine):

1. Install **Xcode** from the Mac App Store and open it once. Sign in with your Apple ID under
   *Xcode › Settings › Accounts*. A free Apple ID is enough.
2. Install the tools and generate the project:
   ```sh
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"   # if no Homebrew
   brew install xcodegen
   git clone https://github.com/ryankima/welch-allyn-propaq-encore && cd welch-allyn-propaq-encore
   git checkout main-t5p88z
   cd ios/PropaqHealth && xcodegen generate && open PropaqHealth.xcodeproj
   ```
3. In Xcode, click the **PropaqHealth** project › target **PropaqHealth** › **Signing & Capabilities**:
   * **Team:** your Apple ID ("Personal Team").
   * **Bundle Identifier:** change `com.example.propaqhealth` to something unique, like `com.yourname.propaqhealth`.
     Put the same value in `project.yml` so it survives the next `xcodegen generate`.
4. Connect the iPhone by cable and unlock it. Tap **Trust** on the phone, then choose the phone in Xcode's device menu at the top.
5. Press **▶ Run**. The first time:
   * The phone asks you to turn on **Developer Mode** (*Settings › Privacy & Security › Developer Mode*) and restart.
   * It then refuses to open the app until you trust yourself: *Settings › General › VPN & Device Management ›
     your Apple ID › Trust*.
6. In the app: allow Health access, enter the server URL and token, and after the first session arrives choose
   **Settings › Apple Health owner**.

If it doesn't compile, paste the errors to Claude; this code hasn't seen a compiler yet. ⌘U runs the unit tests in the simulator.

## Making it last longer than 7 days

A free Apple ID signs the app for **7 days**; after that it won't open until reinstalled. Your data is kept either way.
Options, best first:

1. **Apple Developer Program, $99/year.** Builds last **1 year**, and TestFlight (90-day builds, installed like a
   normal app) becomes available. This is the only option with no recurring chore.
2. **Let the Mac renew it automatically (free).** These scripts rebuild and reinstall the app (data is kept):
   ```sh
   cd ios/PropaqHealth
   cp scripts/local.env.example scripts/local.env     # fill in the phone ID and bundle ID
   xcrun devicectl list devices                       # shows the phone's identifier
   ./scripts/reinstall.sh                             # renew now (works over cable or Wi-Fi)
   ./scripts/schedule-reinstall.sh                    # renew nightly at 03:30 automatically
   ```
   For cable-free renewals, enable *Connect via network* for the phone in Xcode › Window › Devices and Simulators.
   Any one success per 7 days keeps the app valid. The Mac must be awake at 03:30 (or it catches up on wake):
   `sudo pmset repeat wakeorpoweron MTWRFSU 03:25:00` wakes it, with the lid open and power connected. Leave the phone
   on its charger on the same Wi-Fi. The log is in `~/Library/Logs/PropaqHealth-reinstall.log`. Do the first install from Xcode (above) so the phone is registered.
3. Third-party sideloaders (AltStore / SideStore) can refresh free-account apps on a schedule. They're not covered here.

Free accounts are also limited to 3 sideloaded apps per device and a few new bundle IDs per week. Neither matters here.

## Code map

| file | what |
|---|---|
| `ExportModel.swift` | export decoding and validation, `PatientRef`, `HealthPolicy` (who goes to Health). No HealthKit. |
| `SessionStore.swift` | every received session on the phone: raw export, assignment, Health state |
| `SyncModel.swift` | ingest from server/folder, then reconcile Health with the policy |
| `HealthWriter.swift` | HealthKit permission, save (sync IDs, BP correlation), delete by session |
| `RelayClient.swift` | server client; token in the Keychain |
| `Outbox.swift` | folder bookmark and iCloud-aware folder scan |
| `Charts.swift` | heart rate / SpO₂ / blood pressure charts |
| `PatientViews.swift`, `ContentView.swift` | Patients, Review, Settings tabs |

If the export format changes in `propaq_monitor/src/health.rs`, regenerate the fixture with
`UPDATE_IOS_FIXTURE=1 cargo test` in `propaq_monitor/` and re-run ⌘U.
