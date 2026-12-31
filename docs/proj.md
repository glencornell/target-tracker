# PROJ dependency

The library links `PROJ::proj` privately. Both the main build and installed CMake package require a discoverable PROJ 9 package.

- Ubuntu 24.04: install `libproj-dev`.
- Nonstandard installation: set `CMAKE_PREFIX_PATH`.
- Normal configuration does not download dependencies. PROJ networking is disabled for the library's calculation.

## Pinned source build

The separate [dependency project](../cmake/proj/CMakeLists.txt) requires Git, C/C++ tools, CMake 3.28+, SQLite development files and the sqlite3 executable.

```sh
prefix="$PWD/build/proj-prefix"
cmake -S cmake/proj -B build/proj-deps -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_INSTALL_PREFIX="$prefix" -DCPM_SOURCE_CACHE="$PWD/build/cpm-cache"
cmake --build build/proj-deps --parallel
cmake --install build/proj-deps
export CMAKE_PREFIX_PATH="$prefix${CMAKE_PREFIX_PATH:+:$CMAKE_PREFIX_PATH}"
```

Ensure the shared PROJ library is discoverable by the runtime loader. For disconnected configuration use an installed package, or supply a verified clean checkout via `-DCPM_PROJ_SOURCE=/path/to/PROJ -DFETCHCONTENT_FULLY_DISCONNECTED=ON`.

## Provenance

| Dependency | Pinned revision | Notice |
| --- | --- | --- |
| [PROJ 9.5.1](https://github.com/OSGeo/PROJ/tree/41f79ccfe107d3951dac6826f289b55d17cc3b81) | `41f79ccfe107d3951dac6826f289b55d17cc3b81` | [COPYING](../cmake/proj/COPYING) |
| [CPM.cmake 0.42.0](https://github.com/cpm-cmake/CPM.cmake/tree/d9364ce284d92f4e18a96a7ca27e2c5deecf6700) | `d9364ce284d92f4e18a96a7ca27e2c5deecf6700` | [MIT](../cmake/CPM-LICENSE) |

Review pins, transitive dependencies, licenses and offline configuration together when updating. Distribution packages may have additional dependencies and notices.
