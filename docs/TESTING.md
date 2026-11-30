# Nomenza testing and audit status

## Current source revision evidence

- Public callable APIs: 19, declared in `include/nomenza/` and implemented in the explicit production source list.
- Direct test call sites: 19/19 located in direct tests and preserved oracle snapshots. Presence of a call is not exhaustive semantic verification.
- After archive relocation, MSVC 19.42.34444.0, strict warnings: Debug 52/52 CTest PASS; Release 52/52 PASS. The optional `__int128` reference setting was disabled.
- After archive relocation, GCC 16.1.0 (MinGW x64), `-Wall -Wextra -Wpedantic -Werror`: Debug 52/52 PASS; Release 52/52 PASS.
- After archive relocation, ClangCL 19.1.5 with Visual Studio 2022 x64: Debug 52/52 PASS; Release 52/52 PASS. The optional wide-integer reference setting was enabled.
- Preserved module source checks build in Debug and Release under GCC, MSVC and ClangCL.
- Linux Clang 22.1.8: NOT RUN on this revision; ClangCL was used for current local Clang-family validation.
- ASan/UBSan: NOT RUN on this Windows toolchain; the available GCC distribution is MinGW and sanitizer runtime support was not established.
- External installed-package consumer: PASS using `find_package(Nomenza CONFIG REQUIRED)` and `Nomenza::Nomenza`.
- ESP32-S3 current API-level verification: **HW NOT VERIFIED**. Per-API timing and isolated flash/RAM/stack: **NOT MEASURED**.
- The 26 original module packages (83 files) were moved to `tests/oracle/legacy_modules/`; SHA-256 comparison against the internal PrimitiveCore backup found 83/83 identical files. The archive remains outside installation.
- GitHub Actions for archive-relocation commit `a981ac31c70ef678e12add37db43f1d2bf93854a`: run [46382363767](https://github.com/Vanderhell/nomenza/actions/runs/46382363767), all eight jobs blocked before startup by account billing/spending enforcement. Remote validation is **BLOCKED / NOT RUN**, not a code test result.

Release checks remain active: test targets explicitly undefine `NDEBUG` (or equivalent) so preserved `assert`-based snapshot checks execute in Release. New coverage tests use explicit `CHECK` expressions.

The preserved snapshots retain original test cases while compiling against the current `nomenza_` API. One archived test refers to `bcd_validate`, for which there is no matching current public declaration and implementation; it is excluded and is not counted among the 19 APIs.

## Seeded differential coverage added

`tests/missing_api_coverage.c` contains fixed-seed 100,000-case runs for base-N decoding against positional division, mixed-radix encode/decode against independent positional arithmetic, signed representation decoding against mathematical definitions, signed unfolding, and integer unmix against the forward mixer. It also verifies invalid capacity and output preservation for tested failure cases. These tests add direct calls for six previously uncovered operations. Other operations retain direct historical tests; their complete semantic coverage remains under review.

## Reproduce

```sh
cmake -S . -B build -DNOMENZA_BUILD_TESTS=ON -DNOMENZA_BUILD_ARCHIVED_MODULE_TESTS=ON -DNOMENZA_STRICT_WARNINGS=ON -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

Use `-DCMAKE_BUILD_TYPE=Release` for GCC/Clang Release builds. Visual Studio generators select configuration with `--config Debug` or `--config Release`.

## Audit limitations

Direct-call counts do not establish exhaustive correctness. The 100,000-case runs apply only to the operations and domains stated above. No global correctness or worst-case performance claim is made.
- Exact commit `cd85ef1f27960ee15efb644446b474f6453e2de9`: GitHub Actions run [45697057856](https://github.com/Vanderhell/nomenza/actions/runs/45697057856) marked all eight matrix jobs failed before steps started. Check-run annotations explicitly cite account payment/spending-limit status. This is a remote execution blocker, not a code test result.


## Latest pushed commit

Commit `21230dff0bdc4866c1df733faa22d56ca9229008` has workflow run [46093903152](https://github.com/Vanderhell/nomenza/actions/runs/46093903152). GitHub prevented all eight jobs from starting before steps because of an account payment/spending-limit restriction (confirmed in check annotations). A retry was blocked the same way. Remote CI and sanitizer execution are **NOT RUN** for this commit; local MSVC Release validation remains 52/52.
