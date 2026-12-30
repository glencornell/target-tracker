# Build and verification

## Supported build

Linux is the initial supported environment. Use CMake 3.28 or later, Make, and GCC 14 (GNU standard library) or Clang 18 with a compatible C++23 standard library. On Ubuntu 24.04 the CI Clang configuration uses libc++ 18 and libc++abi 18 development packages. The compiler probe requires C++23 language mode, `std::expected` and `std::to_underlying`; unsupported compiler/library combinations fail compilation.

The supported build produces the static `geotracker` data-only library (CMake alias `geotracker::geotracker`), the `geotracker-validate` and `target-tracker` offline commands, and a separate non-installed toolchain probe. With testing enabled, a standalone consumer-header compile check, a library-linked contract test and utility integration tests are included. The historical Qt/qmake code has been removed from the active tree; no old numerical or application behavior is claimed validated.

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
cmake -DGCOV=gcov-14 -DBUILD_DIR="$PWD/build/coverage" -P tests/check_coverage.cmake
```

CTest reports failures and fails when no tests are found. Both CLI process suites have a 60-second timeout. Sanitizers fail on findings. The coverage job reports separate statistics for the library, internal parser, validator and archive inspector implementation files. Test harnesses, the toolchain probe, and headers (including standard-library code) are excluded from the metric. The public header is directly tested through compile-time and runtime contracts. The coverage job also runs `bash tests/check_coverage_policy.sh` to exercise the coverage threshold with synthetic gcov summaries, including a below-threshold failure. CI enforces `MIN_LINE_PERCENT=80` for each retained implementation file, as approved in #25. For local informational reporting, the script defaults to 0; pass `-DMIN_LINE_PERCENT=80` to reproduce the CI gate. Keep retained project-owned C++ implementation files under `src/` or `apps/` and enroll each `.cpp`, `.cc` or `.cxx` translation unit in `tests/check_coverage.cmake` using its corresponding CMake object directory. The coverage check rejects missing, stale or duplicate source enrollment before collecting gcov summaries; the synthetic policy suite includes missing/stale enrollment cases. Tests, probes, examples, headers and third-party sources outside those production source directories are excluded. Coverage is not correctness certification.

## Dependencies

The supported library has no third-party library dependencies, requires no dependency downloads at configure time, and does not need Qt. If a future issue justifies a third-party library, prefer vendoring a pinned CPM.cmake release into `cmake/`; reviewed direct vendoring is permitted. Retain licenses and provenance, pin approved library versions, and document cache/offline build requirements. Do not add CPM or another dependency merely to demonstrate a package manager.

## CI

The Actions workflow builds and tests Debug and Release with GCC and Clang; separate GCC jobs exercise sanitizers and coverage. A clean Ubuntu container job verifies Qt packages and legacy build files are absent, builds/tests the code, and inspects executable dependencies. Release matrix jobs install, relocate and consume the exported package with both supported toolchains. The minimal container also verifies a relocated installation from a build with tests disabled. Ubuntu 24.04, CMake 3.28+ and the specified compiler/library baseline are checked through the actual job commands. Neither the toolchain probe, data-contract tests nor the utility integration checks establish legacy functionality or numerical accuracy. See [data assurance](data-assurance.md) and [offline validator usage](offline-validator.md).


## Install and contribute

Use the `release` preset and `cmake --install build/release --prefix /path/to/staging`. Downstream projects use `find_package(geotracker CONFIG REQUIRED)` and link `geotracker::geotracker`; set `CMAKE_PREFIX_PATH` to the staging prefix. The installed commands are `geotracker-validate` and `target-tracker`. Instrumented builds intentionally omit install rules.

Keep examples distinct from tests. Before proposing changes, run Debug and Release tests, then the sanitizer and coverage presets using GCC. Add deterministic regression tests for changed contracts and document any new dependency or limitation.
