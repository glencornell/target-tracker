# target-tracker

A project under modernization for passive civilian observation and offline geospatial analysis.

**Current status:** the Qt-free C++23 library provides a validated, data-only geographic coordinate record. Historical numerical implementations and applications are not part of the supported build. No geospatial calculation or hardware integration is implemented.

## Build the Qt-free library

Prerequisites: Linux, CMake 3.28+, Make, GCC 14+ or Clang 18+ with a C++23 standard library (including `std::expected`).

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

Use `release` in place of `debug` for a Release build. See [build and verification](docs/build.md) for compiler selection, sanitizer and coverage commands.

No third-party runtime or test framework is required by the library. Legacy qmake files are retained temporarily for historical review; they are not part of the supported build.

See the [API and coding conventions](docs/api-design.md), [review dispositions](docs/phase-b-review-dispositions.md) and the [modernization plan](docs/modernization-plan.md) for sequencing and scope.
