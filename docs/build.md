# Build and integrate

## Requirements

Linux, CMake 3.28+, Make, GCC 14+ or Clang 18+ with a C++23 standard library, and [PROJ 9 development files](proj.md). On Ubuntu 24.04, install `libproj-dev` and the chosen compiler. Clang CI uses libc++ and libc++abi.

## Build from source

From the repository root:

```sh
CXX=g++-14 cmake --preset debug
cmake --build --preset debug --parallel
ctest --preset debug
```

Use `release` for an optimized build. Build directories are `build/<preset>`. Configure with `--fresh` when switching compilers. For Clang use `CXX=clang++-18 CXXFLAGS=-stdlib=libc++`.

## Install and use

```sh
cmake --preset release -DBUILD_TESTING=OFF
cmake --build --preset release --parallel
cmake --install build/release --prefix "$PWD/install"
```

In your CMake project:

```cmake
find_package(geotracker CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE geotracker::geotracker)
```

Configure your project with `-DCMAKE_PREFIX_PATH=/path/to/install`. The exported target propagates the C++23 requirement; PROJ 9 must also be discoverable.

To build the [standalone example](../examples/coordinate.cpp):

```sh
cmake -S examples -B build/example -DCMAKE_PREFIX_PATH="$PWD/install"
cmake --build build/example
./build/example/coordinate
```

The installation contains headers, a static library, CMake package files and three executables. Instrumented builds cannot be installed. See [release status](release-readiness.md) before redistribution.
