# ESP32-S3 device results

- Board: ESP32-S3 over USB-Serial/JTAG COM36; CPU fixed at 240 MHz.
- Firmware: Arduino-ESP32 3.3.10; isolated candidate C source.
- Three seeded runs of 30,275 replacement requests each (90,825 total), checked against a Python decimal-string zero-pad, replace, parse oracle.
- Coverage includes all positions 0–9 on zero, UINT32_MAX, decimal boundaries and representative values; all replacement digits 0, 4 and 9; overflow at the billions position; invalid indices/digits; null output; and 30,000 random requests per run.
- Result: all runs PASS, zero mismatches; failure sentinels remained unchanged where the output pointer was valid.
- Mean execution: 0.31892, 0.31945, and 0.31936 microseconds (about 77 cycles); maximum observed 1,191–1,199 cycles, likely interrupt variation and not a WCET bound.
- Whole test sketch footprint: 278,455 bytes flash (21% of 1,310,720), 21,436 bytes global RAM (6% of 327,680), including Arduino runtime and harness.
- Upload and device reset succeeded. The arithmetic is correct on target; repeated division and string-editing semantics keep this candidate specialized.
