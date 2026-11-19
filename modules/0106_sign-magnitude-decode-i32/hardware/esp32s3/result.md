# ESP32-S3 device result: `rm_sign_magnitude_decode_i32`

## Purpose and category

Specialized wire-format decoding from a 32-bit sign-magnitude word to `int32_t`. The high bit supplies the sign and low 31 bits the magnitude; negative zero normalizes to integer zero. All encoded words decode; the result never reaches `INT32_MIN`.

## Board and build

- ESP32-S3, Xtensa LX7 at 240 MHz; COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Isolated SPECIALIZED candidate implementation; no production integration.
- Sketch footprint: 310,084 bytes flash and 22,192 bytes static RAM including runtime, oracle, and harness; not primitive-only.

## Device checks

- Directed zero and negative-zero codes, positive/negative one, maximum magnitude, all-one word, and null pointer.
- Exhaustive 65,536 codes spanning magnitudes 0–32,767 with both sign-bit settings.
- 1,000,000 deterministic full-width words, seed `0x524D0106`, compared with an independent signed-magnitude definition.
- Result: PASS; checksum `3481490280`.
- Alternating ±1234 sign-magnitude codes: 25 batches of 10,000 calls, mean 4,171 cycles per batch or 41.71 cycles/call (range 41.63–41.79 cycles/call).
- Million-case cycle count includes oracle and checks, not function-only timing.

## Raw serial result

```text
RMDEVICE|rm_sign_magnitude_decode_i32|PASS|stress=1000000|exhaustive=65536|checksum=3481490280|stress_cycles=82912556|batch=10000|min_cycles_x100=4163|mean_cycles_x100=4171|max_cycles_x100=4179|cpu_mhz=240
```

## Use and limitations

Useful only when decoding an external legacy format that mandates sign-magnitude. Negative zero is normalized and cannot round-trip bit-for-bit. Two's-complement is preferable for ordinary firmware data and can represent `INT32_MIN`.
