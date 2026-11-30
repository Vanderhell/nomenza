# ESP32-S3 device result: `rm_sign_magnitude_encode_i32`

## Purpose and category

This specialized wire-format conversion encodes a signed 32-bit integer as sign-magnitude: bit 31 is the sign, bits 0–30 are the magnitude, and zero has canonical code zero. `INT32_MIN` is rejected because its magnitude cannot fit in 31 bits. Null output is also rejected; failures preserve the output value.

## Board and build

- ESP32-S3, Xtensa LX7, 240 MHz; COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Built the isolated SPECIALIZED implementation into the device test sketch; no production integration.
- Sketch footprint: 310,100 bytes flash and 22,192 bytes static RAM including runtime, oracle, and test harness; not primitive-only.

## Device checks

- Zero, `+1`, `-1`, `INT32_MAX`, `-INT32_MAX`, rejected `INT32_MIN`, null pointer, and output preservation.
- Exhaustive signed 16-bit domain: 65,536 values, checked against the independent sign/magnitude definition.
- 1,000,000 deterministic full-width signed values with seed `0x524D0105`.
- Result: PASS; checksum `3544186508`.
- Alternating `+1234/-1234`: 25 batches of 10,000 calls; mean 4,522 cycles per batch (45.22 cycles/call), range 45.13–45.23 cycles/call.
- Million-case stress timing includes oracle and checks; dedicated timing measures repeated encode calls.

## Raw serial result

```text
RMDEVICE|rm_sign_magnitude_encode_i32|PASS|stress=1000000|exhaustive=65536|checksum=3544186508|stress_cycles=94475901|batch=10000|min_cycles_x100=4513|mean_cycles_x100=4522|max_cycles_x100=4523|cpu_mhz=240
```

## Use and limitations

Useful only when a legacy or external binary protocol mandates sign-magnitude. Ordinary embedded arithmetic and storage should use two's-complement values; this format loses one code to negative zero and cannot encode `INT32_MIN` with this contract.
