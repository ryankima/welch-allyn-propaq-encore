"""Rank recovered functions by hardware and Propaq subsystem evidence."""
from pathlib import Path
import re
import sys


ENTRY = re.compile(r"page_(\d+)_L_([0-9A-F]+):")
ANCHOR = re.compile(r"FUNCTION page (\d+) 0x([0-9A-F]+): (.+?) \*/")
XDATA = re.compile(r"0x([0-9A-F]{4})")

SIGNATURES = {
    "serial/Acuity": ("SBUF0", "SCON0", "0x99", "0x98", "0x9B", "0x9D"),
    "timer/scheduler": ("TCON", "T2CON", "TH0", "TL0", "RCAP2", "0x88", "0xC8"),
    "display/external bus": ("0xF800", "0xFB00", "0x8000", "0x8001"),
    "memory diagnostics": ("0x55", "0xAA", "0x8000", "0x0611"),
    "patient-data state": ("0x0611", "0x0612", "0x0613", "0x0614", "0x1909", "0x190F"),
    "power/watchdog": ("WDCON", "PCON", "EXIF", "0xFE04"),
    "measurement/peripheral bus": ("0x13BE", "0x1349", "0x185E", "0x185F", "0x19"),
}


def main():
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("digital_board_labeled.c")
    output = Path(sys.argv[2]) if len(sys.argv) > 2 else Path("digital_board_subsystems.md")
    lines = source.read_text(encoding="ascii").splitlines()
    functions = []
    current = None
    for line in lines:
        anchor = ANCHOR.search(line)
        if anchor:
            if current:
                functions.append(current)
            current = {
                "page": int(anchor.group(1)),
                "address": int(anchor.group(2), 16),
                "label": anchor.group(3),
                "body": [],
            }
        elif current:
            current["body"].append(line)
    if current:
        functions.append(current)

    report = [
        "# Digital-board recovered subsystem index",
        "",
        "This report ranks recovered functions by direct SFR/XDATA evidence. It is a navigation aid for the decoded listing, not a claim that a clinical algorithm can be reconstructed without analog-board traces.",
        "",
    ]
    for subsystem, terms in SIGNATURES.items():
        ranked = []
        for function in functions:
            body = "\n".join(function["body"])
            score = sum(body.count(term) for term in terms)
            if score:
                addresses = sorted(set(XDATA.findall(body)))
                ranked.append((score, function, addresses))
        report.append(f"## {subsystem}")
        if not ranked:
            report.append("No direct signature found in the labeled function windows.")
        else:
            for score, function, addresses in sorted(ranked, key=lambda item: (-item[0], item[1]["address"]))[:40]:
                address_text = ", ".join(f"0x{value}" for value in addresses[:12])
                report.append(f"- `{function['page']}:0x{function['address']:04X}` {function['label']} (score {score}; XDATA {address_text})")
        report.append("")
    output.write_text("\n".join(report), encoding="ascii")
    print(f"indexed {len(functions)} recovered function windows")


if __name__ == "__main__":
    main()