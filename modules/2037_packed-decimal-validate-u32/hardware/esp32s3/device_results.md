# ESP32-S3 device validation

- Board: ESP32-S3 rev v0.2, USB-Serial/JTAG, COM36, 240 MHz; Arduino ESP32 core 3.3.10.
- Flash/RAM: sketch 278,383 bytes flash and 21,436 bytes global RAM; includes serial harness.
- Oracle: independent Python rule: low sign nibble must be C/D/F; each of seven digit nibbles must be 0–9.
- Coverage per run: 95,653 words: three sign variants, each possible nibble value in every digit position, exhaustive low uint16, and 30,000 seeded full-width words.
- Results: three runs, 286,959 words, zero mismatches.
- Timing at 240 MHz: means 0.13395, 0.13383, 0.13373 µs/call; maximum observed 1,106–1,128 cycles, not a WCET bound.
- Stability: three deterministic runs passed; stateless validator.
- Use: validate seven-digit packed decimal storage/exchange using the selected C/D/F sign-nibble convention.
- Limitation: intentionally narrower than other packed-decimal dialects and distinct from unsigned eight-digit BCD; harness footprint is not incremental cost.
