# ESP32-S3 device result: `rm_mixed_radix_decode_u32`

## Purpose and category

Specialized mixed-radix unpacking decodes a `uint32_t` index into least-significant-first tuple digits using caller-supplied per-field radices. It rejects invalid cardinalities and preserves the output array on failure.

## Board and build

- ESP32-S3 Xtensa LX7 at 240 MHz; COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Isolated SPECIALIZED implementation; no production integration.
- Sketch footprint: 310,780 bytes flash and 22,576 bytes static RAM including runtime, oracle, and buffers; not primitive-only.

## Device checks

- Empty tuple (zero valid, nonzero invalid), 32 binary radices including index `UINT32_MAX`, one-radix out-of-range index, radix one, count 33, null arrays, insufficient capacity, and output preservation across invalid calls.
- Exhaustive every index from zero through the first out-of-range value for all two-radix pairs from 2 through 8: 1,274 cases.
- 1,000,000 deterministic full-width indices with tuple lengths 0–32 and radices 2–100 plus occasional `UINT32_MAX`, seed `0x524D0117`.
- Independent oracle validates arbitrary product range using bounded `uint64_t`, then checks each expected least-significant-first digit by quotient/remainder.
- Result: PASS; checksum `279450296`.
- Eight-radix timing with `[2,3,4,5,6,7,8,9]` and index 123,456: 25 batches of 10,000 calls, mean 31,851 cycles/batch or 318.51 cycles/call; range 318.47–318.64 cycles/call.
- First test run exposed inverted expectations in harness assertions for correctly rejected inputs; after correcting the harness, the full run passed. Implementation remained unchanged.

## Raw final serial result

```text
RMDEVICE|rm_mixed_radix_decode_u32|PASS|stress=1000000|exhaustive=1274|checksum=279450296|stress_cycles=2980407323|batch=10000|min_cycles_x100=31847|mean_cycles_x100=31851|max_cycles_x100=31864|cpu_mhz=240
```

## Use and limitations

Useful for decoding a runtime mixed-cardinality state index where every field's radix must be validated. Fixed tuple layouts are usually simpler and faster as bit fields or structs. Maximum 32 fields, caller-owned output, and runtime divisions are required.
