# ESP32-S3 device result: `rm_base_n_unpack_u32`

## Purpose and category

Specialized numeric unpacking: convert a `uint32_t` to its canonical shortest digit sequence in a caller-selected base, most-significant digit first. Zero emits `[0]`; leading zeroes are omitted. Output and count are preserved if capacity is insufficient or arguments are invalid.

## Board and build

- ESP32-S3 Xtensa LX7, 240 MHz; COM36.
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0.
- Isolated SPECIALIZED implementation; no production integration.
- Sketch footprint: 310,404 bytes flash and 22,448 bytes static RAM, including runtime, 32-word caller buffers, and harness; not primitive-only.

## Device checks

- Zero, decimal 1234, `UINT32_MAX` in base 2, and `UINT32_MAX` in base `UINT32_MAX`.
- Invalid base, null input/output/count pointers, and insufficient capacity (31 slots for the 32-digit binary maximum); verified output array and count stay unchanged on failure.
- Exhaustive all 65,536 values for each base 2 through 16: 983,040 value/base pairs. Checked digit range, canonical leading digit, reconstructed value using independent `uint64_t` Horner evaluation, and bounded output count.
- 1,000,000 deterministic full-width values and runtime bases 2..`UINT32_MAX`, seed `0x524D0114`, validated with the same independent reconstruction properties.
- Result: PASS; checksum `718260684`.
- Repeated base-10 unpack of 12,345,678: 25 batches of 10,000 calls; mean 29,041 cycles per batch, or 290.41 cycles/call; range 290.39–290.51 cycles/call.
- Stress timing includes random input generation and reconstruction checks; dedicated batches measure the unpack call.

## Raw serial result

```text
RMDEVICE|rm_base_n_unpack_u32|PASS|stress=1000000|exhaustive=983040|checksum=718260684|stress_cycles=315955716|batch=10000|min_cycles_x100=29039|mean_cycles_x100=29041|max_cycles_x100=29051|cpu_mhz=240
```

## Use and limitations

Useful for short runtime-selected radix identifiers where a canonical digit list is required and the caller controls storage. Fixed-base conversion can be specialized; binary fields avoid runtime division where possible. At most 32 digits are emitted and leading-zero formatting is not preserved.
