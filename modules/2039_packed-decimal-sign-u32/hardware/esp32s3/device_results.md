# ESP32-S3 device validation

- Board: ESP32-S3 rev v0.2, USB-Serial/JTAG, COM36, 240 MHz; Arduino ESP32 core 3.3.10.
- Flash/RAM: sketch 278,415 bytes flash and 21,436 bytes global RAM, including serial harness.
- Oracle: independent Python check for C/D/F sign nibble and seven decimal digit nibbles; null output preserves the sign sentinel.
- Coverage per run: 95,653 words, including directed C/D/F, all digit nibble values in every position, all low uint16 values, 30,000 seeded full-width words and null-output cases.
- Results: three runs, 286,959 validations, zero mismatches.
- Timing at 240 MHz: means 0.12210, 0.12163, 0.12139 µs/call; maximum observed 1,114–1,146 cycles, not a WCET bound.
- Stability: deterministic corpus passed on all three runs; stateless accessor.
- Use: distinguish positive, negative and unsigned forms in the selected signed packed-decimal representation.
- Limitation: only the documented C/D/F sign convention; not a generic accessor for every COBOL/vendor encoding. Harness size is not incremental function cost.
