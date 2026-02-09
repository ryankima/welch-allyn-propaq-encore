//! Propaq Encore AcuityLink wire protocol (see ../../ACUITY_SERIAL_PROTOCOL.md).
//!
//! Frame: LEN, ~LEN, payload[LEN], CRC16/KERMIT(payload) little-endian.
//! payload[0] = (class << 4) | group. 0x35 = waveform stream.

/// Raw-mode wake pattern; the monitor answers with a g8 item 0x81 reply.
pub const WAKE: [u8; 5] = [0x02, 0xFD, 0x08, 0x01, 0x09];

/// Waveform passes per second (2 passes per 0x35 frame). Measured over 240 s
/// on hardware: 22.74 passes/s (ch5 = 1 sample/pass, ch6 = 4, ch1 = 8).
pub const PASS_HZ: f64 = 22.74;

pub fn crc16_kermit(data: &[u8]) -> u16 {
    let mut crc: u16 = 0;
    for &b in data {
        crc ^= b as u16;
        for _ in 0..8 {
            crc = if crc & 1 != 0 { (crc >> 1) ^ 0x8408 } else { crc >> 1 };
        }
    }
    crc
}

pub fn encode_frame(payload: &[u8]) -> Vec<u8> {
    assert!((1..=0xFA).contains(&payload.len()));
    let n = payload.len() as u8;
    let c = crc16_kermit(payload);
    let mut f = Vec::with_capacity(payload.len() + 4);
    f.extend_from_slice(&[n, !n]);
    f.extend_from_slice(payload);
    f.extend_from_slice(&c.to_le_bytes());
    f
}

/// Class-0 write of single-byte items.
pub fn msg_write(group: u8, items: &[(u8, &[u8])]) -> Vec<u8> {
    let mut p = vec![group & 0x0F];
    for (code, val) in items {
        p.push(*code);
        p.extend_from_slice(val);
    }
    encode_frame(&p)
}

#[allow(dead_code)] // handy for experiments; group-4 reports arrive unpolled
pub fn msg_read(group: u8, codes: &[u8]) -> Vec<u8> {
    let mut p = vec![0x10 | (group & 0x0F)];
    p.extend_from_slice(codes);
    encode_frame(&p)
}

/// Group 5 item 01: stream channel mask for channels 1-8.
pub fn enable_channels(mask: u8) -> Vec<u8> {
    msg_write(5, &[(0x01, &[mask])])
}

/// Group 8 item 05. Must be sent about once a second, or the monitor stops
/// transmitting about 5 s after the wake (verified on hardware).
pub fn keepalive() -> Vec<u8> {
    encode_frame(&[0x08, 0x05])
}

/// Byte-at-a-time frame parser mirroring the device ISR's resync rules.
#[derive(Default)]
pub struct FrameParser {
    state: u8,
    n: u8,
    buf: Vec<u8>,
    pub crc_errors: u64,
}

impl FrameParser {
    pub fn feed(&mut self, data: &[u8], out: &mut Vec<Vec<u8>>) {
        for &b in data {
            match self.state {
                0 => {
                    if b > 0 && b < 0xFB {
                        self.n = b;
                        self.state = 1;
                    }
                }
                1 => {
                    if b ^ self.n == 0xFF {
                        self.state = 2;
                        self.buf.clear();
                    } else if b > 0 && b < 0xFB {
                        self.n = b;
                    } else {
                        self.state = 0;
                    }
                }
                _ => {
                    self.buf.push(b);
                    if self.buf.len() == self.n as usize + 2 {
                        if crc16_kermit(&self.buf) == 0 {
                            self.buf.truncate(self.n as usize);
                            out.push(std::mem::take(&mut self.buf));
                        } else {
                            self.crc_errors += 1;
                        }
                        self.state = 0;
                    }
                }
            }
        }
    }
}

/// Stream channels.
pub const CH_ECG: u8 = 1;
pub const CH_CUFF: u8 = 5;
pub const CH_PLETH: u8 = 6;

pub fn channel_name(ch: u8) -> &'static str {
    match ch {
        1 => "ECG",
        2 => "ch2",
        3 => "ch3",
        4 => "ch4",
        5 => "NIBP cuff",
        6 => "SpO2 pleth",
        7 => "ch7",
        8 => "ch8",
        _ => "?",
    }
}

/// Sample flags.
pub const F_CUFF_ACTIVE: u8 = 0x01; // ch5 bit 15
pub const F_EVENT: u8 = 0x02; // ch5 bit 14 / ch6 flag nibble 0x8 (beat marker)

fn unpack12(b: &[u8], out: &mut Vec<u16>) {
    let mut i = 0;
    while i + 2 < b.len() {
        out.push((((b[i + 1] >> 4) as u16) << 8) | b[i] as u16);
        out.push((((b[i + 1] & 0x0F) as u16) << 8) | b[i + 2] as u16);
        i += 3;
    }
}

/// One decoded stream record.
pub struct Record<'a> {
    #[allow(dead_code)]
    pub seq: u8,
    pub ch: u8,
    pub half: u8,
    /// (value, flags). Units: ch5 mmHg; ch6 raw 0..255; others raw counts.
    pub samples: &'a [(f32, u8)],
}

/// Decode a 0x35 payload, calling `f` for each record that carries data.
pub fn decode_stream(payload: &[u8], mut f: impl FnMut(Record)) {
    if payload.len() < 2 || payload[0] != 0x35 {
        return;
    }
    let seq = payload[1];
    let mut i = 2;
    let mut words: Vec<u16> = Vec::with_capacity(8);
    let mut samples: Vec<(f32, u8)> = Vec::with_capacity(8);
    while i < payload.len() {
        let h = payload[i];
        i += 1;
        let ch = h & 0x0F;
        let half = (h >> 6) & 1;
        if h & 0x80 != 0 {
            continue; // channel enabled, nothing this pass
        }
        let n = match ch {
            1 | 2 | 9 | 10 => 16,
            3 | 4 => 6,
            6 => 8,
            7 | 8 => 2,
            5 => {
                let Some(&fmt) = payload.get(i) else { return };
                i += 1;
                if fmt == 3 { 16 } else { 2 }
            }
            _ => return, // unknown channel: cannot find the next header
        };
        let Some(raw) = payload.get(i..i + n) else { return };
        i += n;
        words.clear();
        samples.clear();
        match ch {
            6 => {
                // 4 x 12-bit: low 8 bits = pleth, top nibble = flags (0x8 = beat)
                unpack12(&raw[..6], &mut words);
                for &w in &words {
                    let fl = if w & 0x800 != 0 { F_EVENT } else { 0 };
                    samples.push(((w & 0xFF) as f32, fl));
                }
            }
            5 => {
                for c in raw.chunks_exact(2) {
                    let w = u16::from_le_bytes([c[0], c[1]]);
                    let mut fl = 0;
                    if w & 0x8000 != 0 {
                        fl |= F_CUFF_ACTIVE;
                    }
                    if w & 0x4000 != 0 {
                        fl |= F_EVENT;
                    }
                    // 13-bit two's complement, 0.1 mmHg (idle drift reads 0x1FFF = -0.1)
                    let raw = ((w & 0x1FFF) as i16) << 3 >> 3;
                    samples.push((raw as f32 / 10.0, fl));
                }
            }
            _ => {
                if h & 0x10 != 0 {
                    unpack12(raw, &mut words);
                } else {
                    words.extend(raw.chunks_exact(2).map(|c| u16::from_le_bytes([c[0], c[1]])));
                }
                samples.extend(words.iter().map(|&w| (w as f32, 0)));
            }
        }
        f(Record { seq, ch, half, samples: &samples });
    }
}

/// Group 4 numerics (reply 0x24 or report 0x34 with a seq byte):
/// 4 bytes per item = code, status, value lo, value hi.
pub fn decode_numerics(payload: &[u8]) -> Vec<(u8, u8, i16)> {
    let body = match payload.first() {
        Some(0x24) => &payload[1..],
        Some(0x34) if payload.len() > 1 => &payload[2..],
        _ => return Vec::new(),
    };
    body.chunks_exact(4)
        .filter(|c| c[0] < 0x80)
        .map(|c| (c[0], c[1], i16::from_le_bytes([c[2], c[3]])))
        .collect()
}

/// Status byte heuristic from hardware captures: 0xDC = new valid reading,
/// 0xC4 = same reading, later; 0x80 / 0xFF / 0xDF / 0x5F = no reading.
pub fn status_valid(s: u8) -> bool {
    s & 0xC3 == 0xC0
}
pub fn status_fresh(s: u8) -> bool {
    status_valid(s) && s & 0x18 == 0x18
}

/// Group 4 item names (from the ROM item table + hardware checks).
pub fn numeric_name(code: u8) -> Option<&'static str> {
    Some(match code {
        0x01 => "HR",
        0x02 => "NIBP sys",
        0x03 => "NIBP dia",
        0x04 => "NIBP mean",
        0x0E => "SpO2",
        0x0F => "SpO2 pulse",
        0x10 => "NIBP pulse",
        _ => return None,
    })
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn frames_roundtrip_through_parser() {
        let mut p = FrameParser::default();
        let mut out = Vec::new();
        let mut junk = vec![0x00, 0xFF, 0x13];
        junk.extend(enable_channels(0x01));
        p.feed(&junk, &mut out);
        assert_eq!(out, vec![vec![0x05, 0x01, 0x01]]);
        assert_eq!(enable_channels(0x01), [0x03, 0xFC, 0x05, 0x01, 0x01, 0xEC, 0x31]);
        assert_eq!(msg_read(4, &[0x01]), [0x02, 0xFD, 0x14, 0x01, 0x78, 0xE3]);
    }

    #[test]
    fn real_pleth_frame() {
        let real = hex("35 02 16 8f 00 99 9d 08 a0 89 99 56 a2 00 a2 a2 00 a2 99 99".to_string());
        let mut recs = Vec::new();
        decode_stream(&real, |r| recs.push((r.ch, r.half, r.samples.to_vec())));
        assert_eq!(recs[0].0, 6);
        let v: Vec<f32> = recs[0].2.iter().map(|s| s.0).collect();
        assert_eq!(v, [143.0, 153.0, 157.0, 160.0]);
        assert_eq!(recs[0].2[3].1, F_EVENT); // beat marker
        assert_eq!(recs[1].1, 1);
    }

    #[test]
    fn real_cuff_and_idle_frame() {
        // captured 2026-12-01 with all channels enabled, cuff idle
        let f = hex("35 00 16 78 00 76 73 00 71 66 55 16 80 00 80 80 00 80 00 00 05 02 00 00 81 82 83 84 \
                     87 88 56 80 00 80 80 00 80 00 00 45 02 00 00 c1 c2 c3 c4 c7 c8"
            .to_string());
        let mut chans = Vec::new();
        decode_stream(&f, |r| chans.push((r.ch, r.samples.to_vec())));
        assert_eq!(chans.iter().map(|c| c.0).collect::<Vec<_>>(), [6, 6, 5, 6, 5]);
        assert_eq!(chans[2].1, vec![(0.0, 0)]);
        // active cuff sample 0x8000 | 1729
        let w = (0x8000u16 | 1729).to_le_bytes();
        let f = [0x35, 0, 0x05, 0x02, w[0], w[1]];
        decode_stream(&f, |r| assert_eq!(r.samples, &[(172.9, F_CUFF_ACTIVE)]));
        // idle zero-drift sample seen on hardware: 8191 -> -0.1 mmHg
        let f = [0x35, 0, 0x05, 0x02, 0xFF, 0x1F];
        decode_stream(&f, |r| assert_eq!(r.samples, &[(-0.1, 0)]));
    }

    #[test]
    fn real_numerics() {
        let r = hex("2402dc870003dc570004dc690010dc3e00".to_string());
        assert_eq!(
            decode_numerics(&r),
            vec![(2, 0xDC, 135), (3, 0xDC, 87), (4, 0xDC, 105), (0x10, 0xDC, 62)]
        );
        assert!(status_valid(0xDC) && status_fresh(0xDC));
        assert!(status_valid(0xC4) && !status_fresh(0xC4));
        for s in [0x80, 0xFF, 0xDF, 0x5F] {
            assert!(!status_valid(s), "{s:02X}");
        }
    }

    #[test]
    fn keepalive_frame() {
        let k = keepalive();
        assert_eq!(&k[..4], &[0x02, 0xFD, 0x08, 0x05]);
    }

    fn hex(s: String) -> Vec<u8> {
        let s: String = s.chars().filter(|c| !c.is_whitespace() && *c != '\\').collect();
        (0..s.len()).step_by(2).map(|i| u8::from_str_radix(&s[i..i + 2], 16).unwrap()).collect()
    }
}
