# Performance and memory

## ESP32-S3 validation firmware

The validation firmware was built with ESP-IDF v5.5.1, Xtensa GCC 14.2.0 and `-O3`, for an ESP32-S3 revision v0.2 at 240 MHz. The complete app image was 223,888 bytes (0x36a90), including ESP-IDF runtime, test harness and linked Nomenza modules. This is not an isolated library flash measurement.

API cycle observations and linked production-source flash/static RAM contributions are reported in the profile section below. Stack usage was not measured.

## ESP32-S3 API profiling - 2026-12-09

Measured on the ESP32-S3 revision v0.2 at 240 MHz using ESP-IDF 5.5.1 and Xtensa GCC 14.2.0 (`-O3`). Profiling is opt-in in the hardware project (`-D HW_PROFILE_MODE=ON`); the normal hardware test build does not compile profiler hooks or skip test cases. The profile build applied `-finstrument-functions` to library translation units. Values are observed cycles per call (mean, minimum and maximum) for calls reached by those tests. The instrumentation excludes each function's own entry/exit hook work from its local interval, but nested library calls are included and their profiler hook work can affect the caller interval. Maximum values are observations, not worst-case execution-time bounds. A call count of zero means the profile test set did not reach that API.

The uninstrumented validation link map attributes **1611 bytes of linked flash sections** and **0 bytes of linked static RAM sections** to `21` production source objects. These are source-object contributions from the test-linked build, not a universal full-library package size. Runtime, test harness and profiler sections are excluded. Stack usage was not measured.

| Public API | Calls | Mean cycles | Minimum | Maximum |
|---|---:|---:|---:|---:|
| `nomenza_ascii_pair_to_bcd_u32` | 131082 | 47 | 43 | 1463 |
| `nomenza_base_n_pack_u32` | 23 | 320 | 48 | 1088 |
| `nomenza_base_n_unpack_u32` | 200009 | 337 | 48 | 2539 |
| `nomenza_decimal_digit_extract_u32` | 2000196 | 79 | 38 | 1513 |
| `nomenza_decimal_insert_digit_u32` | 29126888 | 172 | 45 | 1685 |
| `nomenza_decimal_remove_digit_u32` | 2580814 | 150 | 36 | 1590 |
| `nomenza_decimal_replace_digit_u32` | 26553608 | 91 | 47 | 1575 |
| `nomenza_digit_count_u32` | 4000044 | 46 | 39 | 1514 |
| `nomenza_integer_unmix_u32` | 2231080 | 608 | 606 | 2114 |
| `nomenza_mixed_radix_decode_u32` | 200012 | 100 | 39 | 1711 |
| `nomenza_mixed_radix_encode_u32` | 100020 | 165 | 43 | 1583 |
| `nomenza_offset_to_twos_i32` | 100008 | 46 | 37 | 1492 |
| `nomenza_ones_complement_decode_i32` | 165543 | 40 | 36 | 1422 |
| `nomenza_ones_complement_encode_i32` | 65549 | 49 | 38 | 1446 |
| `nomenza_packed_decimal_sign_u32` | 2001034 | 41 | 38 | 1516 |
| `nomenza_packed_decimal_validate_u32` | 2001292 | 41 | 40 | 1515 |
| `nomenza_residual_zigzag_u32` | 1396626 | 37 | 37 | 1479 |
| `nomenza_sign_magnitude_decode_i32` | 165543 | 43 | 36 | 1484 |
| `nomenza_sign_magnitude_encode_i32` | 65547 | 50 | 39 | 1431 |
| `nomenza_signed_unfold_i32` | 1165546 | 32 | 32 | 1448 |
| `nomenza_twos_to_offset_i32` | 100009 | 45 | 38 | 1429 |
