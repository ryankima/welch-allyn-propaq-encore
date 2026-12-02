# Propaq Monitor

A native Rust (egui) viewer and recorder for the Propaq Encore AcuityLink serial port.
The protocol is documented in [../ACUITY_SERIAL_PROTOCOL.md](../ACUITY_SERIAL_PROTOCOL.md).

```powershell
cargo run --release                                  # GUI
target\release\propaq_monitor.exe --port COM3       # GUI, connect on start
target\release\propaq_monitor.exe --probe COM3 15    # headless link check
target\release\propaq_monitor.exe --probe COM3 60 --record
```

## What it shows

| channel | signal | rate | units |
|---|---|---|---|
| 1 | ECG | ~182 Hz (8 samples/pass) | raw counts (scale not verified yet) |
| 6 | SpO2 pleth (beat markers shown as ▼) | ~91 Hz | raw 0..255 |
| 5 | NIBP cuff pressure (bit-14 events shown as ▼) | ~22.7 Hz | mmHg |
| 2,3,4,7,8 | added automatically if the monitor ever sends data on them | | raw |

The numerics are HR, SpO2 and its pulse, and NIBP sys/dia/mean and pulse. During a measurement the live cuff pressure
is shown. Every new NIBP result is added to the session history.

## How it stays efficient

* One worker thread owns the serial port. It reads only bytes already buffered
  (blocking reads can hang on Prolific drivers), decodes, and appends to ring buffers that hold 10 min.
* The UI holds the lock just long enough to copy the visible window,
  min/max-decimated to about 2 points per pixel, so drawing cost doesn't grow with sample rate or window length.
* Timestamps come from the stream sequence counter, not from arrival time. USB jitter
  doesn't distort the waveforms, and dropped frames show up as gaps (counted in the top bar).
* The worker sends the g8/05 keepalive every second and re-wakes the monitor automatically
  if the link goes quiet for 3 s.
* Redraws are paced by a 30 Hz ticker thread (about 60 fps on screen) only while streaming. Idle uses 0% CPU.
  Measured: **about 8% of one core, 86 MB RAM** while streaming and plotting. The worker alone uses 0.8%.
  (`request_repaint_after` repainted continuously, ~1500 fps / 140% CPU, so it is not used.)
* Release build with thin LTO: one 6 MB exe, no runtime dependencies.

## Patients

Choose the patient in the top bar before pressing **● Record**. **Patients…** adds, renames and removes them; they're stored in
`Documents\PropaqMonitor\patients.json`. The patient is fixed for the whole recording and saved in the session's
`meta.json` and its Health export. The iPhone app writes to Apple Health only the sessions of the patient set as the
phone's owner. *Unassigned* sessions wait for review on the phone. A patient's id never changes when you rename them,
so renaming is safe.

## Recording

**● Record** writes `Documents\PropaqMonitor\sessions\<date_time>\`:

* `wave_chN.bin`: repeated `{f64 LE stream time s, f32 LE value}`, 12 B/sample (ECG ≈ 8 MB/h)
* `numerics.jsonl`: every group-4 report, `{"t","wall","items":[[code,status,value],..]}`
* `nibp.jsonl`: one line per NIBP result
* `events.csv`, `meta.json`
* `healthkit.json`: written when recording stops, and copied to the Health outbox (see below)

## Apple Health

`healthkit.json` is already in HealthKit's vocabulary, so the iOS side has no interpretation to do:

| export | HealthKit type | notes |
|---|---|---|
| HR, per-minute median | `HKQuantityTypeIdentifierHeartRate` (count/min) | only live values (status 0xDC) |
| SpO2, per-minute median | `HKQuantityTypeIdentifierOxygenSaturation` (%, 0..1) | only live values |
| each NIBP result | `HKCorrelationTypeIdentifierBloodPressure` (systolic + diastolic, mmHg) | mean and pulse included as metadata |

Each object has a deterministic `sync_identifier`. Save it as `HKMetadataKeySyncIdentifier`
with `HKMetadataKeySyncVersion = 1`, and importing a session twice will update the same samples instead of duplicating them.
That is what makes automatic syncing safe to retry.

Limits on Apple's side: **HealthKit has no public way for third-party apps to write ECG
waveforms** (`HKElectrocardiogram` is read-only), and pleth/cuff waveforms have no HealthKit type.
Those stay in the session files. HR, SpO2 and BP all go into Health.

The iPhone side is [../ios/PropaqHealth](../ios/PropaqHealth). Apple only allows HealthKit writes from an app on the
iPhone itself. That app saves the readings with the sync IDs above. It gets the exports in one of two ways:

* **Your own server (recommended):** run [../relay](../relay) on it and create `Documents\PropaqMonitor\relay.json`
  containing `{"url": "https://your.domain/propaq", "token": "..."}`. A background thread uploads everything in the outbox
  and moves each file to `health_outbox\uploaded\`. Files the relay rejects go to `health_outbox\rejected\`.
  If the server can't be reached it retries every 5 min. `propaq_monitor.exe --relay > relay.txt 2>&1` does one upload pass and reports.
  `PROPAQ_RELAY_URL` / `PROPAQ_RELAY_TOKEN` override the file.
* **A synced folder:** when iCloud Drive is installed, the outbox is `%USERPROFILE%\iCloudDrive\PropaqMonitor\health_outbox`.
  Otherwise it is `Documents\PropaqMonitor\health_outbox`. Set `PROPAQ_OUTBOX` to choose another folder.

## Unverified

* ECG scale and offset (needs a capture with leads attached).
* The meaning of the cuff bit-14 events and of cuff bit 13.
* Numeric status bits beyond "0xDC live / 0xC4 repeated / others = no value".
