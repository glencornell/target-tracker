#include <geotracker/gps_tracker.hpp>
#include <geotracker/look_angle.hpp>
#include <geotracker/geographic_coordinate.hpp>

auto main() -> int
{
    const auto record = geotracker::GeographicCoordinate::create(0.25, -0.5);
    const auto a = geotracker::GeographicCoordinate::create(0, 0, 0).value();
    const auto b = geotracker::GeographicCoordinate::create(0, 0, 20).value();
    const auto angle = geotracker::look_angle(a, b);
    geotracker::GpsTracker tracker;
    const auto first = tracker.update({geotracker::GpsSource::observer, {}, a}, {});
    const auto second = tracker.update({geotracker::GpsSource::target, {}, b}, {});
    return first.status == geotracker::GpsStatus::waiting && second.angle &&
           second.angle->slant_range_meters == 20 && angle && !angle->azimuth_degrees && angle->slant_range_meters == 20 && record && record->latitude_degrees() == 0.25 &&
                   record->longitude_degrees() == -0.5 &&
                   !record->ellipsoidal_height_meters()
               ? 0 : 1;
}
