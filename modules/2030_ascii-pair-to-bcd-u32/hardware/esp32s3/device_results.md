# ESP32-S3 device validation

- Board: ESP32-S3 rev v0.2, USB-Serial/JTAG, COM36, 240 MHz; Arduino ESP32 core 3.3.10.
- Flash/RAM: complete sketch 278,447 bytes flash and 21,436 bytes global RAM; includes serial harness.
- Oracle: independent Python ASCII range check and arithmetic nibble packing; invalid byte and null input/output cases preserve the output sentinel.
- Coverage per run: 95,539 requests: exhaustive 65,536 possible byte pairs, 30,000 seeded valid pairs, and null/invalid directed cases.
- Results: three runs, 286,617 requests, zero mismatches.
- Timing at 240 MHz: means 0.13944, 0.13935, 0.13945 µs/call; maximum observed 1,115–1,116 cycles. Observed maxima are not WCET bounds.
- Stability: exhaustive byte-pair domain passed each run; stateless primitive.
- Use: convert a fixed two-digit ASCII protocol field to packed BCD while preserving leading zero.
- Limitation: exactly two readable ASCII bytes, no full integer parsing; full sketch size is not incremental primitive cost.
