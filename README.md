# target-tracker

A project under modernization for passive civilian observation and offline geospatial analysis.

**Current status:** the Qt-free C++23 library provides a validated, data-only geographic coordinate record. An offline local-record validator checks the data contract. The historical numerical implementations and applications have been removed. No geospatial calculation or hardware integration is implemented.

## Build the Qt-free library

Prerequisites: Linux, CMake 3.28+, Make, GCC 14+ or Clang 18+ with a C++23 standard library (including `std::expected`).

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

Use `release` in place of `debug` for a Release build. See [build and verification](docs/build.md) for compiler selection, sanitizer and coverage commands.

No third-party runtime or test framework is required. The new build and source tree are Qt-free; see [legacy retirement](docs/legacy-retirement.md) for removed code and attribution. See [offline validator usage](docs/offline-validator.md) for the utility.

See the [API and coding conventions](docs/api-design.md), [review dispositions](docs/phase-b-review-dispositions.md), [data assurance](docs/data-assurance.md) and the [modernization plan](docs/modernization-plan.md) for sequencing and scope.
