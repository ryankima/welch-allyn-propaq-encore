#!/usr/bin/env python3
"""
Host-side driver for the Propaq Encore AcuityLink serial port (RJ12, RS-423).

Everything here was recovered from the digital-board ROM
(welch_allyn_propaq_encore_rom.bin). Addresses are CPU addresses; "bank N"
means P1[2:0]=N, i.e. dump offset N*0x8000 mapped at CPU 0x8000-0xFFFF.

  UART      TL16C550C at XDATA 0xFE00-0xFE07, INT0 ISR at 0x383B (common).
            Init 0x63C4: LCR=0x03 (8N1), divisor=3 (1.8432 MHz -> 38400),
            FCR=0xC7, IER=0x05.
  Wake      bank2 0xB580: in raw mode the firmware scans RX for the literal
            5 bytes 02 FD 08 01 09 (C51 init data -> XDATA 0x0CD3).
  Framing   ISR 0x38AE-0x393C:  LEN (1..0xFA), ~LEN, LEN payload bytes,
            CRC16 lo, CRC16 hi. CRC = CRC-16/KERMIT over the payload only.
  Messages  bank2 0xBE18.. : payload[0] = (class<<4)|group.
            Host->device: class 0 = WRITE items, class 1 = READ items.
            Device->host: class 2 = reply, class 3 = report.
            0x35 = waveform stream (bank4 0xCA46).

Usage:
  python propaq_acuity.py --port COM3 --ecg          # wake, enable ECG, dump
  python propaq_acuity.py --port COM3 --channels 1,6 --csv out.csv
  python propaq_acuity.py --selftest                 # offline checks
"""
import argparse
import struct
import sys
import time

WAKE = bytes([0x02, 0xFD, 0x08, 0x01, 0x09])

# ---------------------------------------------------------------- link layer
def crc16_kermit(data, crc=0):
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = (crc >> 1) ^ 0x8408 if crc & 1 else crc >> 1
    return crc


def encode_frame(payload):
    n = len(payload)
    if not 1 <= n <= 0xFA:
        raise ValueError("payload must be 1..250 bytes")
    c = crc16_kermit(payload)
    return bytes([n, n ^ 0xFF]) + bytes(payload) + bytes([c & 0xFF, c >> 8])


class FrameParser:
    """Byte-at-a-time parser that mirrors the device ISR's resync rules."""

    def __init__(self):
        self.reset()
        self.crc_errors = 0

    def reset(self):
        self.state = 0          # 0 = want LEN, 1 = want ~LEN, 2 = body
        self.n = 0
        self.buf = bytearray()

    def feed(self, data):
        out = []
        for b in data:
            if self.state == 0:
                if 0 < b < 0xFB:
                    self.n, self.state = b, 1
            elif self.state == 1:
                if b ^ self.n == 0xFF:
                    self.state, self.buf = 2, bytearray()
                elif 0 < b < 0xFB:        # ISR treats it as a new LEN
                    self.n = b
                else:
                    self.state = 0
            else:
                self.buf.append(b)
                if len(self.buf) == self.n + 2:
                    if crc16_kermit(self.buf) == 0:
                        out.append(bytes(self.buf[:-2]))
                    else:
                        self.crc_errors += 1
                    self.state = 0
        return out

# ------------------------------------------------------------ message layer
def msg_write(group, items):
    """items: list of (item_code, value_bytes).
    Values are sent as the descriptor size says: 1 byte, or 2 bytes
    little-endian (12-bit two's complement, see bank2 0xBCF4)."""
    p = bytearray([0x00 | (group & 0x0F)])
    for code, val in items:
        p.append(code)
        p += val
    return encode_frame(p)


def msg_read(group, codes):
    return encode_frame(bytes([0x10 | (group & 0x0F)]) + bytes(codes))


def enable_channels(mask_1_8, mask_9_16=0):
    """Group 5 item 01 -> channels 1-8, item 05 -> channels 9-16."""
    items = [(0x01, bytes([mask_1_8 & 0xFF]))]
    if mask_9_16:
        items.append((0x05, bytes([mask_9_16 & 0xFF])))
    return msg_write(5, items)

# ------------------------------------------------------------- 0x35 stream
# data bytes per record, from bank4 0xCAC7 jump table + 0xC8B6 length table
CH_LEN = {1: 16, 2: 16, 9: 16, 10: 16, 3: 6, 4: 6, 6: 8, 7: 2, 8: 2}
CH_NAME = {1: "ECG", 5: "NIBP cuff", 6: "SpO2 pleth"}


def unpack12(b):
    """3 bytes [lo0][hi0<<4|hi1][lo1] -> two 12-bit samples (bank4 0xCBD7)."""
    out = []
    for i in range(0, len(b) - 2, 3):
        out.append(((b[i + 1] >> 4) << 8) | b[i])
        out.append(((b[i + 1] & 0x0F) << 8) | b[i + 2])
    return out


def decode_stream(payload):
    """payload = frame body starting with 0x35. Yields (seq, ch, half, samples|None)."""
    if len(payload) < 2 or payload[0] != 0x35:
        return
    seq, i = payload[1], 2
    while i < len(payload):
        h = payload[i]; i += 1
        ch, half = h & 0x0F, (h >> 6) & 1
        if h & 0x80:                       # channel enabled but no new data
            yield seq, ch, half, None
            continue
        if ch == 5:                        # bank4 0xCC94: sub-format byte
            fmt = payload[i]; i += 1
            n = 16 if fmt == 3 else 2
        else:
            n = CH_LEN.get(ch)
            if n is None:
                return                     # unknown channel: stop parsing
        raw = payload[i:i + n]; i += n
        if ch == 6:
            # Verified on hardware: 4 x 12-bit words; low 8 bits = pleth sample,
            # top nibble = flags (0x8 seen once per beat near the upstroke,
            # probably a pulse marker). Trailing 2 bytes = coarse indicator that
            # follows the waveform (probably the pulse-amplitude bar); not used.
            yield seq, ch, half, [w & 0xFF for w in unpack12(raw[:6])]
        elif h & 0x10:
            yield seq, ch, half, unpack12(raw)
        else:
            yield seq, ch, half, list(struct.unpack("<%dH" % (n // 2), raw))


def pleth_flags(payload):
    """Per-sample flag nibbles for channel-6 records (beat markers etc.)."""
    out = []
    for i in range(2, len(payload) - 8):
        if payload[i] & 0x0F == 6 and not payload[i] & 0x80:
            w = unpack12(payload[i + 1:i + 7])
            out.append([x >> 8 for x in w])
    return out


def decode_numerics(payload):
    """Group 4 reply (0x24) or report (0x34, seq byte first) -> {item: (status, value)}.
    Verified on hardware: 3 bytes per item = status, value lo, value hi.
    status 0xDC = valid reading, 0x80 = no reading (e.g. sensor off)."""
    body = payload[1:] if payload[0] == 0x24 else payload[2:]
    out = {}
    for k in range(0, len(body) - 3, 4):
        code, st, lo, hi = body[k:k + 4]
        val = lo | (hi << 8)
        if val & 0x8000:
            val -= 0x10000
        out[code] = (st, val)
    return out


NUMERIC_NAME = {0x01: "HR", 0x02: "NIBP sys", 0x03: "NIBP dia", 0x04: "NIBP mean",
                0x0E: "SpO2", 0x0F: "SpO2 pulse", 0x10: "NIBP pulse"}

# g8 item 05 written about once a second keeps the session alive. Without it the
# monitor stops sending about 5 s after the wake (verified on hardware 2026-12-01).
def keepalive_frame():
    return encode_frame(bytes([0x08, 0x05]))


def nibp_cuff(sample):
    """Channel 5, sub-format 2 (1 x uint16 per pass, ~22.8 Hz). Verified on hardware:
    bit15 = cuff cycle active, bit14 = event flag (fires at inflation steps and
    during deflation, meaning unconfirmed), bits12..0 = cuff pressure in 0.1 mmHg, signed.
    Returns (active, flag, mmHg)."""
    raw = sample & 0x1FFF
    if raw & 0x1000:               # 13-bit two's complement (idle drift: 0x1FFF = -0.1)
        raw -= 0x2000
    return bool(sample & 0x8000), bool(sample & 0x4000), raw / 10.0


def describe(payload):
    cls, grp = payload[0] >> 4, payload[0] & 0x0F
    kind = {0: "WRITE", 1: "READ", 2: "REPLY", 3: "REPORT"}.get(cls, "cls%d" % cls)
    return "%s g%d: %s" % (kind, grp, payload[1:].hex(" "))

# ------------------------------------------------------------------ runtime
def run(args):
    import serial  # pyserial
    ser = serial.Serial(args.port, 38400, bytesize=8, parity="N", stopbits=1,
                        timeout=0.05, rtscts=False)
    ser.rts = True
    ser.dtr = True
    parser = FrameParser()
    csv = open(args.csv, "w") if args.csv else None
    if csv:
        csv.write("host_time,seq,channel,half,index,value\n")

    mask = 0
    for c in args.channels:
        mask |= 1 << (c - 1)

    def rx():
        # Only read what is buffered: a blocking read() can hang forever on the
        # Prolific USB-serial driver.
        n = ser.in_waiting
        if n:
            return ser.read(n)
        time.sleep(0.01)
        return b""

    def pump(seconds):
        end = time.time() + seconds
        got = []
        while time.time() < end:
            got += parser.feed(rx())
        return got

    print("-> wake", WAKE.hex(" "))
    ser.write(WAKE)
    for p in pump(1.0):
        print("<-", describe(p))

    f = enable_channels(mask & 0xFF, mask >> 8)
    print("-> enable channels mask=0x%04X:" % mask, f.hex(" "))
    ser.write(f)

    last_keepalive = time.time()
    try:
        while True:
            for p in parser.feed(rx()):
                if p[0] == 0x35:
                    for seq, ch, half, s in decode_stream(p):
                        if s is None:
                            continue
                        if csv:
                            t = time.time()
                            for k, v in enumerate(s):
                                csv.write("%.4f,%d,%d,%d,%d,%d\n" % (t, seq, ch, half, k, v))
                        elif not args.quiet:
                            print("ch%-2d %-12s seq=%3d h=%d %s" % (
                                ch, CH_NAME.get(ch, ""), seq, half, s))
                else:
                    print("<-", describe(p))
            if args.keepalive and time.time() - last_keepalive > args.keepalive:
                ser.write(keepalive_frame())     # g8 item 05: keeps the session up
                last_keepalive = time.time()
    except KeyboardInterrupt:
        pass
    finally:
        print("CRC errors seen:", parser.crc_errors)
        ser.close()
        if csv:
            csv.close()

# ----------------------------------------------------------------- selftest
def selftest():
    # 1. literal transcription of the ISR CRC step (ROM 0x38FD-0x3914)
    def isr_step(r4, r7, a):
        a ^= r4; r4 = a
        a = ((a << 4) | (a >> 4)) & 0xF0; r4 ^= a
        a = ((a >> 1) | ((a & 1) << 7)) & 0xFF; a ^= r7
        a, r4 = r4, a; r7 = a
        a = ((a << 4) | (a >> 4)) & 0x0F; r4 ^= a
        c = a & 1; a >>= 1; r7 ^= a
        a = ((c << 7) | (a >> 1)) & 0x80; r4 ^= a
        return r4, r7
    import random
    for _ in range(500):
        d = bytes(random.randrange(256) for _ in range(random.randrange(1, 60)))
        r4 = r7 = 0
        for b in d:
            r4, r7 = isr_step(r4, r7, b)
        assert (r7 << 8 | r4) == crc16_kermit(d)
    # 2. frames we build are accepted by the ISR-equivalent parser, even after junk
    p = FrameParser()
    f = enable_channels(0x01)
    assert p.feed(b"\x00\xff\x13" + f) == [bytes([0x05, 0x01, 0x01])]
    # 3. stream decoder on a synthetic frame shaped like bank4 0xCB7B output
    body = bytes([0x35, 7, 0x01]) + struct.pack("<8H", *range(1000, 1008)) \
        + bytes([0x41]) + struct.pack("<8H", *range(2000, 2008)) + bytes([0x86])
    out = list(decode_stream(p.feed(encode_frame(body))[0]))
    assert out[0] == (7, 1, 0, list(range(1000, 1008)))
    assert out[1] == (7, 1, 1, list(range(2000, 2008)))
    assert out[2] == (7, 6, 0, None)
    # 4. real pleth frame and SpO2 reply captured from the device (2026-12-01)
    real = bytes.fromhex("35021" "68f00999d08a0899956a200a2a200a29999")
    out = list(decode_stream(real))
    assert out[0] == (2, 6, 0, [0x8f, 0x99, 0x9d, 0xa0]), out
    assert out[1] == (2, 6, 1, [0xa2, 0xa2, 0xa2, 0xa2]), out
    assert pleth_flags(real)[0] == [0, 0, 0, 8]
    num = decode_numerics(bytes.fromhex("240edc60000fdc4500"))
    assert num == {0x0E: (0xDC, 96), 0x0F: (0xDC, 69)}, num
    assert nibp_cuff(0x8000 | 1729) == (True, False, 172.9)
    assert keepalive_frame()[2:4] == bytes([0x08, 0x05])
    print("wake        :", WAKE.hex(" "))
    print("enable ECG  :", enable_channels(0x01).hex(" "))
    print("read HR(g4) :", msg_read(4, [0x01]).hex(" "))
    print("selftest OK")


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--port")
    ap.add_argument("--ecg", action="store_true", help="shortcut for --channels 1")
    ap.add_argument("--channels", default="", help="comma list, 1=ECG 5=pressure 6=pleth")
    ap.add_argument("--csv")
    ap.add_argument("--keepalive", type=float, default=1.0)
    ap.add_argument("--quiet", action="store_true")
    ap.add_argument("--selftest", action="store_true")
    a = ap.parse_args()
    if a.selftest:
        selftest(); sys.exit(0)
    a.channels = [int(x) for x in a.channels.split(",") if x] or [1]  # default: ECG
    if not a.port:
        ap.error("--port required")
    run(a)
