# ESP32-S3 result: `rm_residual_zigzag_u32`

## Disposition and category

**SPECIALIZED; isolated.** Category: bijective signed-int32 residual mapping to uint32 codes ordered by magnitude for variable-length coding.

## Board and differential evidence

- Board: RoundMath ESP32-S3 Dongle v0.2, ESP32-S3 LX7 at 240 MHz; Arduino ESP32 core 3.3.10. Firmware was flashed to COM36 and flash hash verified.
- 165,543 device encodes matched the independent Python arbitrary-precision definition and decoded exactly to their inputs: all 65,536 int16 values, seven directed int32 endpoints, and 100,000 seeded full-width values.
- Startup checks verified `INT32_MIN -> UINT32_MAX`, `INT32_MAX -> UINT32_MAX-1`, `-1 -> 1`, `0 -> 0`, and `1 -> 2`.
- Existing strict GCC C99 test passed exhaustive int16 encode/inverse and endpoint checks. Existing Python ctypes differential passed 100,000 full-width values and exact inverse. Strict Xtensa GCC, Clang, and clang-cl source compiles passed.
- ASan/UBSan runtimes are unavailable in the installed MinGW toolchain (`-lasan` and `-lubsan` missing). Stateless; long-run state testing does not apply.

## Measured cost

- Device timing: 41 cycles/call, approximately 0.171 microseconds at 240 MHz, including loop and volatile-input overhead.
- Xtensa GCC 14.2.0 at `-Os`: 19 B `.text`, zero `.data`/`.bss`, 32 B reported static stack.
- Complete Arduino test image: 309,888 B flash, 22,184 B globals; startup free heap 352,636 B. Includes runtime and serial harness.
- Corrected host GCC `-O2` five-million-call comparison: zigzag 0.009 s; offset-binary bit-bias mapping 0.012 s. Each loop reset its own sink. Benchmark inputs use a portable signed-bit conversion; host timing is not an MCU estimate.

## Embedded usefulness

**Useful when:** signed residuals are encoded as varints in telemetry, packets, or storage and small positive/negative magnitudes are common. The mapping is reversible and maps zero to zero, preserving compact codes around zero.

**Not useful when:** data is fixed-width, residual magnitudes are not concentrated near zero, or no variable-length encoder consumes the result. Offset-binary preserves signed order but does not cluster small magnitudes near zero. This mapper alone does not provide a varint or bitstream implementation.

## Redundancy analysis and rationale

No production zigzag mapper was found. Existing `rm_binary_to_offset_i32`/offset-binary mapping solves order-preserving signed-to-unsigned conversion but maps values near zero near the middle of the uint32 range, unlike the magnitude ordering required for signed varints. Keep SPECIALIZED as a compact, exact building block for residual coding; do not replace ordinary signed arithmetic with it.
