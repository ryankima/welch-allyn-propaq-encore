"""Generate a readable C-like listing for an 80C320/8051 ROM."""
from pathlib import Path
import sys

PAGE_SIZE = 0x10000


def signed(value):
    return value - 256 if value & 0x80 else value


def u16(data, address):
    return (data[address + 1] << 8) | data[address + 2]


def instruction_length(opcode):
    if opcode in (0x02, 0x12, 0x53, 0x75, 0x85, 0x90, 0xD5):
        return 3
    if opcode in (0x10, 0x20, 0x30, 0x52, 0x72, 0x82, 0x92, 0xA2, 0xB2,
                  0xC2, 0xD2, 0xE5, 0xF5):
        return 2
    if opcode in (0x01, 0x11, 0x21, 0x31, 0x41, 0x51, 0x61, 0x71,
                  0x81, 0x91, 0xA1, 0xB1, 0xC1, 0xD1, 0xE1, 0xF1):
        return 2
    if opcode in (0x40, 0x50, 0x60, 0x70, 0x80):
        return 2
    if 0x74 <= opcode <= 0x7F:
        return 2
    return 1


def decode(data, address):
    opcode = data[address]
    length = min(instruction_length(opcode), len(data) - address)
    immediate = data[address + 1] if length > 1 else 0
    if opcode == 0x02:
        return length, f"goto L_{u16(data, address):04X};"
    if opcode == 0x12:
        return length, f"sub_{u16(data, address):04X}();"
    if opcode == 0x22:
        return length, "return;"
    if opcode == 0x32:
        return length, "return_from_interrupt();"
    if opcode == 0x74:
        return length, f"A = 0x{immediate:02X};"
    if opcode == 0x75:
        return length, f"SFR[0x{immediate:02X}] = 0x{data[address + 2]:02X};"
    if opcode == 0x90:
        return length, f"DPTR = 0x{u16(data, address):04X};"
    if opcode == 0x80:
        target = (address + length + signed(immediate)) & 0xFFFF
        return length, f"goto L_{target:04X};"
    if opcode in (0x40, 0x50, 0x60, 0x70):
        condition = {0x40: "carry", 0x50: "!carry", 0x60: "A == 0", 0x70: "A != 0"}[opcode]
        target = (address + length + signed(immediate)) & 0xFFFF
        return length, f"if ({condition}) goto L_{target:04X};"
    names = {
        0x00: "nop();", 0x03: "A = rlc(A);", 0x04: "A++;", 0x14: "A--;",
        0x22: "return;", 0x23: "A = rl(A);", 0x33: "A = rlc(A);",
        0x53: "A &= immediate;", 0x54: "A &= 0x0F;", 0x63: "A = swap(A);",
        0x83: "A = code_read(A + DPTR);", 0xA3: "DPTR++;", 0xC3: "clear_carry();",
        0xD3: "set_carry();", 0xE0: "A = xdata_read(DPTR);", 0xE4: "A = 0;",
        0xF0: "xdata_write(DPTR, A);", 0xF4: "A = ~A;",
    }
    return length, names.get(opcode, f"opaque_8051(0x{opcode:02X});")


def vector_targets(data):
    return [(address, u16(data, address)) for address in range(0, 0x100, 8)
            if data[address] == 0x02]


def emit_page(data, page):
    chunk = data[page * PAGE_SIZE:(page + 1) * PAGE_SIZE]
    lines = [f"/* ROM page {page}, file offset 0x{page * PAGE_SIZE:06X} */"]
    address = 0
    while address < len(chunk):
        length, statement = decode(chunk, address)
        raw = " ".join(f"{value:02X}" for value in chunk[address:address + length])
        lines.append(f"/* {page:02X}:{address:04X} {raw:<8} */ {statement}")
        address += max(length, 1)
    return lines


def main():
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("welch_allyn_propaq_encore_rom.bin")
    output = Path(sys.argv[2]) if len(sys.argv) > 2 else Path("digital_board_decomp.c")
    data = source.read_bytes()
    if len(data) != 4 * PAGE_SIZE:
        raise SystemExit(f"expected four 64 KiB pages, got {len(data)} bytes")
    lines = [
        "/* Generated C-like reconstruction of an 80C320/8051 ROM. */",
        f"/* Source: {source.name}; bank switching and hardware side effects need board tracing. */",
        "#include <stdint.h>", "", "static uint8_t A, B, PSW, SP;",
        "static uint16_t DPTR; static uint8_t SFR[256]; static uint8_t XDATA[65536];",
        "static uint8_t xdata_read(uint16_t address) { return XDATA[address]; }",
        "static void xdata_write(uint16_t address, uint8_t value) { XDATA[address] = value; }",
        "static void opaque_8051(uint8_t opcode) { (void)opcode; }",
        "static void return_from_interrupt(void) {}", "",
        "/* Reset and interrupt vectors from page 0. */",
    ]
    for vector, target in vector_targets(data[:PAGE_SIZE]):
        lines.append(f"/* vector 0x{vector:04X} */ void vector_{vector:04X}(void) {{ goto L_{target:04X}; }}")
    for page in range(4):
        lines.append("")
        lines.extend(emit_page(data, page))
    output.write_text("\n".join(lines) + "\n", encoding="ascii")
    print(f"wrote {output} ({output.stat().st_size} bytes)")


if __name__ == "__main__":
    main()