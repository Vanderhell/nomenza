# ESP32-S3 validation: rm_integer_unmix_u32

## Result

Tested on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino ESP32 core 3.3.10. Board self-checks reported zero failures.

## Contract exercised

This is the exact inverse of the fixed 32-bit bijective mixer used by `rm_splitmix32_step`. It maps every uint32 word to its unique pre-mix word using modulo-2^32 multiplication and inverse right-xorshift stages. It is tied to those constants and is not a general hash inverse.

## Device and host checks

- Device exhaustively checked all 65,536 low-word inputs against an independently written forward mixer in both directions: `unmix(mix(x))==x` and `mix(unmix(y))==y`.
- Device checked 100,000 seeded full-width words against both inverse identities and checked `unmix(rm_splitmix32_step(x).output)==step.state` using the production forward primitive: PASS.
- Checked zero, `UINT32_MAX`, both multipliers, Weyl increment, and the high bit: PASS.
- Serial Python oracle independently inverted the modular multipliers and xor shifts for 2,007 values (including endpoints and 2,000 seeded words): PASS; elapsed 2.308 s.
- Strict host GCC C11 test passed both inverse identities for all low-16 inputs and 1,000,000 seeded full-width states, and verified inverse recovery of the production step state.
- Research validation reports Clang-cl strict source compile PASS; MSVC and ASan/UBSan unavailable, as documented in the experiment report.

## Timing and footprint

Board validation took 125,961 microseconds (about 0.126 s). A 10,000-call cycle-counter sample measured 39.25 cycles per unmix operation on varying full-width words.

The Xtensa unmix object contained 55 bytes of text, zero data, and zero BSS. The copied production forward mixer object contained 52 bytes of text. The complete test firmware used 328,672 bytes of flash and 22,184 bytes of global RAM; 305,496 bytes remained from the reported 327,680-byte dynamic-memory budget. These firmware totals include test and serial code.

## Build and target

Built and uploaded with Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`, Xtensa ESP32-S3 GCC. Flash verification succeeded. The production `splitmix32_step.c` was copied only as test support. No device sanitizer or alternate target compiler was used.

## Embedded use and security boundary

Useful for decoding/recovering state from values produced by this exact reversible SplitMix32-style permutation, or for deterministic generator diagnostics and test vectors. It is stateless, table-free, and measured at about 39 cycles on this target. It is not cryptography, collision resistance, authentication, or obfuscation; anyone with the output can recover the input. Use it only where reversible non-secret state encoding is intentional. For any other mixer, use its specifically derived inverse.

## Artifacts

`esp32s3.ino` tests both inverse identities and the production forward step, then measures target cycles. `verify_device.py` compares serial responses against a Python modular-inverse/xorshift oracle. `tests/host_differential.c` retains the research full-width harness, and `tests/splitmix32_step.c` is the production forward function copied as test support. The copied inverse source and headers are isolated under this directory.
