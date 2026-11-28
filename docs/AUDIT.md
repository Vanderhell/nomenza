# Nomenza audit register

## Verified in this migration

- 19 public declarations and implementations are namespaced with `nomenza_`; public headers reside in `include/nomenza/`.
- Product CMake exports `Nomenza::Nomenza`, has an explicit source list, target-local strict warnings, install rules and a package config.
- Every public header compiled independently; all public headers also compiled in one C++ translation unit.
- MSVC 19.42.34444.0 Release: 52/52 CTest entries passed, including direct and preserved snapshot tests.
- Preserved original production source bodies were namespace-migrated without algorithm changes. No production algorithm defect was confirmed during this migration.
- One incompatible archived test references an unimplemented `bcd_validate` symbol and is excluded. It is not part of the 19 implemented public APIs.

## Confirmed build integration defect

- A literal backslash-n token at the end of the top-level `CMakeLists.txt` caused a CMake parse error when Nomenza was added as a subdirectory. Reproduction: `cmake -S <collection integration> -B <build>` stopped at `CMakeLists.txt:152` with `Expected a command name, got unquoted argument with text "\n"`. Removed only the two trailing characters. The standalone MSVC Release configure/build then succeeded and CTest passed 52/52. The shared all-library integration is the permanent regression check.

## Open validation

- GCC/Clang Debug and Release, ASan, UBSan, and current MSVC Debug: NOT RUN for this namespace migration.
- Final push commit `21230dff0bdc4866c1df733faa22d56ca9229008`: workflow run [46093903152](https://github.com/Vanderhell/nomenza/actions/runs/46093903152) failed all eight jobs before any step; GitHub annotations cite account payments/spending limit. Remote test result is NOT RUN. A manual retry was also blocked for the same reason.
- Current ESP32-S3 API-level verification, cycle timing, isolated flash/RAM and stack measurement: NOT VERIFIED / NOT MEASURED.
- Detailed independent semantic review of all 19 API contracts remains ongoing; direct call coverage alone is not proof of completeness.

## Known source/API boundary

`bcd_validate` occurs only in an archived test contract without a matching current public header and implementation. No API has been added to resolve it. The preserved historical module tree remains available for internal comparison and is not exposed through the public include hierarchy.
- Exact-commit Actions run `45697057856` for `cd85ef1f27960ee15efb644446b474f6453e2de9`: 8/8 jobs were prevented from starting by the GitHub account payment/spending-limit restriction (check-run annotations); no workflow tests executed.
