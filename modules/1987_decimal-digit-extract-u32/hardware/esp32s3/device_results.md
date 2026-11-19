# ESP32-S3 device results

- Board: ESP32-S3, USB-Serial/JTAG COM36, CPU fixed at 240 MHz.
- Firmware: Arduino-ESP32 3.3.10; isolated candidate implementation.
- Three seeded runs of 50,512 value/position queries each (151,536 total), checked against Python integer division/modulo.
- Every run covers all ten decimal positions across zero, UINT32_MAX, powers of ten and neighbors, plus 5,000 random values at every position; invalid index and null-output calls are included. Failure sentinel preservation is checked where the output pointer is valid.
- Result: all runs PASS, zero mismatches.
- Mean execution: 0.31299, 0.31258, and 0.31303 microseconds (about 75 cycles); maximum observed 1,196–1,197 cycles, likely interrupt activity; not a WCET claim.
- Whole test sketch footprint: 278,371 bytes flash (21% of 1,310,720), 21,436 bytes global RAM (6% of 327,680), including runtime and harness.
- Upload and target reset succeeded. Repeated division by ten costs more than a fixed-position lookup; use where the compact variable-index contract is useful.
