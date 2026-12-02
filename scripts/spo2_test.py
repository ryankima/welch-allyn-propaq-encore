#!/usr/bin/env python3
"""
Read SpO2 over the AcuityLink port and log everything to spo2_test_log.txt.

    python spo2_test.py COM3

Group 4 item 0x0E = SpO2 (%, valid 50..100), item 0x0F = pulse rate from SpO2
(25..250). Each is 3 bytes on the wire; the layout is not confirmed yet, so the
raw bytes are logged together with the candidate decodings.
Stream channel 6 = SpO2 pleth waveform (enabled with group 5 item 01 bit 5).
"""
import os
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from propaq_acuity import WAKE, FrameParser, msg_write, msg_read, describe
import serial

LOG = os.path.join(os.path.dirname(os.path.abspath(__file__)), "spo2_test_log.txt")
logf = open(LOG, "w")


def log(*a):
    s = " ".join(str(x) for x in a)
    print(s)
    logf.write(s + "\n")
    logf.flush()


def items_3byte(body):
    """Split '<code> b0 b1 b2 ...' item lists (group 4 layout)."""
    out = {}
    i = 0
    while i + 3 < len(body):
        out[body[i]] = body[i + 1:i + 4]
        i += 4
    return out


def show(code, v):
    s, lo, hi = v
    log("   item %02X raw=%s | status=0x%02X value(lo,hi)=%d value(b1<<8|b2)=%d" %
        (code, v.hex(" "), s, lo | (hi << 8), (lo << 8) | hi))


port = sys.argv[1] if len(sys.argv) > 1 else "COM3"
ser = serial.Serial(port, 38400, timeout=0.05)
ser.rts = ser.dtr = True
p = FrameParser()

try:
    ser.write(WAKE)
    log("TX wake")
    time.sleep(1.0)
    for f in p.feed(ser.read(4096)):
        log("<-", describe(f))

    f = msg_write(5, [(0x01, bytes([0x20]))])      # stream channel 6 (pleth)
    log("TX enable pleth:", f.hex(" "))
    ser.write(f)

    t0 = time.time()
    stream_dumped = 0
    next_read = t0
    while time.time() - t0 < 15:
        if time.time() >= next_read:
            ser.write(msg_read(4, [0x0E, 0x0F]))
            next_read += 2.0
        for fr in p.feed(ser.read(1024)):
            hdr = fr[0]
            if hdr == 0x35:
                if stream_dumped < 8:
                    log("STREAM (%d B): %s" % (len(fr), fr.hex(" ")))
                    stream_dumped += 1
                continue
            if hdr & 0x0F == 4:
                # reply (0x24): items follow directly; report (0x34): seq byte first
                body = fr[1:] if hdr == 0x24 else fr[2:]
                it = items_3byte(body)
                if 0x0E in it or 0x0F in it:
                    log("[%.1fs] %s g4:" % (time.time() - t0,
                                            "REPLY" if hdr == 0x24 else "REPORT"))
                    for c in (0x0E, 0x0F):
                        if c in it:
                            show(c, it[c])
            elif hdr & 0x0F == 7:
                log("[%.1fs] g7 status: %s" % (time.time() - t0, fr.hex(" ")))
    log("CRC errors:", p.crc_errors)
finally:
    ser.close()
    logf.close()
