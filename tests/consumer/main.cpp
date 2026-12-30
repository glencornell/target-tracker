#include <geotracker/geographic_coordinate.hpp>

auto main() -> int
{
    const auto record = geotracker::GeographicCoordinate::create(0.25, -0.5);
    return record && record->latitude_degrees() == 0.25 &&
                   record->longitude_degrees() == -0.5 &&
                   !record->ellipsoidal_height_meters()
               ? 0 : 1;
}
