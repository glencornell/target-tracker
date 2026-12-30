# target-tracker

A project under modernization for passive civilian observation and offline geospatial analysis.

**Current status:** the C++23/CMake foundation is under development. The legacy library and utilities are not yet migrated or validated. The new build compiles and tests a toolchain probe only; it is not a usable geospatial library.

## Build the Qt-free foundation

Prerequisites: Linux, CMake 3.28+, Make, GCC 14+ or Clang 18+ with a C++23 standard library (including `std::expected`).

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

Use `release` in place of `debug` for a Release build. See [build and verification](docs/build.md) for compiler selection, sanitizer and coverage commands.

No third-party runtime or test framework is required by the foundation. Legacy qmake files are retained temporarily for historical review; they are not part of the supported build.

See the [modernization plan](docs/modernization-plan.md) for sequencing and scope.
