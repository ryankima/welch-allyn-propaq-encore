#!/usr/bin/env python3
"""
Watch everything the Propaq sends during an NIBP (cuff) measurement.

    python nibp_test.py COM3 [seconds]

Enables all stream channels 1-8, polls every group 4 numeric (logging only
changes) and group 7 status words, and logs every non-stream frame raw.
Per-channel stream samples go to nibp_stream.csv so a cuff-pressure waveform,
if there is one, can be plotted afterwards.

Group 4 guesses (from the item table, sec mask 0x02 = NIBP):
  02 = NIBP systolic (30..270), 03 = diastolic (20..250), 04 = mean (25..260),
  10 = pulse rate from NIBP.
"""
import os
import sys
import time
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from propaq_acuity import (WAKE, encode_frame, FrameParser, msg_write, msg_read, describe,
                           decode_stream, decode_numerics)
import serial

LOG = os.path.join(HERE, "nibp_test_log.txt")
CSV = os.path.join(HERE, "nibp_stream.csv")
logf = open(LOG, "w")
csv = open(CSV, "w")
csv.write("t,seq,ch,half,idx,value\n")


def log(*a):
    s = " ".join(str(x) for x in a)
    print(s, flush=True)
    logf.write(s + "\n")
    logf.flush()


port = sys.argv[1] if len(sys.argv) > 1 else "COM3"
dur = float(sys.argv[2]) if len(sys.argv) > 2 else 120
ser = serial.Serial(port, 38400, timeout=0.05, write_timeout=0.5)
ser.rts = ser.dtr = True
p = FrameParser()
KEEPALIVE = encode_frame(bytes([0x08, 0x05]))   # g8 item 05; without it the monitor goes quiet after ~5 s
G4 = [0x02, 0x03, 0x04, 0x10]   # NIBP S/D/M + NIBP pulse; big reads stall the monitor

_raw_write = ser.write


def safe_write(b):
    try:
        _raw_write(b)
    except serial.SerialTimeoutException:
        log("!! write timed out (%d bytes)" % len(b))


ser.write = safe_write


def rx():
    """Read only what is already buffered; blocking read() hangs on the Prolific driver."""
    n = ser.in_waiting
    if n:
        return ser.read(n)
    time.sleep(0.01)
    return b""

try:
    log("waiting for monitor (sending wake every 1 s)...")
    connected = False
    while not connected:          # retry until the monitor answers (e.g. after power-on)
        ser.write(WAKE)
        time.sleep(1.0)
        for f in p.feed(rx()):
            log("<-", describe(f))
            connected = connected or f[0] == 0x28
    log("connected")

    f = msg_write(5, [(0x01, bytes([0xFF]))])
    log("TX enable ch1-8:", f.hex(" "))
    ser.write(f)

    t0 = time.time()
    last_g4 = {}
    last_g7 = None
    counts = Counter()
    raw_shown = Counter()
    ch5_fmt = Counter()
    next_read = t0
    next_ka = t0
    while time.time() - t0 < dur:
        now = time.time()
        t = now - t0
        if now >= next_ka:
            ser.write(KEEPALIVE)
            next_ka += 1.0
        if now >= next_read:
            ser.write(msg_read(4, G4))
            next_read += 2.0
        for fr in p.feed(rx()):
            hdr = fr[0]
            if hdr == 0x35:
                i = 2
                for seq, ch, half, s in decode_stream(fr):
                    if s is None:
                        continue
                    counts[ch] += 1
                    for k, v in enumerate(s):
                        csv.write("%.3f,%d,%d,%d,%d,%d\n" % (t, seq, ch, half, k, v))
                if raw_shown["frame"] < 5 or (raw_shown["frame"] % 200 == 0):
                    log("[%.1fs] STREAM %s" % (t, fr.hex(" ")))
                raw_shown["frame"] += 1
                # note channel-5 sub-format bytes
                j = 2
                while j < len(fr):
                    h = fr[j]
                    if h & 0x0F == 5 and not h & 0x80 and j + 1 < len(fr):
                        ch5_fmt[fr[j + 1]] += 1
                    break
                continue
            if hdr & 0x0F == 4 and hdr >> 4 in (2, 3):
                body = fr[1:] if hdr == 0x24 else fr[2:]
                key = "g4" + str(hdr)
                if last_g4.get(key) != body:
                    log("[%.1fs] g4 %s %s" % (t, "REPLY" if hdr == 0x24 else "REPORT", fr.hex(" ")))
                    last_g4[key] = body
                continue
            if hdr & 0x0F == 7:
                body = fr[1:] if hdr == 0x27 else fr[2:]
                if body != last_g7:
                    log("[%.1fs] g7 %s" % (t, fr.hex(" ")))
                    last_g7 = body
                continue
            log("[%.1fs] <- %s" % (t, describe(fr)))
        csv.flush()
    log("stream records per channel:", dict(counts))
    log("CRC errors:", p.crc_errors)
finally:
    ser.close()
    logf.close()
    csv.close()
