# ESP32-S3 device result: `rm_base_n_pack_u32`

## Purpose and category

Specialized numeric packing: Horner-packs up to 32 most-significant-first digits in one runtime-selected base into `uint32_t`. Rejects invalid bases, count/pointer errors, out-of-base digits, and overflow; failure preserves output.

## Board and build

- ESP32-S3 Xtensa LX7, 240 MHz; COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Isolated SPECIALIZED implementation; no production integration.
- Sketch footprint: 310,592 bytes flash and 22,320 bytes static RAM including runtime and harness; these are not primitive-only costs.

## Device checks

- Empty list, null pointer/count combinations, invalid base 1, count 33, invalid digit, decimal overflow (`4294967296`), exact `UINT32_MAX` in base 2 and as one digit in base `UINT32_MAX`, plus output preservation on failure.
- Exhaustive two-digit values for bases 2 through 16: 1,495 pairs.
- 1,000,000 seeded random valid digit sequences with base 2 through `UINT32_MAX` and count 0 through 32 (seed `0x524D0113`). Compared to an independent `uint64_t` Horner oracle that rejects as soon as the exact prefix exceeds `UINT32_MAX`; the bounded intermediate remains within `uint64_t` before each check.
- Result: PASS; checksum `1029930264`.
- Timing: repeated eight-digit base-10 packing; 25 batches of 10,000, mean 26,429 cycles per batch or 264.29 cycles/call, range 264.28–264.39 cycles/call.
- The randomized stress-cycle count includes random generation and oracle checks, not function-only timing.
- The first compile found a volatile-pointer type mismatch in the test harness; it was corrected before upload and final execution.

## Raw final serial result

```text
RMDEVICE|rm_base_n_pack_u32|PASS|stress=1000000|exhaustive=1495|checksum=1029930264|stress_cycles=851639196|batch=10000|min_cycles_x100=26428|mean_cycles_x100=26429|max_cycles_x100=26439|cpu_mhz=240
```

## Use and limitations

Useful for short runtime-selected same-base digit sequences in compact identifiers/configuration or protocol fields when overflow must be rejected. For a fixed radix, positional weights or generated code may be faster; use a mixed-radix contract for differing field bases. Maximum sequence length is 32.
