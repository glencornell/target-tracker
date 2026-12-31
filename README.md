# target-tracker

`geotracker` is a C++23 geospatial library for civilian observation and surveying. It provides validated WGS 84 coordinates, PROJ-backed look-angle calculations and GPS report handling. Accompanying command-line tools recalculate look angles on [live GPS reports](docs/live-gps.md), calculate fixed-site geometry, validate records and inspect archives.

## Use in your project

After [building and installing the library](docs/build.md#install-and-use), link the exported CMake target:

```cmake
find_package(geotracker CONFIG REQUIRED)
target_link_libraries(my_app PRIVATE geotracker::geotracker)
```

Create a geographic coordinate and handle invalid input:

```cpp
#include <geotracker/geographic_coordinate.hpp>
#include <iostream>

auto main() -> int
{
    const auto record = geotracker::GeographicCoordinate::create(0.25, -0.5);
    if (!record) {
        return 1;
    }
    std::cout << record->latitude_degrees() << ", "
              << record->longitude_degrees() << '\n';
}
```

See the [standalone CMake example](examples/).

## Documentation

- [Build, install and integrate](docs/build.md)
- [Library API and data contracts](docs/api.md)
- [Command-line tools](docs/tools.md)
- [Architecture](docs/architecture.md)
- [Contributing](CONTRIBUTING.md)
- [Release status and licensing](docs/release-readiness.md)
