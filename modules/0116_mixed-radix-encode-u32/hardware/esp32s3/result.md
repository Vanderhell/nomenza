# ESP32-S3 device result: `rm_mixed_radix_encode_u32`

## Purpose and category

Specialized mixed-radix packing maps a least-significant-first tuple of digits with per-field radices to one `uint32_t` index. It rejects invalid fields and overflow and preserves output on failure.

## Board and build

- ESP32-S3 Xtensa LX7 at 240 MHz; COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Isolated SPECIALIZED implementation; no production integration.
- Sketch footprint: 310,752 bytes flash and 22,448 bytes static RAM, including runtime, input arrays, and test harness; not primitive-only.

## Device checks

- Empty tuple, 32-bit all-ones binary tuple, exact `UINT32_MAX` with radices `[UINT32_MAX,2]`, the one-above-maximum overflow case, invalid radix and digit, count 33, null arrays, null output, and unchanged output on failure.
- Exhaustive two-digit tuples for every radix pair from 2 through 8: 1,225 cases.
- 1,000,000 deterministic tuples of length 0–32 with runtime radices 2..65,535 and occasional `UINT32_MAX` radix, seed `0x524D0116`.
- Independent oracle uses least-significant-first positional products and a bounded `uint64_t` sum, rather than the candidate's reverse Horner evaluation.
- Result: PASS; checksum `4079265041`.
- Eight-field timing with radices `[2,3,4,5,6,7,8,9]`: 25 batches of 10,000 calls, mean 30,150 cycles per batch or 301.50 cycles/call; range 301.44–301.59 cycles/call.
- First harness run marked expected rejections as test failures due to inverted helper assertions. Assertions were corrected; final complete board run passed. Candidate implementation was unchanged.

## Raw final serial result

```text
RMDEVICE|rm_mixed_radix_encode_u32|PASS|stress=1000000|exhaustive=1225|checksum=4079265041|stress_cycles=1800750462|batch=10000|min_cycles_x100=30144|mean_cycles_x100=30150|max_cycles_x100=30159|cpu_mhz=240
```

## Use and limitations

Useful for compact indexing of runtime tuples whose fields have different cardinalities. Fixed layouts are generally clearer and faster with bit fields or precomputed positional weights; use a struct when human readability matters more than dense encoding. Supports at most 32 fields and `uint32_t` output.
