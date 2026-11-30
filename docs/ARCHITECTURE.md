# Nomenza architecture and integration

## Source layout

- `include/nomenza/`: public, self-contained C99 headers.
- `src/`: explicitly listed production translation units; each public operation can be selected independently where its implementation is self-contained.
- `tests/`: direct tests, preserved oracle snapshots, and the original module-source archive under `tests/oracle/legacy_modules/`. CMake keeps it out of installation and only compiles it when module source checks are enabled.
- `cmake/`: package configuration for installation and `find_package()`.

Production code uses a library-specific `nomenza_` namespace. Historical test snapshots are isolated from the public include tree and do not define product APIs.

## CMake integration

Consumer project:

```cmake
add_subdirectory(path/to/nomenza)
target_link_libraries(app PRIVATE Nomenza::Nomenza)
```

Installed package:

```cmake
find_package(Nomenza CONFIG REQUIRED)
target_link_libraries(app PRIVATE Nomenza::Nomenza)
```

Configure optional checks with `-DNOMENZA_BUILD_TESTS=ON`. Strict warnings are target-local and enabled by `NOMENZA_STRICT_WARNINGS`; consuming project compiler settings are not changed. Selected-source integration consists of compiling the corresponding `src/*.c` file and adding `include/` to the include path.
