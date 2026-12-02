# Propaq Health (iPhone)

Companion app for [propaq_monitor](../../propaq_monitor). It takes the Health exports the PC
app writes when a recording stops and saves them to Apple Health:

| reading | Health type |
|---|---|
| heart rate, per-minute median | Heart Rate |
| SpO₂, per-minute median | Blood Oxygen |
| each NIBP result | Blood Pressure (systolic + diastolic; mean and pulse kept as metadata) |

ECG and pleth waveforms can't be written to Health by third-party apps, so they stay in the PC session files.

**Status:** written on Linux without a Swift compiler, so it has **not been built yet**. Expect a
few compile fixes on the first build. The parser is checked against a fixture
that the Rust exporter's own test generates, so the file format on both sides should match.

## How the data gets to the phone

```
Propaq ─serial─▶ propaq_monitor (PC) ──HTTPS──▶ your server (relay) ──HTTPS──▶ Propaq Health ─▶ Apple Health
```

* **Your server (recommended):** set up [../../relay](../../relay) on your VPS, point the PC at it with `relay.json`,
  and enter the same URL and token under *Server* in the app. After a file's readings are in Health, the app deletes it from the server.
* **A folder:** if the PC's `health_outbox` reaches a Files location on the phone (e.g. iCloud Drive), tap
  *Choose outbox folder…* and pick it once. You can use both sources together.
* **By hand:** send a `.json` file by AirDrop or open it from Files. Use *Open in Propaq Health*, or ⋯ › *Import files…*.

The app syncs whenever it opens, when you pull to refresh, and in the background when iOS allows.

Importing is safe to repeat. Every reading carries the exporter's stable `HKMetadataKeySyncIdentifier`, so
Health updates existing samples instead of duplicating them. A local ledger also skips readings the app has already saved.
The phone must be **unlocked** while saving, because Health data is encrypted while it is locked. Anything missed is retried on the next sync.

## Building on the Mac (MacBook Air 2021 is fine)

1. Install **Xcode** from the App Store (it needs a recent macOS). Open it once to finish setup, then sign in with your
   Apple ID under *Xcode › Settings › Accounts*. A free Apple ID works.
2. Install XcodeGen and generate the project:
   ```sh
   brew install xcodegen        # https://brew.sh if you don't have Homebrew
   cd ios/PropaqHealth
   xcodegen generate
   open PropaqHealth.xcodeproj
   ```
3. Select the **PropaqHealth** target, open *Signing & Capabilities*, and set:
   * **Team:** your Apple ID.
   * **Bundle Identifier:** change `com.example.propaqhealth` to something unique, e.g. `com.<yourname>.propaqhealth`.
     The same value is in `project.yml` if you want it to stick across `xcodegen generate`.
   * Check that **HealthKit** shows as a capability. It comes from `PropaqHealth.entitlements`.
4. Plug in the iPhone and select it as the run destination. On the phone, turn on
   *Settings › Privacy & Security › Developer Mode* when prompted. Then press ▶.
   With a free Apple ID you also need to trust the developer once under *Settings › General › VPN & Device Management*.
5. Run the unit tests with ⌘U. They decode `PropaqHealthTests/sample_export.json` and run on the simulator.

Free Apple ID limits: the app stops launching after **7 days** until you press ▶ in Xcode again.
A paid developer account ($99/yr) extends that to a year. TestFlight is the step after that.

### Without XcodeGen

Create a new iOS App project in Xcode (SwiftUI, Swift), named PropaqHealth. Delete its generated `ContentView.swift` and app file,
then drag in everything from `PropaqHealth/`. Set *Info.plist File* to `PropaqHealth/Info.plist` and turn off *Generate Info.plist File*.
Then add the *HealthKit* and *Background Modes › Background fetch* capabilities.

## Code map

| file | what |
|---|---|
| `ExportModel.swift` | `propaq-healthkit-v1` decoding, validation (types, units, ranges, timestamps), the import plan. No HealthKit. |
| `HealthWriter.swift` | HealthKit permission and saving, with sync IDs, device info, and BP as a correlation |
| `RelayClient.swift` | server client; token in the Keychain |
| `Outbox.swift` | folder bookmark, iCloud-aware folder scan, import ledger |
| `SyncModel.swift` | app state: when to sync, what to report |
| `ContentView.swift`, `PropaqHealthApp.swift` | UI, foreground/background triggers, "Open in" |

If the export format changes in `propaq_monitor/src/health.rs`, regenerate the fixture with
`UPDATE_IOS_FIXTURE=1 cargo test` in `propaq_monitor/`, then run ⌘U here.
