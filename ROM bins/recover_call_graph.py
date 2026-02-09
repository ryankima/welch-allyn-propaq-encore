"""Recover a conservative 8051 control-flow graph from a four-page ROM."""
from pathlib import Path
import sys

from human_decompile_8051 import PAGE, decode, length, word


def branch_targets(data, address, size):
    opcode = data[address]
    if opcode in (0x02, 0x12):
        return [word(data, address)]
    if opcode in (0x01, 0x21, 0x41, 0x61, 0x81, 0xA1, 0xC1, 0xE1,
                  0x11, 0x31, 0x51, 0x71, 0x91, 0xB1, 0xD1, 0xF1):
        return [((address + 2) & 0xF800) | ((opcode & 0xE0) << 3) | data[address + 1]]
    if opcode in (0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80, 0xB4, 0xB5, 0xD5):
        offset_index = 2 if opcode in (0x10, 0x20, 0x30, 0xB4, 0xB5, 0xD5) else 1
        offset = data[address + offset_index]
        signed_offset = offset - 256 if offset & 0x80 else offset
        return [(address + size + signed_offset) & 0xFFFF]
    return []


def is_return(opcode):
    return opcode in (0x22, 0x32)


def is_unconditional_jump(opcode):
    return opcode in (0x02, 0x80, 0x73, 0x01, 0x21, 0x41, 0x61,
                      0x81, 0xA1, 0xC1, 0xE1)


def roots(data):
    result = []
    for page in range(4):
        start = page * PAGE
        for address in range(0, min(PAGE, 0x100), 8):
            if data[start + address] == 0x02:
                result.append((page, word(data, start + address)))
    return result or [(0, 0)]


def recover(data):
    reachable = set()
    edges = set()
    functions = set(target for _, target in roots(data))
    work = [(page, target) for page, target in roots(data)]
    while work:
        page, address = work.pop()
        key = (page, address)
        if key in reachable or address >= PAGE:
            continue
        reachable.add(key)
        chunk = data[page * PAGE:(page + 1) * PAGE]
        opcode = chunk[address]
        size = min(length(opcode), PAGE - address)
        targets = branch_targets(chunk, address, size)
        if opcode in (0x12, 0x11, 0x31, 0x51, 0x71, 0x91, 0xB1, 0xD1, 0xF1):
            functions.add(targets[0])
            edges.add((page, address, page, targets[0], "call"))
            work.append((page, targets[0]))
        elif opcode in (0x02, 0x01, 0x21, 0x41, 0x61, 0x81, 0xA1, 0xC1, 0xE1):
            edges.add((page, address, page, targets[0], "jump"))
            work.append((page, targets[0]))
        else:
            for target in targets:
                edges.add((page, address, page, target, "branch"))
                work.append((page, target))
        if not is_return(opcode) and not is_unconditional_jump(opcode):
            next_address = address + size
            if next_address < PAGE:
                work.append((page, next_address))
    return reachable, functions, edges


def write_outputs(source, stem):
    data = source.read_bytes()
    if len(data) != 4 * PAGE:
        raise SystemExit("expected four 64 KiB ROM pages")
    reachable, functions, edges = recover(data)
    graph = ["# Propaq Encore digital ROM recovered control flow", "", "## Functions"]
    graph.extend(f"- page {page}, address `0x{address:04X}`" for page, address in sorted((p, a) for p, a in {(p, a) for p, a in reachable} if a in functions))
    graph.extend(["", "## Edges"])
    graph.extend(f"- page {page}:0x{source_address:04X} --{kind}--> page {target_page}:0x{target:04X}"
                 for page, source_address, target_page, target, kind in sorted(edges))
    Path(f"{stem}_call_graph.md").write_text("\n".join(graph) + "\n", encoding="ascii")
    lines = ["/* Reachable 8051 code only; ROM tables and filler are omitted. */", ""]
    for page, address in sorted(reachable):
        chunk = data[page * PAGE:(page + 1) * PAGE]
        size, statement = decode(chunk, address)
        raw = " ".join(f"{value:02X}" for value in chunk[address:address + size])
        lines.append(f"page_{page}_L_{address:04X}: /* {raw} */ {statement}")
    Path(f"{stem}_reachable.c").write_text("\n".join(lines) + "\n", encoding="ascii")
    print(f"reachable instructions: {len(reachable)}")
    print(f"functions: {len(functions)}")
    print(f"edges: {len(edges)}")


if __name__ == "__main__":
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("welch_allyn_propaq_encore_rom.bin")
    stem = sys.argv[2] if len(sys.argv) > 2 else "digital_board"
    write_outputs(source, stem)