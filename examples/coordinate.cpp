#include <geotracker/geographic_coordinate.hpp>

#include <iostream>

auto main() -> int
{
    const auto record = geotracker::GeographicCoordinate::create(0.25, -0.5);
    if (!record) {
        std::cerr << "Invalid geographic record\n";
        return 1;
    }

    std::cout << record->latitude_degrees() << ", "
              << record->longitude_degrees() << '\n';
    return 0;
}
