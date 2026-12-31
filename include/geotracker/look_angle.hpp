#pragma once

#include <geotracker/geographic_coordinate.hpp>

#include <expected>
#include <optional>

namespace geotracker {

struct LookAngle {
    // Clockwise from geodetic north. Absent for vertical or polar observations.
    std::optional<double> azimuth_degrees;
    double elevation_degrees;
    double slant_range_meters;
};

enum class LookAngleError { missing_height, unsupported_height, coincident, transform_failed };

// Straight line between two WGS 84 sites. Both ellipsoidal heights are required.
[[nodiscard]] auto look_angle(const GeographicCoordinate& observer,
                              const GeographicCoordinate& site) noexcept
    -> std::expected<LookAngle, LookAngleError>;

} // namespace geotracker
