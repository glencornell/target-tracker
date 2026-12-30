# Build and verification

## Supported build

Linux is the initial supported environment. Use CMake 3.28 or later, Make, and GCC 14 (GNU standard library) or Clang 18 with a compatible C++23 standard library. On Ubuntu 24.04 the CI Clang configuration uses libc++ 18 and libc++abi 18 development packages. The compiler probe requires C++23 language mode, `std::expected` and `std::to_underlying`; unsupported compiler/library combinations fail compilation.

The supported build produces the static `geotracker` data-only library (CMake alias `geotracker::geotracker`), the `geotracker-validate` offline command, and a separate non-installed toolchain probe. With testing enabled, a standalone consumer-header compile check, a library-linked contract test and utility integration tests are included. The historical Qt/qmake code has been removed from the active tree; no old numerical or application behavior is claimed validated.

## Commands

From the repository root:

```sh
CXX=g++-14 cmake --preset debug
cmake --build --preset debug --parallel
ctest --preset debug
```

Use the `release` preset for Release builds. Presets place output in separate `build/<preset>` directories. When changing toolchains, use a clean build directory (for example, configure with `--fresh`) rather than reusing the previous compiler cache.

For the initial Clang baseline, install Clang 18, libc++ 18 and libc++abi 18 development packages, then use a fresh configuration:

```sh
CXX=clang++-18 CXXFLAGS=-stdlib=libc++ cmake --fresh --preset debug
cmake --build --preset debug --parallel
ctest --preset debug
```

The documented presets enable tests and treat project-owned warnings as errors. Custom configurations may disable the latter with `-DTARGET_TRACKER_WARNINGS_AS_ERRORS=OFF`. `-DBUILD_TESTING=OFF` disables CTest registration, not compilation of the toolchain probe.

## Diagnostics

Use GCC 14 and separate directories for instrumentation:

```sh
CXX=g++-14 cmake --preset sanitizers
cmake --build --preset sanitizers --parallel
ctest --preset sanitizers

CXX=g++-14 cmake --preset coverage
cmake --build --preset coverage --parallel
ctest --preset coverage
gcov-14 -b -c build/coverage/CMakeFiles/geotracker.dir/src/geographic_coordinate.cpp.gcno
```

CTest reports failures and fails when no tests are found. Sanitizers fail on findings. The coverage job reports statistics for the project-owned retained library source, not the toolchain probe or standard-library headers. Contract tests link the actual library artifact. This is baseline evidence; final coverage eligibility and gates are established in #10.

## Dependencies

The supported library has no third-party library dependencies, requires no dependency downloads at configure time, and does not need Qt. If a future issue justifies a third-party library, vendor a pinned CPM.cmake release into `cmake/`, retain its license and provenance, pin the approved library version, and document cache/offline build requirements. Do not add CPM or another dependency merely to demonstrate a package manager.

## CI

The Actions workflow builds and tests Debug and Release with GCC and Clang; separate GCC jobs exercise sanitizers and coverage. A clean Ubuntu container job verifies Qt packages and legacy build files are absent, builds/tests the code, and inspects executable dependencies. Ubuntu 24.04, CMake 3.28+ and the specified compiler/library baseline are checked through the actual job commands. Neither the toolchain probe, data-contract tests nor the utility integration checks establish legacy functionality or numerical accuracy. See [data assurance](data-assurance.md) and [offline validator usage](offline-validator.md).
