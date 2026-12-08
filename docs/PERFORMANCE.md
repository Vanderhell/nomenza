# Performance and memory

## ESP32-S3 validation firmware

The validation firmware was built with ESP-IDF v5.5.1, Xtensa GCC 14.2.0 and `-O3`, for an ESP32-S3 revision v0.2 at 240 MHz. The complete app image was 223,888 bytes (0x36a90), including ESP-IDF runtime, test harness and linked Nomenza modules. This is not an isolated library flash measurement.

Per-API cycles, isolated library flash contribution, static RAM contribution and measured stack high-water usage were not collected. The runner used a configured 16,384-byte main task stack and completed without a stack overflow; this is not a measured stack-usage bound.
