# ESP32-S3 device result: `rm_ones_complement_encode_i32`

## Purpose and category

Specialized protocol encoding into 32-bit one's-complement form. Nonnegative values are copied; negative values are complemented magnitudes. Zero is emitted canonically as positive zero. `INT32_MIN` is rejected because the format's signed range is symmetric and cannot represent it.

## Board and build

- ESP32-S3 Xtensa LX7 at 240 MHz; COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Isolated SPECIALIZED implementation; no production integration.
- Sketch footprint: 310,084 bytes flash and 22,192 bytes static RAM including Arduino runtime and test harness, not primitive-only.

## Device checks

- Zero, ±1, both representable endpoints, rejected `INT32_MIN`, null output, and unchanged output on failure.
- Exhaustive signed 16-bit input domain: 65,536 cases, checked against an independent arbitrary-precision-equivalent mapping.
- 1,000,000 deterministic full-width signed inputs, seed `0x524D0107`.
- Result: PASS; checksum `3659679908`.
- Alternating ±1234: 25 batches of 10,000 calls; mean 4,421 cycles per batch or 44.21 cycles/call, range 44.13–44.28 cycles/call.
- Stress cycles include oracle and validation work.

## Raw serial result

```text
RMDEVICE|rm_ones_complement_encode_i32|PASS|stress=1000000|exhaustive=65536|checksum=3659679908|stress_cycles=90949829|batch=10000|min_cycles_x100=4413|mean_cycles_x100=4421|max_cycles_x100=4428|cpu_mhz=240
```

## Use and limitations

Useful only for a wire/storage format that explicitly mandates one's complement. It contains negative zero and cannot represent `INT32_MIN`; ordinary firmware should use two's-complement representation.
