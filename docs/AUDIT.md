# Audit summary

## Public API and build

- 19 public C99 functions are declared under include/nomenza/.
- CMake exports the static target Nomenza::Nomenza, installs the public headers, and provides a package configuration.
- Public headers compile independently as C and together in one C++ translation unit.

## Validation

Strict-warning Debug and Release test runs passed 52/52 CTest entries with GCC 16.1.0, ClangCL 19.1.5, and MSVC 19.42. The installed package consumer also configured, linked, and ran successfully.

These are finite test results, not an exhaustive correctness proof. No production algorithm change is included in the documented validation work.

## Remaining limits

- AddressSanitizer and whole-library UndefinedBehaviorSanitizer: NOT RUN.
- Current ESP32-S3 API validation: HW NOT VERIFIED.
- Per-operation timing and isolated flash, static RAM, and stack: NOT MEASURED.
- Direct-call coverage does not establish complete semantic coverage for every API.