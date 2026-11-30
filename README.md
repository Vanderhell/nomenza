<p align="center"><img src="assets/banner.svg" alt="Nomenza"></p>

# Nomenza

Nomenza is a compact C99 library for decimal editing, radix conversion, signed integer encodings and packed-decimal inspection. Its operations suit embedded protocols, compact numeric fields, telemetry formats and deterministic data conversion.

## Capabilities

- Decimal digit extraction, insertion, removal, replacement and counting.
- Base-N and mixed-radix packing/unpacking.
- Sign-magnitude, one's-complement and zigzag/unfolded integer mappings.
- IBM MQ packed-decimal validation and sign inspection.
- Independent C99 translation units with a namespaced API.

Inputs, outputs and working buffers are caller-owned. The library does not require an operating system, heap allocation or external runtime library.

## Quick start

```c
#include <nomenza/decimal_digit_extract_u32.h>
#include <stdint.h>

int main(void) {
    uint8_t digit = 0;
    if (!nomenza_decimal_digit_extract_u32(UINT32_C(4207), 2, &digit)) return 1;
    return digit == 2 ? 0 : 2;
}
```

## Build and integrate

```sh
cmake -S . -B build -DNOMENZA_BUILD_TESTS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

For CMake consumers, link `Nomenza::Nomenza` using `add_subdirectory()` or install the package and use `find_package(Nomenza CONFIG REQUIRED)`. For selective source integration, compile the required `src/*.c` files and add `include/` to the include path. See [Architecture](docs/ARCHITECTURE.md) and [API Reference](docs/API_REFERENCE.md).

## Validation status

After moving the preserved module sources into the test-only oracle tree, GCC 16.1 Debug/Release passed 52/52 CTest each; MSVC 19.42 and ClangCL 19.1.5 Debug/Release passed 52/52 each. ASan/UBSan are **NOT RUN**; GitHub Actions run `46382363767` for this change was blocked before job execution by account billing/spending enforcement. Current ESP32-S3 API validation is **HW NOT VERIFIED**; current per-API timing and isolated memory figures are **NOT MEASURED**. Details are recorded in [Testing](docs/TESTING.md), [Audit](docs/AUDIT.md) and [Performance](docs/PERFORMANCE.md). CI status is available on the [Actions page](https://github.com/Vanderhell/nomenza/actions).

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
