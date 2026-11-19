# ESP32-S3 device results

- Board: ESP32-S3 over USB-Serial/JTAG COM36, CPU fixed at 240 MHz.
- Firmware: Arduino-ESP32 3.3.10; isolated candidate C implementation.
- Three seeded runs of 30,799 insertion operations each (92,397 total), checked against an independent Python decimal-string insertion and integer parse oracle.
- Directed tests cover every legal gap and every digit for zero, UINT32_MAX, powers/boundaries and representative values; invalid gap/digit, null output, leading-zero normalization, and uint32 overflow are included. Each run also has 30,000 random valid requests and invalid-gap checks.
- Result: all runs PASS; zero mismatches; sentinel preservation checked on failures with valid output storage.
- Mean execution: 0.87036, 0.86939, and 0.87011 microseconds (about 209 cycles); maximum observed 1,324–1,327 cycles, likely interrupt variation; not a WCET bound.
- Whole test sketch footprint: 278,503 bytes flash (21% of 1,310,720), 21,436 bytes global RAM (6% of 327,680), including Arduino runtime and harness.
- Upload/reset succeeded. Correctness is verified, while division, code size and niche numeric-edit use keep this candidate specialized.
