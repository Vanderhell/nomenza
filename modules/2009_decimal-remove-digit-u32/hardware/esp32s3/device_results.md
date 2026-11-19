# ESP32-S3 device results

- Board: ESP32-S3 over USB-Serial/JTAG COM36, CPU at 240 MHz.
- Firmware: Arduino-ESP32 3.3.10; isolated candidate implementation.
- Three seeded runs of 30,058 digit-removal requests each (90,174 total), checked against independent Python decimal-string deletion and canonical integer parsing.
- Coverage includes every valid digit position for zero, one-digit numbers, decimal boundaries and UINT32_MAX; sole-digit deletion, invalid positions, null output and 30,000 random uint32 requests per run.
- Result: all runs PASS; zero mismatches. Invalid calls returned false and preserved sentinel output when output storage was non-null.
- Mean execution: 0.77504, 0.77686, and 0.77539 microseconds (about 186 cycles); observed maximum 1,298–1,300 cycles, likely interrupt variation and not WCET.
- Whole test sketch footprint: 278,491 bytes flash (21% of 1,310,720), 21,436 bytes global RAM (6% of 327,680), including runtime/harness.
- Upload/reset succeeded. The integer behavior is exact on target; string editing remains simpler when formatting width or leading zeroes matter.
