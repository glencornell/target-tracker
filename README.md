# target-tracker

Qt-free C++23 library for WGS 84 coordinates and look angles. Use [target-tracker --live](docs/live-gps.md) to recalculate azimuth, elevation and slant range whenever either GPS source reports a position. For fixed sites use [look-angle-calculator](docs/look-angle.md). Use [target-tracker FILE](docs/archive-inspector.md) to check archived records.

## Build and test

Use Linux, CMake 3.28+, Make, GCC 14+ or Clang 18+ with a C++23 standard library, and PROJ 9 development files. See [PROJ installation and pinned CPM build](docs/proj.md).

```sh
cmake --preset debug
cmake --build --preset debug --parallel
ctest --preset debug
./build/debug/look-angle-calculator 10,179.999,10 10,-179.999,20
t=$(date +%s%3N)
printf 'observer,%s,0,0,0\ntarget,%s,0,0,10\nobserver,%s,0,0,20\n' "$t" "$t" "$t" | ./build/debug/target-tracker --live
```

## Consume the library

Install a non-instrumented build locally (see the [release checklist](docs/release-readiness.md) before redistribution):

```sh
cmake --preset release
cmake --build --preset release --parallel
cmake --install build/release --prefix "$PWD/install"
cmake -S examples -B build/example -DCMAKE_PREFIX_PATH="$PWD/install"
cmake --build build/example
./build/example/coordinate
```

Downstream CMake projects use `find_package(geotracker CONFIG REQUIRED)` and link `geotracker::geotracker`, which propagates the C++23 requirement. See [the example](examples/coordinate.cpp).

## Documentation

- [Look-angle API, CLI and limitations](docs/look-angle.md)
- [PROJ dependency and offline builds](docs/proj.md)

- [API and architecture](docs/api-design.md)
- [Build, tests and contributor commands](docs/build.md)
- [Offline validator](docs/offline-validator.md) and [archive inspector](docs/archive-inspector.md)
- [Phase E independent numerical-review packet](docs/phase-e-review-packet.md)
- [Data assurance and limitations](docs/data-assurance.md)
- [Review dispositions](docs/review-dispositions.md) and [release readiness](docs/release-readiness.md)

The historical Qt and numerical implementation remains in Git history; see [retirement and attribution](docs/legacy-retirement.md). No compatibility with it is promised.
