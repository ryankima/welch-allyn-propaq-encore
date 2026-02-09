"""Produce a human-readable, commented 8051/80C320 firmware listing."""
from pathlib import Path
import sys

PAGE = 0x10000

SFR = {
    0x81: "SP", 0x82: "DPL", 0x83: "DPH", 0x84: "DPL1", 0x85: "DPH1",
    0x86: "DPS", 0x87: "PCON", 0x88: "TCON", 0x89: "TMOD", 0x8A: "TL0",
    0x8B: "TL1", 0x8C: "TH0", 0x8D: "TH1", 0x8E: "CKCON", 0x90: "P1",
    0x91: "EXIF", 0x98: "SCON0", 0x99: "SBUF0", 0xA0: "P2", 0xA8: "IE",
    0xA9: "SADDR0", 0xB0: "P3", 0xB8: "IP", 0xB9: "SADEN0", 0xC5: "STATUS",
    0xC8: "T2CON", 0xC9: "T2MOD", 0xCA: "RCAP2L", 0xCB: "RCAP2H",
    0xCC: "TL2", 0xCD: "TH2", 0xD0: "PSW", 0xD8: "WDCON", 0xE0: "ACC",
    0xE8: "EIE", 0xF0: "B", 0xF8: "EIP",
}


def word(data, address):
    return (data[address + 1] << 8) | data[address + 2]


def rel(address, size, offset):
    return (address + size + (offset - 256 if offset & 0x80 else offset)) & 0xFFFF


def length(op):
    if op in {0x02, 0x12, 0x43, 0x53, 0x63, 0x75, 0x85, 0x90, 0xB4, 0xB5, 0xD5}:
        return 3
    if op in {0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80,
              0x42, 0x44, 0x45, 0x52, 0x54, 0x55, 0x62, 0x64, 0x65, 0xA0, 0xA2,
              0x82, 0x92, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD,
              0xAE, 0xAF, 0xB2, 0xC0, 0xC2, 0xC5, 0xD0, 0xD2, 0xD9,
              0xE5, 0xF5}:
        return 2
    if op in {0x05, 0x15, 0x25, 0x35, 0x45, 0x55, 0x65, 0x75,
              0x85, 0x95, 0xA5, 0xC5, 0xE5, 0xF5, 0x24, 0x34, 0x44,
              0x54, 0x55, 0x64, 0x65, 0x74, 0x84, 0x94, 0xA4}:
        return 2
    if 0x76 <= op <= 0x7F or 0x86 <= op <= 0x8F:
        return 2
    if 0x81 <= op <= 0xE1 and (op & 0x1F) == 1:
        return 2
    if 0xA6 <= op <= 0xAF:
        return 2
    if 0xB6 <= op <= 0xBF:
        return 3
    if 0xC1 <= op <= 0xE1 and (op & 0x1F) == 1:
        return 2
    return 1


def reg(value):
    if value < 0x80:
        return f"iram_0x{value:02X}"
    return SFR.get(value, f"sfr_0x{value:02X}")


def decode(data, address):
    op = data[address]
    size = min(length(op), len(data) - address)
    b1 = data[address + 1] if size > 1 else 0
    b2 = data[address + 2] if size > 2 else 0
    if op in (0x01, 0x21, 0x41, 0x61, 0x81, 0xA1, 0xC1, 0xE1):
        target = ((address + 2) & 0xF800) | ((op & 0xE0) << 3) | b1
        return size, f"goto L_{target:04X}; // AJMP"
    if op in (0x11, 0x31, 0x51, 0x71, 0x91, 0xB1, 0xD1, 0xF1):
        target = ((address + 2) & 0xF800) | ((op & 0xE0) << 3) | b1
        return size, f"call sub_{target:04X}(); // ACALL"
    if op == 0x02:
        return size, f"goto L_{word(data, address):04X}; // long jump"
    if op == 0x12:
        return size, f"call sub_{word(data, address):04X}();"
    if op == 0x22:
        return size, "return;"
    if op == 0x32:
        return size, "return_from_interrupt();"
    if op == 0x03:
        return size, "A = rotate_right(A);"
    if op == 0x13:
        return size, "A = rotate_right_through_carry(A);"
    if op == 0x14:
        return size, "A--;"
    if op in (0x06, 0x07):
        return size, f"@R{op - 0x06} += 1;"
    if 0x08 <= op <= 0x0F:
        return size, f"R{op - 0x08} += 1;"
    if op in (0x16, 0x17):
        return size, f"@R{op - 0x16} -= 1;"
    if 0x18 <= op <= 0x1F:
        return size, f"R{op - 0x18} -= 1;"
    if op == 0x24:
        return size, f"A += 0x{b1:02X};"
    if op in (0x26, 0x27):
        return size, f"A += @R{op - 0x26};"
    if 0x28 <= op <= 0x2F:
        return size, f"A += R{op - 0x28};"
    if op == 0x34:
        return size, f"A += 0x{b1:02X} + carry;"
    if op in (0x36, 0x37):
        return size, f"A += @R{op - 0x36} + carry;"
    if 0x38 <= op <= 0x3F:
        return size, f"A += R{op - 0x38} + carry;"
    if op in (0x42, 0x52, 0x62):
        operation = {0x42: "|=", 0x52: "&=", 0x62: "^="}[op]
        return size, f"{reg(b1)} {operation} A;"
    if op in (0x45, 0x55, 0x65):
        operation = {0x45: "|=", 0x55: "&=", 0x65: "^="}[op]
        return size, f"A {operation} {reg(b1)};"
    if op in (0x47, 0x57, 0x67):
        operation = {0x47: "|=", 0x57: "&=", 0x67: "^="}[op]
        return size, f"A {operation} @R1;"
    if op in (0x56, 0x57):
        return size, f"A &= @R{op - 0x56};"
    if op in (0x66, 0x67):
        return size, f"A ^= @R{op - 0x66};"
    if 0x48 <= op <= 0x4F:
        return size, f"A |= R{op - 0x48};"
    if 0x58 <= op <= 0x5F:
        return size, f"A &= R{op - 0x58};"
    if 0x68 <= op <= 0x6F:
        return size, f"A ^= R{op - 0x68};"
    if op == 0x73:
        return size, "goto code_read(A + DPTR);"
    if op == 0x84:
        return size, "A, B = divide(A, B);"
    if op == 0xA4:
        return size, "A, B = multiply(A, B);"
    if op in (0xA6, 0xA7):
        return size, f"@R{op - 0xA6} = {reg(b1)};"
    if 0xA8 <= op <= 0xAF:
        return size, f"R{op - 0xA8} = {reg(b1)};"
    if op in (0xE2, 0xE3):
        return size, f"A = read_xdata(R{op - 0xE2});"
    if op in (0xF2, 0xF3):
        return size, f"write_xdata(R{op - 0xF2}, A);"
    if op == 0xD4:
        return size, "A = decimal_adjust(A);"
    if op in (0xD6, 0xD7):
        return size, f"swap_low_nibble(A, @R{op - 0xD6});"
    if op in (0xC6, 0xC7):
        return size, f"@R{op - 0xC6} = A;"
    if 0xC8 <= op <= 0xCF:
        return size, f"exchange(A, R{op - 0xC8});"
    if op == 0xC4:
        return size, "A = swap_nibbles(A);"
    if op == 0x80:
        return size, f"goto L_{rel(address, size, b1):04X}; // short jump"
    if op in (0x10, 0x20, 0x30):
        operation = {0x10: "if_set_and_clear", 0x20: "if_set", 0x30: "if_clear"}[op]
        return size, f"{operation}(bit_0x{b1:02X}, L_{rel(address, size, b2):04X});"
    if op in (0x40, 0x50, 0x60, 0x70):
        condition = {0x40: "carry", 0x50: "!carry", 0x60: "A == 0", 0x70: "A != 0"}[op]
        return size, f"if ({condition}) goto L_{rel(address, size, b1):04X};"
    if op in (0x10, 0x20, 0x30):
        condition = {0x10: "bit_is_set", 0x20: "bit_is_set", 0x30: "bit_is_clear"}[op]
        return size, f"if ({condition}(0x{b1:02X})) {{ /* branch L_{rel(address, size, b2):04X} */ }}"
    if op == 0x74:
        return size, f"A = 0x{b1:02X};"
    if op == 0x75:
        return size, f"{reg(b1)} = 0x{b2:02X}; // initialize SFR"
    if op == 0x05:
        return size, f"{reg(b1)}++;"
    if op == 0x25:
        return size, f"A += {reg(b1)};"
    if op == 0x54:
        return size, f"A &= 0x{b1:02X};"
    if op == 0x44:
        return size, f"A |= 0x{b1:02X};"
    if op == 0x64:
        return size, f"A ^= 0x{b1:02X};"
    if op == 0x35:
        return size, f"A -= {reg(b1)} + carry;"
    if op == 0x46:
        return size, "A |= @R0;"
    if op == 0x08:
        return size, "R0++;"
    if op == 0x0A:
        return size, "R2++;"
    if op == 0x0C:
        return size, "R4++;"
    if op == 0x0F:
        return size, "R7++;"
    if op == 0xD9:
        return size, f"if (--R1 != 0) goto L_{rel(address, size, b1):04X};"
    if op == 0xFA:
        return size, "R2 = A;"
    if op == 0xFB:
        return size, "R3 = A;"
    if op == 0xFC:
        return size, "R4 = A;"
    if op == 0xAA:
        return size, f"R2 = {reg(b1)};"
    if op == 0xAB:
        return size, f"R3 = {reg(b1)};"
    if op == 0x90:
        return size, f"DPTR = 0x{word(data, address):04X};"
    if op == 0x93:
        return size, "A = read_code_byte(A + DPTR);"
    if op == 0xE4:
        return size, "A = 0;"
    if op == 0xE5:
        return size, f"A = {reg(b1)};"
    if 0xE8 <= op <= 0xEF:
        return size, f"A = R{op - 0xE8};"
    if op == 0xF5:
        return size, f"{reg(b1)} = A;"
    if 0xF8 <= op <= 0xFF:
        return size, f"R{op - 0xF8} = A;"
    if 0x98 <= op <= 0x9F:
        return size, f"A -= R{op - 0x98} + carry;"
    if op in (0x96, 0x97):
        return size, f"A -= @R{op - 0x96} + carry;"
    if op == 0x15:
        return size, f"{reg(b1)}--;"
    if op == 0x85:
        return size, f"{reg(b2)} = {reg(b1)};"
    if op in (0x86, 0x87):
        return size, f"{reg(b1)} = @R{op - 0x86};"
    if op in (0xB6, 0xB7):
        return size, f"if (R{op - 0xB6} != 0x{b1:02X}) goto L_{rel(address, size, b2):04X};"
    if op == 0xC5:
        return size, f"exchange(A, {reg(b1)});"
    if 0x88 <= op <= 0x8F:
        return size, f"{reg(b1)} = R{op - 0x88};"
    if op == 0xC0:
        return size, f"push({reg(b1)});"
    if op == 0xD0:
        return size, f"{reg(b1)} = pop();"
    if op in (0x76, 0x77):
        return size, f"@R{op - 0x76} = 0x{b1:02X};"
    if 0x78 <= op <= 0x7F:
        return size, f"R{op - 0x78} = 0x{b1:02X};"
    if op == 0x94:
        return size, f"A = A - 0x{b1:02X} - carry;"
    if op == 0x95:
        return size, f"A = A - {reg(b1)} - carry;"
    if op == 0xB4:
        return size, f"if (A != 0x{b1:02X}) goto L_{rel(address, size, b2):04X};"
    if op == 0xB5:
        return size, f"if (A != {reg(b1)}) goto L_{rel(address, size, b2):04X};"
    if 0xB8 <= op <= 0xBF:
        return size, f"if (R{op - 0xB8} != 0x{b1:02X}) goto L_{rel(address, size, b2):04X};"
    if op == 0xD5:
        return size, f"if (--{reg(b1)} != 0) goto L_{rel(address, size, b2):04X};"
    if 0xD8 <= op <= 0xDF:
        return size, f"if (--R{op - 0xD8} != 0) goto L_{rel(address, size, b1):04X};"
    if op in (0xE6, 0xE7):
        return size, f"A = read_xdata(R{op - 0xE6});"
    if op in (0xF6, 0xF7):
        return size, f"write_xdata(R{op - 0xF6}, A);"
    if op == 0xE0:
        return size, "A = read_xdata(DPTR); // memory-mapped hardware or external RAM"
    if op == 0xF0:
        return size, "write_xdata(DPTR, A); // memory-mapped hardware or external RAM"
    if op == 0x83:
        return size, "A = read_code_byte(A + DPTR); // table lookup"
    if op == 0xA3:
        return size, "DPTR++;"
    if op == 0x04:
        return size, "A++;"
    if op == 0x14:
        return size, "A--;"
    if op == 0x23:
        return size, "A = rotate_left(A);"
    if op == 0x33:
        return size, "A = rotate_left_through_carry(A);"
    if op == 0xC3:
        return size, "carry = 0;"
    if op == 0xD3:
        return size, "carry = 1;"
    if op == 0xF4:
        return size, "A = ~A;"
    if op == 0x43:
        return size, f"{reg(b1)} |= 0x{b2:02X};"
    if op == 0x53:
        return size, f"{reg(b1)} &= 0x{b2:02X};"
    if op == 0x63:
        return size, "A = swap_nibbles(A);"
    if op == 0xD2:
        return size, f"set_bit(0x{b1:02X});"
    if op == 0xC2:
        return size, f"clear_bit(0x{b1:02X});"
    if op == 0xB2:
        return size, f"bit_0x{b1:02X} = !bit_0x{b1:02X};"
    if op == 0xB3:
        return size, "carry = !carry;"
    if op == 0x72:
        return size, f"carry |= bit_0x{b1:02X};"
    if op == 0x82:
        return size, f"carry &= bit_0x{b1:02X};"
    if op == 0x92:
        return size, f"bit_0x{b1:02X} = carry;"
    if op == 0xA2:
        return size, f"carry = bit_0x{b1:02X};"
    if op == 0xA0:
        return size, f"carry |= !bit_0x{b1:02X};"
    if op == 0xA4:
        return size, "A = A * B;"
    if op == 0x84:
        return size, "A = A / B;"
    if op == 0x00:
        return size, "/* idle padding / synchronization */"
    return size, f"/* {op:02X}: instruction requires manual lifting */"


def emit(data):
    lines = [
        "/* Human-readable first-pass reconstruction of the Propaq Encore digital 80C320 firmware. */",
        "/* The DS80C320 manual identifies direct 80h-FFh operands as SFRs and MOVX as external/XDATA access. */",
        "#include <stdint.h>", "", "static uint8_t A, B, PSW; static uint16_t DPTR;",
        "static void write_xdata(uint16_t address, uint8_t value) { (void)address; (void)value; }",
        "static uint8_t read_xdata(uint16_t address) { (void)address; return 0; }",
        "static uint8_t read_code_byte(uint16_t address) { (void)address; return 0; }",
        "static void return_from_interrupt(void) {}",
        "static void set_bit(uint8_t bit) { (void)bit; }",
        "static void clear_bit(uint8_t bit) { (void)bit; }", "",
        "/* Reset vector: the CPU starts here and transfers control to the firmware entry point. */",
        "void reset_vector(void) { goto L_72ED; }", "",
        "/* Each instruction retains its ROM address so it can be checked against the binary. */",
    ]
    for page in range(4):
        chunk = data[page * PAGE:(page + 1) * PAGE]
        lines.append(f"\n/* ================= ROM page {page} ================= */")
        address = 0
        while address < len(chunk):
            size, statement = decode(chunk, address)
            raw = " ".join(f"{x:02X}" for x in chunk[address:address + size])
            lines.append(f"L_{address:04X}: /* {page}:{address:04X} {raw} */ {statement}")
            address += max(size, 1)
    return "\n".join(lines) + "\n"


def main():
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("welch_allyn_propaq_encore_rom.bin")
    output = Path(sys.argv[2]) if len(sys.argv) > 2 else Path("digital_board_human.c")
    data = source.read_bytes()
    if len(data) != 4 * PAGE:
        raise SystemExit("expected four 64 KiB ROM pages")
    output.write_text(emit(data), encoding="ascii")
    print(f"wrote {output}")


if __name__ == "__main__":
    main()