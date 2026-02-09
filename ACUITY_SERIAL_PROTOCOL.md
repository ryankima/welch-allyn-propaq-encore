# Propaq Encore AcuityLink serial protocol (recovered from the digital-board ROM)

Source: `ROM bins/welch_allyn_propaq_encore_rom.bin`. Disassembled directly; addresses
are CPU addresses. Confidence tags: **[verified]** = read straight from code/tables,
**[inferred]** = consistent with the code but not exercised on hardware yet.

## 0. ROM banking [verified]

The 256 KB dump is eight 32 KB chunks. Each chunk starts with a signature byte pair
`n, ~n` (chunk 0 starts with the reset LJMP instead).

* CPU `0x0000-0x7FFF` is always chunk 0 (common code, ISRs, C51 init table).
* CPU `0x8000-0xFFFF` is chunk *n*, where *n* = `P1[2:0]`.
* Bank-select stubs are at `0x0A00 + 8n` (`ORL P1,#7 ; ANL P1,#(0xF8|n) ; RET`).
* Cross-bank call thunks look like `MOV DPTR,#target ; AJMP 0x1000+0x19*n`.
* The 305 thunks found in common code all land on function entries in chunk *n*, and on none of the other chunks.

So ROM offset = `(A15 ? P1[2:0] : 0) * 0x8000 + (A & 0x7FFF)`. The protocol code is in
**bank 2** (file offset 0x10000-0x17FFF). The waveform packer is in **bank 4**
(0x20000-0x27FFF).

## 1. Hardware [verified]

* External UART: **TL16C550C at XDATA 0xFE00-0xFE07** on the 80C320 bus, interrupting on **INT0**
  (ISR at 0x383B). It drives the RJ12 RS-423 AcuityLink jack. The service loop test
  (ISR branch 0x39C6) is the 0x55/0xAA echo you already observed on this UART.
* The 9-bit, 168 kbaud board-to-board link is a separate path: the 80C320's own
  serial port 0 (`SCON0=0xF0`, vector 0x0023 → 0x3554). It does not go through the 16550.
* Init (0x63C4): LCR=0x03 (8N1), divisor latch = 0x0003, FCR=0xC7 (FIFO on, 14-byte
  trigger), IER=0x05 (RX data + line status). With the standard 1.8432 MHz clock this gives **38400 8N1**.
* Divisor table at XDATA 0x0C3E (C51 init data): `12, 8, 6, 4, 3, 2, 1` = 9600, 14400,
  19200, 28800, **38400 (index 4, default)**, 57600, 115200. The index is held in
  XDATA 0x671A, which is group 2 item 0x21 (range 0..6) [inferred: host-settable baud].
* The 16550's DCD (MSR bit 7) is read by a front-panel/input scanner (0x0701), and RI/DSR are read at
  0x5DDF. None of these gate the protocol. Flow control is not required by the code.

## 2. Session start: the wake sequence [verified]

At power-up the port runs in **raw mode** (bit `23.0` = 0). In raw mode the ISR dumps every
byte into a 256-byte ring at XDATA 0x0900, with the write index at 0x1900 and the read index at 0x1901.
The network task (bank 2, 0xADED; it only runs if XDATA 0x0C26 bit 7 is set, i.e. the Acuity option is enabled)
calls 0xB580, which matches the ring against three byte patterns from the C51 init table:

| pattern (XDATA) | bytes | effect |
|---|---|---|
| 0x0CD3 | `02 FD 08 01 09` | **connect**: switch to framed mode, reply group 8 item 0x81 |
| 0x0CD9 | `F1 32` | set baud index 4 (38400) and re-init the UART |
| 0x0CDB | `00 E6` | set baud index 2 (19200) and re-init the UART |

This is why the device stays silent: nothing is transmitted until the host sends
`02 FD 08 01 09`. [inferred] The two 2-byte patterns look like autobaud probes. Random
traffic containing `00 E6` would drop the port to 19200, which may explain the
"serial communication not working" warning you saw after sending a burst.

## 3. Link-layer frame (both directions) [verified]

```
+-----+------+----------------------+--------+--------+
| LEN | ~LEN | payload (LEN bytes)  | CRC lo | CRC hi |
+-----+------+----------------------+--------+--------+
LEN = 1..250 (0x01..0xFA)     CRC = CRC-16/KERMIT over payload only
                               (poly 0x1021 reflected/0x8408, init 0, no xorout)
```

* RX (ISR 0x38AE-0x393C) uses the shift/xor form of the CRC. I transcribed it literally and checked it against
  CRC-16/KERMIT on random data. A frame is accepted when the running CRC over
  payload+CRC is 0.
* TX (bank 2 0xBA23) uses a 256-entry table at CODE 0x85D4, which is the KERMIT table.
* Resync: a zero byte or a byte ≥ 0xFB is ignored while hunting for LEN. If the ~LEN
  check fails, that byte is retried as a new LEN.
* On a CRC error the firmware bumps an error counter (0x0CDE) and queues an error report (code 5).
* TX goes out 16 bytes per THRE interrupt from one of four buffers (0x0A00, 0x0B00 =
  waveform double-buffer; 0x65E9 = replies; 0x671B = reports).

## 4. Message layer [verified]

`payload[0]` = `(class << 4) | group`, followed by a list of items.

| class | dir | meaning |
|---|---|---|
| 0 | host→dev | WRITE: `item, value…` repeated |
| 1 | host→dev | READ: `item, item, …` |
| 2 | dev→host | reply (reads; write-ack is item 0x81) |
| 3 | dev→host | report; `0x35` is the waveform stream (§5) |

* Item code bit 7 means an indexed/array item.
* The group table is at CODE 0x87D4 in bank 2, 6 bytes per group: `perm, min_code, max_code, max_array_code, desc_ptr`.
* Each item has a 13-byte descriptor: `flags, sec[3], size, var_addr(2), min(2), max(2), callback(2)`.
* Descriptor flag bits 4/5/6/7 allow class 0/1/2/3 for that item.
* Write values are range-checked. 2-byte values are sent **little-endian** and treated as 12-bit signed (bank 2 0xBCF4).
* Errors are reported with codes 1-10 (0xC291 / 0xC29E / 0xC2C1 …): 2 = bad item, 3 = security, 4 = out of range, 5 = CRC, 7 = too many channels.

Groups (full dump in `acuity_item_dictionary.txt`):

| g | contents (from variable ranges) |
|---|---|
| 0 | alarm limits (HR 27-250, NIBP, SpO2 50-100, temps …), writable |
| 1 | monitor settings (lead, gain, filters, modes) |
| 2 | system/network status, IDs, baud index (item 0x21) |
| 3 | 16 × 32-byte text blocks (patient ID / labels) |
| 4 | **live numerics**, read/report only (HR, NIBP S/D/M, SpO2, T1/T2, IBP…), 3 bytes each |
| 5 | **stream control**: item 01 = channel mask 1-8, item 05 = mask 9-16, item 03 = restart, item 04 = host type (0..16) |
| 6 | commands (print, snapshot …) |
| 7 | per-parameter alarm/status words |
| 8 | link control; item 0x81 is the connect/ACK reply |

## 5. Waveform stream (payload 0x35) [verified]

Built in bank 4 (0xCA46-0xCD00) straight from the analog board's waveform packets.
Analog packet type `(ch<<4)|4` on the 9-bit link becomes channel `ch` here:
0x14 → ch1 **ECG**, 0x54 → ch5 pressure, 0x64 → ch6 SpO2 pleth.

```
0x35, seq, record, record, …          (each frame = 2 passes over enabled channels)
record header: bit7 = no data this pass, bit6 = pass parity, bit4 = 12-bit packed,
               bits3..0 = channel
```

| ch | data bytes after header | format |
|---|---|---|
| 1, 2, 9, 10 | 16 | 8 × uint16 LE, copied raw from the analog packet (ECG = ch1) |
| 3, 4 | 6 | 4 × 12-bit packed `[lo0][hi0<<4 \| hi1][lo1]` |
| 5 | 1 + 16 or 1 + 2 | sub-format byte 3 (16 bytes) or 2 (2 bytes), depending on group 5 item 04 |
| 6 | 8 | 4 × 12-bit packed + 1 × uint16 LE |
| 7, 8 | 2 | uint16 LE |

**Channel 5 = NIBP cuff pressure [verified on hardware 2026-12-01].** Sub-format 2 is
always used with the default host type: one uint16 LE per pass, about **22.8 Hz**.

```
bit 15     cuff cycle active (0 while idle; idle samples read 0..4)
bit 14     event flag: fired at a few inflation steps and about 8 times during deflation
           (meaning unconfirmed, possibly a deflation step or a detected pulse)
bit 13     unknown (never seen set)
bits 12..0 cuff pressure, 0.1 mmHg, two's complement (idle drift reads 0x1FFD-0x1FFF = -0.3..-0.1)
```

One measurement (result 135/87, MAP 105, PR 62): inflate from 0 to 175 mmHg in about 7 s,
step-bleed at about 5 mmHg/s, then dump at about 76 mmHg (below diastolic). With a 1 s detrend,
the pulse oscillations are clearly visible (±2 mmHg) and peak near 105–110 mmHg, as expected at MAP.
So the oscillometric raw signal is available, not just the result. See `scripts/nibp_test.py` and `scripts/nibp_cuff.png`.

The number of channels allowed depends on link speed and host type (bank 2 0xF6BA):
8 at 38400. Writing a mask that exceeds the limit returns error 7 and the old mask is restored.

## 5a. NIBP numerics [verified on hardware]

Group 4 items: **02 = systolic, 03 = diastolic, 04 = mean, 10 = NIBP pulse rate**, plus
01 (HR), which takes the NIBP pulse rate when there is no ECG. Each is `status, lo, hi`. Status 0x80 = no
reading, **0xDC** = the first report of a new reading, and **0xC4** = the same reading on later reports (about 1 s later onward).
The result appeared about 0.7 s after the cuff dumped. Group 4 reports arrive about once a second without polling.

## 5b. Keepalive [verified on hardware]

The monitor **stops transmitting about 5 s after the wake** unless the host writes
**group 8 item 05** (`02 FD 08 05 <crc>`), which it acknowledges with `25 81 02 00 05`. Sending it once a second
kept a 30 s test and a full NIBP cycle alive. Reads (e.g. g2/g4) do **not** keep the session alive.
Group 8 item 04 appears to end the session (no traffic afterwards).

Host note: with the Prolific USB-serial driver, `pyserial` `read(n)` with a timeout can
block forever. Read only `in_waiting` bytes.

## 6. Minimal session

```
host → 02 FD 08 01 09                      wake (raw)
dev  → [LEN ~LEN 28 81 … CRC]              connect ack (group 8, item 0x81)
host → 03 FC 05 01 01 EC 31                write g5 item01 = 0x01 (enable ch1 = ECG)
dev  → [.. 25 81 ..]                        write ack
dev  → [.. 35 seq 01 <16B> 41 <16B> ..]    ECG stream, continuous
host → 02 FD 14 01 78 E3                   read g4 item01 (HR), optional
```

`scripts/propaq_acuity.py` implements all of this (`--selftest` runs offline).

## 7. Open items

* The value encoding of group 4/7 reply items (3-byte numerics) is not yet confirmed on the wire.
* Session timeout: resolved, see §5b (g8 item 05 keepalive).
* Meaning of the ch5 bit-14 flag.
* Item meanings within groups 1/2/6 still need naming; the tables give sizes and ranges only.
* XDATA 0x0C26 bit 7 (Acuity option enable) must be set, or the network task never runs.
