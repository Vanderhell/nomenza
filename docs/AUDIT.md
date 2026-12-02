# Audit summary

## Public API and build

- 21 public C99 functions are declared under include/nomenza/.
- CMake exports the static target Nomenza::Nomenza, installs the public headers, and provides a package configuration.
- Public headers compile independently as C and together in one C++ translation unit.

## Validation

Strict-warning Debug and Release runs pass 55/55 CTest entries with GCC 16.1.0, ClangCL 19.1.5, and MSVC 19.42. The added `nomenza_twos_to_offset_i32` and `nomenza_offset_to_twos_i32` are directly checked against exact `int64_t` references across signed/unsigned boundaries and 100,000 fixed-seed cases per direction. The Release package was installed and consumed by a separate GCC CMake project using `find_package(Nomenza CONFIG REQUIRED)`; both new headers linked and executed successfully.

These are finite test results, not an exhaustive correctness proof. The two additions port the checked offset arithmetic already present in the retained generic conversion implementation; existing API behavior was not changed.

## Remaining limits

- AddressSanitizer and whole-library UndefinedBehaviorSanitizer: NOT RUN; sanitizer runtimes were unavailable in the tested Windows toolchains.
- Current ESP32-S3 API validation: HW NOT VERIFIED.
- Per-operation timing and isolated flash, static RAM, and stack: NOT MEASURED.
- Direct-call coverage does not establish complete semantic coverage for every API.
