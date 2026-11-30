# ESP32-S3 device result: `rm_ones_complement_decode_i32`

## Purpose and category

Specialized protocol decoding from 32-bit one's-complement words. Positive values pass through; negative codes recover the complemented magnitude and negate it. Both all-zero and all-one codes decode to zero, and no code represents `INT32_MIN`.

## Board and build

- ESP32-S3 Xtensa LX7, 240 MHz; COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Isolated SPECIALIZED implementation; no production integration.
- Sketch footprint: 310,068 bytes flash and 22,192 bytes static RAM, including runtime, oracle, and harness, not primitive-only.

## Device checks

- Both zero encodings, ±1, maximum positive/negative values, all-one boundary, and null output.
- Exhaustive 65,536 codes for all 16-bit magnitudes with both sign values.
- 1,000,000 deterministic full-width codewords, seed `0x524D0108`, checked against an independent sign/magnitude definition.
- Result: PASS; checksum `481510670`.
- Alternating +1234 and -1234 codewords: 25 batches of 10,000; mean 3,818 cycles per batch or 38.18 cycles per call, range 38.12–38.27 cycles/call.
- Stress timing includes oracle work and is not a pure function timing.

## Raw serial result

```text
RMDEVICE|rm_ones_complement_decode_i32|PASS|stress=1000000|exhaustive=65536|checksum=481510670|stress_cycles=76879487|batch=10000|min_cycles_x100=3812|mean_cycles_x100=3818|max_cycles_x100=3827|cpu_mhz=240
```

## Use and limitations

Useful only for interpreting a legacy or external one's-complement representation, where negative-zero normalization is required. It cannot round-trip negative zero and cannot represent `INT32_MIN`; use two's complement for regular firmware arithmetic and storage.
