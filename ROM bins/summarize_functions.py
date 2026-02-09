"""Summarize every recovered function window for human reverse-engineering."""
from pathlib import Path
import re
import sys


HEADER = re.compile(r"(?:VERIFIED )?FUNCTION page (\d+) 0x([0-9A-F]+): (.+?) \*/")
CALL = re.compile(r"call sub_([0-9A-F]+)")
XDATA = re.compile(r"0x([0-9A-F]{4})")
SFR = re.compile(r"\b(IE|IP|PCON|CKCON|TCON|TMOD|SCON0|SBUF0|T2CON|WDCON|P1|P2|P3|PSW|ACC|B|DPTR)\b")


def purpose(body, address):
    if "SBUF0" in body or "SCON0" in body:
        return "serial port 0 / 9-bit packet transport"
    if "0xF800" in body or "0xFB00" in body:
        return "display or peripheral-bus transfer"
    if "0x8000" in body or "0x0611" in body or "0x55" in body or "0xAA" in body:
        return "external-memory or peripheral diagnostic"
    if "WDCON" in body or "PCON" in body or "0xFE0" in body:
        return "power, watchdog, or system-control service"
    if "code_read" in body:
        return "indexed table/menu dispatch"
    if address in (0x110B, 0x1192, 0x123C):
        return "periodic timer or external-event service"
    if "0x1909" in body or "0x190F" in body:
        return "measurement-channel state storage"
    if "0x0C8C" in body:
        return "equipment-alert command writer"
    return "firmware utility or measurement routine"


def main():
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("digital_board_labeled.c")
    output = Path(sys.argv[2]) if len(sys.argv) > 2 else Path("digital_board_function_summary.md")
    lines = source.read_text(encoding="ascii").splitlines()
    functions = []
    current = None
    for line in lines:
        match = HEADER.search(line)
        if match:
            if current:
                functions.append(current)
            current = {
                "page": int(match.group(1)), "address": int(match.group(2), 16),
                "label": match.group(3), "lines": [],
            }
        elif current:
            current["lines"].append(line)
    if current:
        functions.append(current)

    report = [
        "# Recovered digital-board function summary",
        "",
        "Each entry is a decoded reachable function window. Constants and calls are evidence extracted from the listing; the purpose is a conservative semantic description.",
        "",
    ]
    for function in functions:
        body = "\n".join(function["lines"])
        calls = sorted(set(CALL.findall(body)))
        addresses = sorted(set(XDATA.findall(body)))
        sfr = sorted(set(SFR.findall(body)))
        report.append(f"## Page {function['page']} address `0x{function['address']:04X}`")
        report.append(f"**Name:** `{function['label']}`")
        report.append(f"**Likely purpose:** {purpose(body, function['address'])}")
        report.append(f"**Direct SFRs:** {', '.join(sfr) if sfr else 'none observed'}")
        report.append(f"**XDATA constants:** {', '.join('0x' + value for value in addresses) if addresses else 'none observed'}")
        report.append(f"**Calls:** {', '.join('0x' + value for value in calls) if calls else 'none observed'}")
        report.append("")
    output.write_text("\n".join(report), encoding="ascii")
    print(f"summarized {len(functions)} functions")


if __name__ == "__main__":
    main()