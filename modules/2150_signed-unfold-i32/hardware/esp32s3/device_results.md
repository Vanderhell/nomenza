# ESP32-S3 device validation

- Board: ESP32-S3 rev v0.2, USB-Serial/JTAG, COM36, 240 MHz; Arduino ESP32 core 3.3.10.
- Flash/RAM: sketch 278,331 bytes flash and 21,436 bytes global RAM, including transport.
- Oracle: Python integer inverse of zigzag folding: even code `u/2`; odd code `-(u//2)-1`. It also re-folds every returned signed result to verify bijection.
- Coverage per run: 95,547 codes: directed parity and INT32 boundaries, exhaustive uint16 codes, and 30,000 seeded full-width uint32 codes.
- Results: three runs, 286,641 codes, zero mismatches; every result folded back to its original code.
- Timing at 240 MHz: means 0.07112, 0.07120, 0.07097 µs/call; maximum observed 1,057–1,096 cycles. Not a WCET bound.
- Stability: repeated exhaustive low-code domain and random full-width streams passed.
- Use: decode compact zigzag signed integers from variable-length or unsigned-code transports.
- Limitation: requires matching zigzag encoding convention; ordinary two's-complement values should not be decoded this way. Harness footprint is not incremental function cost.
