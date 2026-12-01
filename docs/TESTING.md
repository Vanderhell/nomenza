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
| GCC 16.1.0 | 52/52 PASS | 52/52 PASS |
| ClangCL 19.1.5 | 52/52 PASS | 52/52 PASS |
| MSVC 19.42.34444 | 52/52 PASS | 52/52 PASS |

The suite directly calls all 19 public APIs. It includes fixed-seed differential tests with 100,000 cases for the covered conversion and ranking operations. Public headers are compiled independently as C and together as C++.

AddressSanitizer and whole-library UndefinedBehaviorSanitizer: NOT RUN. ESP32-S3 API-level validation: HW NOT VERIFIED. Per-API timing and isolated memory measurements: NOT MEASURED.

Passing tests cover the executed inputs and do not establish exhaustive correctness over all possible input values.