# Contributing

Read the [architecture](docs/architecture.md) and [API contracts](docs/api.md) before changing interfaces. Keep changes focused; update tests and the relevant topic documentation in the same change.

## C++ conventions

- C++23; namespace `geotracker`. PascalCase types, snake_case functions and variables, trailing return types.
- Prefer RAII, Rule of Zero, scoped enums and const-correct interfaces.
- Use `[[nodiscard]]` for results that must be checked, `std::expected` for failures and `std::optional` for absent values.
- Keep public headers self-contained. Document units, validity, ownership, errors and execution semantics.
- Keep application I/O out of the library. Keep examples separate from tests.
- Review new dependencies for maintenance, license, provenance, transitive requirements and offline availability; prefer the pinned CPM mechanism or reviewed vendoring.

## Verification

First follow [build instructions](docs/build.md) and test Debug and Release configurations with `-DBUILD_TESTING=ON`. For GCC diagnostics, use a shell without Clang-specific flags:

```sh
CXX=g++-14 cmake --preset sanitizers
cmake --build --preset sanitizers --parallel
ctest --preset sanitizers

CXX=g++-14 cmake --preset coverage
cmake --build --preset coverage --parallel
ctest --preset coverage
bash tests/check_coverage_policy.sh
cmake -DGCOV=gcov-14 -DBUILD_DIR="$PWD/build/coverage" \
  -DMIN_LINE_PERCENT=80 -P tests/check_coverage.cmake
```

The coverage gate requires 80% line coverage per production implementation file. Update the coverage enrollment when adding, removing or moving implementation files under `src/` or `apps/`.

CI checks GCC and Clang, Debug and Release, sanitizers, coverage, dependency configuration and consumption of the installed package. Tests must check contracts in Release as well as Debug. Coverage is not a correctness or field-accuracy guarantee.

For package changes, build and run the external example and installed-consumer test. See [verification evidence](docs/verification.md) and [release requirements](docs/release-readiness.md).
