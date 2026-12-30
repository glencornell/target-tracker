# target-tracker

A Qt-free C++23 library for validated geographic data records, with a separate offline local-record validator. The library stores caller-supplied WGS 84 geographic records; it does not calculate positions or directions, establish measurement accuracy, track moving objects or control hardware.

**Modernization status:** the look-angle functionality and both original CLI workflows are not yet restored. See [#17](https://github.com/glencornell/target-tracker/issues/17) and the [modernization plan](docs/modernization-plan.md). Phase F separately tracks passive civilian GPS reporting at received-report cadence in [#19](https://github.com/glencornell/target-tracker/issues/19), [#20](https://github.com/glencornell/target-tracker/issues/20) and [#21](https://github.com/glencornell/target-tracker/issues/21). Release readiness remains blocked pending independent numerical and reporting verification; no live look-angle or hardware-control functionality is planned.

## Build and test

Linux, CMake 3.28+, Make, GCC 14+ or Clang 18+ with a C++23 standard library.

```sh
cmake --preset debug
cmake --build --preset debug --parallel
ctest --preset debug
```

Use `release` for Release builds. No additional project library dependencies or dependency downloads are required.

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

- [API and architecture](docs/api-design.md)
- [Build, tests and contributor commands](docs/build.md)
- [Offline validator](docs/offline-validator.md)
- [Data assurance and limitations](docs/data-assurance.md)
- [Review dispositions](docs/review-dispositions.md) and [release readiness](docs/release-readiness.md)

The historical Qt and numerical implementation remains in Git history; see [retirement and attribution](docs/legacy-retirement.md). No compatibility with it is promised.
