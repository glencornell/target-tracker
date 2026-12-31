# PROJ dependency

The maintainer requested PROJ for the offline WGS 84 survey operation. The legacy GeoPoint source adapted historical geocentric routines. The current implementation calls the maintained [PROJ cart operation](https://proj.org/en/stable/operations/conversions/cart.html) through its C API. No legacy code or data was imported. PROJ supplies the ellipsoid conversion and a stable boundary across the tested C++ standard libraries. A private implementation would duplicate the conversion. GeographicLib's LocalCartesian is another viable approach, but adding a second runtime library would duplicate this functionality.

## Installed package and offline builds

Install PROJ 9 development files and their runtime dependencies, for example `libproj-dev` on Ubuntu 24.04. The regular project and downstream CMake configurations locate `PROJ::proj` via the PROJ package config, with no source downloads. Set `CMAKE_PREFIX_PATH` for a nonstandard prefix. An unavailable package fails configuration. The static geotracker package does not bundle PROJ. A downstream consumer needs the development package too. Distribution builds may include additional dependencies such as TIFF and curl. The explicit operation uses no transformation grids or network requests.

## Pinned source build

The separate CPM project keeps PROJ options, dependency installation and third-party warnings out of the application build. Have Git, a C/C++ toolchain, CMake 3.28+, the sqlite3 executable and SQLite development files available. Use an empty local prefix.

```sh
prefix="$PWD/build/proj-prefix"
cmake -S cmake/proj -B build/proj-deps -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$prefix" -DCPM_SOURCE_CACHE="$PWD/build/cpm-cache"
cmake --build build/proj-deps --parallel 2
cmake --install build/proj-deps
export CMAKE_PREFIX_PATH="$prefix${CMAKE_PREFIX_PATH:+:$CMAKE_PREFIX_PATH}"
export LD_LIBRARY_PATH="$prefix/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
cmake --preset debug
cmake --build --preset debug --parallel
ctest --preset debug
```

The first CPM fetch requires GitHub access. To configure without network, use an already installed prefix or pass `-DCPM_PROJ_SOURCE=/absolute/path/to/verified/PROJ` to the dependency configure command with a clean, pre-fetched checkout at the pinned commit. The source configuration uses shared PROJ, SQLite, no Qt and disables TIFF, curl, upstream apps, examples and tests. Adapt the loader path for a different install libdir.

## Provenance and updates

- [OSGeo/PROJ 9.5.1](https://github.com/OSGeo/PROJ/tree/41f79ccfe107d3951dac6826f289b55d17cc3b81) pinned to `41f79ccfe107d3951dac6826f289b55d17cc3b81`. Retain the [upstream notice](../cmake/proj/COPYING) and any applicable dependency and data notices when redistributing.
- [CPM.cmake 0.42.0](https://github.com/cpm-cmake/CPM.cmake/tree/d9364ce284d92f4e18a96a7ca27e2c5deecf6700) at `d9364ce284d92f4e18a96a7ca27e2c5deecf6700`. Vendored `cmake/CPM.cmake` from that tree with its [MIT license](../cmake/CPM-LICENSE). The bootstrap supplies the version for the upstream source file.
- Compare the checkout HEAD with the full pinned commit and verify a clean source tree. For upgrades, inspect release changes, source and license diffs, refresh pins and notices together, and repeat offline configuration, reference comparisons, sanitizer, Qt-free and relocated consumer checks. Recheck package-specific dependencies before distribution.
