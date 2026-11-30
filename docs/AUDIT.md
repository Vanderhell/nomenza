# Nomenza audit register

## Verified in this migration

- 19 public declarations and implementations are namespaced with `nomenza_`; public headers reside in `include/nomenza/`.
- Product CMake exports `Nomenza::Nomenza`, has an explicit source list, target-local strict warnings, install rules and a package config.
- Every public header compiled independently; all public headers also compiled in one C++ translation unit.
- After relocating preserved module sources, GCC 16.1 Debug/Release: 52/52 CTest PASS each; MSVC 19.42 Debug/Release: 52/52 PASS each; ClangCL 19.1.5 Debug/Release: 52/52 PASS each. Preserved module source checks build in all six configurations.
- The 26 original module packages (83 files) are preserved in the test-only tree and SHA-256 compared against the internal PrimitiveCore copy: 83/83 match.
- Preserved original production source bodies were namespace-migrated without algorithm changes. No production algorithm defect was confirmed during this migration.
- One incompatible archived test references an unimplemented `bcd_validate` symbol and is excluded. It is not part of the 19 implemented public APIs.

## Confirmed build integration defect

- A literal backslash-n token at the end of the top-level `CMakeLists.txt` caused a CMake parse error when Nomenza was added as a subdirectory. Reproduction: `cmake -S <collection integration> -B <build>` stopped at `CMakeLists.txt:152` with `Expected a command name, got unquoted argument with text "\n"`. Removed only the two trailing characters. The standalone MSVC Release configure/build then succeeded and CTest passed 52/52. The shared all-library integration is the permanent regression check.

## Open validation

- GCC ASan/UBSan and Linux Clang 22: NOT RUN on the relocated-source revision. ClangCL has been run as recorded in `TESTING.md`.
- GitHub Actions for archive-relocation commit `a981ac31c70ef678e12add37db43f1d2bf93854a`: run [46382363767](https://github.com/Vanderhell/nomenza/actions/runs/46382363767) was blocked before all eight jobs started; remote tests are BLOCKED / NOT RUN.
- Final push commit `21230dff0bdc4866c1df733faa22d56ca9229008`: workflow run [46093903152](https://github.com/Vanderhell/nomenza/actions/runs/46093903152) failed all eight jobs before any step; GitHub annotations cite account payments/spending limit. Remote test result is NOT RUN. A manual retry was also blocked for the same reason.
- Current ESP32-S3 API-level verification, cycle timing, isolated flash/RAM and stack measurement: NOT VERIFIED / NOT MEASURED.
- Detailed independent semantic review of all 19 API contracts remains ongoing; direct call coverage alone is not proof of completeness.

## Known source/API boundary

`bcd_validate` occurs only in an archived test contract without a matching current public header and implementation. No API has been added to resolve it. The preserved historical module tree remains under `tests/oracle/legacy_modules/` for internal comparison and is not exposed through the public include hierarchy.
- Exact-commit Actions run `45697057856` for `cd85ef1f27960ee15efb644446b474f6453e2de9`: 8/8 jobs were prevented from starting by the GitHub account payment/spending-limit restriction (check-run annotations); no workflow tests executed.
