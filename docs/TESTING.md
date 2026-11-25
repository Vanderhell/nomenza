# Nomenza Testing

## Current local evidence

The implemented source/header inventory contains 19 callable API functions. Direct calls now occur for all **19/19** in root CTest sources. `tests/missing_api_coverage.c` covers six previously absent calls: base-N unpack, integer unmix, mixed-radix decode, ones-complement decode, sign-magnitude decode, and signed unfold.

That test uses explicit `CHECK` logic (active in Release) and fixed-seed 100,000-case loops for base-N decoding, mixed-radix encode/decode against an independent exact positional model, signed representation decoding against the corresponding mathematical definitions, zigzag unfolding against widened arithmetic, and integer-unmix round trips against the forward 32-bit mixer. It also checks buffer/output preservation on invalid capacity and invalid parameters. Direct call coverage is not proof of full semantic completeness.

Current MSVC 19.42.34444.0 Windows x64 with strict warnings:

- Release: **32/32 CTest entries PASS**.
- Debug: **32/32 CTest entries PASS**.
- GCC/Clang and current sanitizer results after this addition: **NOT RUN**.
- Exact-current-commit GitHub Actions: **NOT RUN**; check after push.
- ESP32-S3 current API-level verification: **HW NOT VERIFIED**. Per-API cycles and isolated flash/RAM/stack: **NOT MEASURED**.

Earlier compiler and hardware records in this repository refer to earlier source revisions. The historical `NOMENZA_ALL12_PASS` marker was a suite-level marker and is not complete per-API hardware evidence.

## Reproduce

```sh
cmake -S . -B build -DBUILD_TESTING=ON -DSTRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
cmake -S . -B build-release -DBUILD_TESTING=ON -DSTRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-release --config Release
ctest --test-dir build-release -C Release --output-on-failure
```
