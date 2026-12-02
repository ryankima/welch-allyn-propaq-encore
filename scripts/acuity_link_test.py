#!/usr/bin/env python3
"""
One-shot AcuityLink connection test. Writes everything to acuity_test_log.txt
next to this script so it can be reviewed afterwards.

    python acuity_link_test.py            (auto-detects the port)
    python acuity_link_test.py COM3
"""
import os
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from propaq_acuity import (WAKE, FrameParser, enable_channels, msg_read,
                           decode_stream, describe)
import serial
from serial.tools import list_ports

LOG = os.path.join(os.path.dirname(os.path.abspath(__file__)), "acuity_test_log.txt")
log_f = open(LOG, "w")


def log(*a):
    s = " ".join(str(x) for x in a)
    print(s)
    log_f.write(s + "\n")
    log_f.flush()


def pick_port():
    if len(sys.argv) > 1:
        return sys.argv[1]
    ports = list(list_ports.comports())
    for p in ports:
        log("found port:", p.device, "|", p.description, "|", p.hwid)
    if not ports:
        log("NO SERIAL PORTS FOUND")
        sys.exit(1)
    usb = [p for p in ports if "USB" in (p.hwid or "").upper()] or ports
    return usb[0].device


def listen(ser, parser, seconds, tag):
    end = time.time() + seconds
    raw = bytearray()
    frames = []
    while time.time() < end:
        d = ser.read(512)
        if d:
            raw += d
            frames += parser.feed(d)
    log("[%s] %d raw bytes, %d valid frames, crc errors so far %d" %
        (tag, len(raw), len(frames), parser.crc_errors))
    if raw:
        log("[%s] first raw bytes: %s" % (tag, raw[:96].hex(" ")))
    return raw, frames


def attempt(port, baud):
    log("\n==== %s @ %d baud ====" % (port, baud))
    ser = serial.Serial(port, baud, timeout=0.05)
    ser.rts = True
    ser.dtr = True
    p = FrameParser()
    try:
        ser.reset_input_buffer()
        listen(ser, p, 1.5, "idle before wake (expect silence)")

        log("TX wake:", WAKE.hex(" "))
        ser.write(WAKE)
        raw, frames = listen(ser, p, 3.0, "after wake")
        for f in frames:
            log("   <-", describe(f))
        if not frames:
            return False

        f = enable_channels(0x01)
        log("TX enable ECG:", f.hex(" "))
        ser.write(f)
        t0 = time.time()
        stream_frames = 0
        ecg = []
        other = []
        seqs = []
        while time.time() - t0 < 10:
            for fr in p.feed(ser.read(512)):
                if fr[0] == 0x35:
                    stream_frames += 1
                    for seq, ch, half, s in decode_stream(fr):
                        seqs.append(seq)
                        if ch == 1 and s:
                            ecg += s
                else:
                    other.append(fr)
            if 4.9 < time.time() - t0 < 5.0:
                hr = msg_read(4, [0x01])
                log("TX read HR:", hr.hex(" "))
                ser.write(hr)
                time.sleep(0.11)
        for fr in other[:20]:
            log("   <-", describe(fr))
        log("stream frames in 10 s: %d, ECG samples: %d (%.0f samples/s)" %
            (stream_frames, len(ecg), len(ecg) / 10.0))
        if ecg:
            log("ECG first 64 samples:", ecg[:64])
            log("ECG min/max: %d / %d" % (min(ecg), max(ecg)))
            log("seq numbers seen (first 20):", seqs[:20])
        return True
    finally:
        ser.close()


try:
    port = pick_port()
    ok = attempt(port, 38400) or attempt(port, 19200)
    log("\nRESULT:", "device answered" if ok else "no framed reply at 38400 or 19200")
except Exception as e:
    import traceback
    log("EXCEPTION:", repr(e))
    log(traceback.format_exc())
finally:
    log_f.close()
