# Propaq Encore digital-board ROM

Generated files:

- `digital_board_decomp.c` is the C-like listing for `welch_allyn_propaq_encore_rom.bin`.
- `digital_board_acuity_decomp.c` is the same listing for `propaq_encore_ROM_acuity.bin`.
- `analog_board_decomp.c` is the corresponding first-pass listing for `analog_board.bin`.
- `decompile_8051.py` is the reproducible generator.

Both inputs are 262,144 bytes, or four 64 KiB pages. The reset vector is an 8051-family `LJMP` at address `0x0000`; in the primary image it targets `0x72ED`. The 80C320 is an enhanced 8051, so the listing uses 8051 instruction semantics and leaves board-specific XDATA, SFR, bank switching, and peripheral behavior as explicit stubs.

This output is intentionally C-like rather than compilable original C. A ROM does not contain compiler type information, symbol names, or the board's memory-map wiring. Recovering higher-level functions requires identifying the bank-select register and mapping the memory-mapped peripherals from schematics or runtime traces.

Regenerate both listings from this directory with:

```powershell
python .\decompile_8051.py .\welch_allyn_propaq_encore_rom.bin .\digital_board_decomp.c
python .\decompile_8051.py .\propaq_encore_ROM_acuity.bin .\digital_board_acuity_decomp.c
python .\decompile_8051.py .\analog_board.bin .\analog_board_decomp.c
```