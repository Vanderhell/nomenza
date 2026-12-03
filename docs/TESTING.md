# Testing

## Run the test suite

```sh
cmake -S . -B build -DNOMENZA_BUILD_TESTS=ON -DNOMENZA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use a separate build directory and CMAKE_BUILD_TYPE=Release for Release validation. Test checks remain active in both configurations.

## Recorded results

| Compiler | Debug | Release |
|---|---:|---:|
| GCC 16.1.0 | 55/55 PASS | 55/55 PASS |
| ClangCL 19.1.5 | 55/55 PASS | 55/55 PASS |
| MSVC 19.42.34444 | 55/55 PASS | 55/55 PASS |

The suite directly calls all 21 public APIs. The signed offset conversion test compares both directions with exact `int64_t` mathematical references, checks signed and unsigned boundaries, verifies output preservation on failure, and runs 100,000 deterministic cases per direction. The suite also includes fixed-seed differential tests for the other covered conversion and ranking operations. Public headers are compiled independently as C and together as C++.

The residual zigzag test exhaustively verifies all signed 16-bit values, then checks 100,000 deterministic signed inputs and 100,000 arbitrary unsigned codes with independent wide-integer encode/decode references. Checks use explicit failure handling and remain active in Release.

AddressSanitizer and whole-library UndefinedBehaviorSanitizer: NOT RUN. The available Windows GCC installation has no linkable UBSan runtime (`-lubsan`); ClangCL's ASan compile/link probe lacks the runtime symbol `__asan_init`. ESP32-S3 API-level validation: HW NOT VERIFIED. Per-API timing and isolated memory measurements: NOT MEASURED.

Passing tests cover the executed inputs and do not establish exhaustive correctness over all possible input values.
