# ESP32-S3 validation: rm_digit_count_u32

## Result

Tested on the RoundMath ESP32-S3 Dongle v0.2 (ESP32-S3 revision 0.2, 240 MHz, USB-Serial/JTAG), Arduino ESP32 core 3.3.10. Board self-checks reported zero failures.

## Contract exercised

Returns the exact number of base-10 digits in a uint32 value, with zero counted as one digit. Output is always in the range 1..10. The implementation uses fixed decimal thresholds and does not format or mutate the input.

## Device and host checks

- Device exhaustively checked values 0..1,000,000 against an independent repeated-division digit counter: PASS.
- Checked all decimal powers-of-ten transition neighbors through 10^9, plus zero, one, and `UINT32_MAX`, against `snprintf` output length: PASS (30 selected values).
- Checked 100,000 seeded full-width uint32 values against repeated division: PASS.
- Serial Python decimal string-length oracle: 2,023 values (boundaries plus 2,000 seeded full-width values): PASS; elapsed 1.558 s.
- Strict GCC C11 host harness passed exhaustive 0..1,000,000, 1,000,000 seeded full-width values, and every decimal transition against `snprintf` length.
- Research validation reports Clang-cl strict implementation compile PASS; MSVC and ASan/UBSan unavailable, as documented in the experiment report.

## Timing and footprint

Device checks took 487,222 microseconds (about 0.487 s). A 10,000-call cycle-counter microbenchmark on varying uint32 values measured 30.01 cycles per threshold API call and 114.91 cycles per repeated-division reference call, about 3.8x faster in this test distribution.

The Xtensa candidate object contained 100 bytes of text, zero data, and zero BSS. The complete test firmware used 328,968 bytes of flash and 22,184 bytes of global RAM; 305,496 bytes remained from the reported 327,680-byte dynamic-memory budget. Firmware totals include test and serial code and are not primitive-only costs.

## Build and target

Built and uploaded with Arduino CLI 1.4.1, ESP32 Arduino core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`, Xtensa ESP32-S3 GCC. Flash verification succeeded. No device sanitizer or alternate target compiler was used.

## Embedded use

Useful when firmware needs to size a decimal buffer or choose a fixed-width decimal rendering path without formatting the value. The threshold implementation is fast on this board and has fixed bounded work. If the application already formats the number, a separate digit count duplicates that work; a combined conversion routine or standard formatter may be better. The helper handles only base 10 and uint32 inputs.

## Artifacts

`esp32s3.ino` contains the prefix, threshold-neighbor, random, and timing checks. `verify_device.py` compares serial results with Python decimal string length. `tests/host_differential.c` keeps the strict host `snprintf` oracle. The copied C source and `roundmath/` header are the isolated target build inputs.
