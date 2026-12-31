#include <geotracker/geographic_coordinate.hpp>

#include <cmath>

namespace geotracker {

GeographicCoordinate::GeographicCoordinate(
    double latitude_degrees,
    double longitude_degrees,
    std::optional<double> ellipsoidal_height_meters) noexcept
    : latitude_degrees_(latitude_degrees),
      longitude_degrees_(longitude_degrees),
      ellipsoidal_height_meters_(ellipsoidal_height_meters)
{
}

auto GeographicCoordinate::create(
    double latitude_degrees,
    double longitude_degrees,
    std::optional<double> ellipsoidal_height_meters) noexcept
    -> std::expected<GeographicCoordinate, CoordinateError>
{
    if (!std::isfinite(latitude_degrees) ||
        latitude_degrees < -90.0 || latitude_degrees > 90.0) {
        return std::unexpected{CoordinateError::invalid_latitude};
    }

    if (!std::isfinite(longitude_degrees) ||
        longitude_degrees < -180.0 || longitude_degrees > 180.0) {
        return std::unexpected{CoordinateError::invalid_longitude};
    }

    if (ellipsoidal_height_meters && !std::isfinite(*ellipsoidal_height_meters)) {
        return std::unexpected{CoordinateError::invalid_height};
    }

    return GeographicCoordinate{
        latitude_degrees, longitude_degrees, ellipsoidal_height_meters};
}

auto GeographicCoordinate::latitude_degrees() const noexcept -> double
{
    return latitude_degrees_;
}

auto GeographicCoordinate::longitude_degrees() const noexcept -> double
{
    return longitude_degrees_;
}

auto GeographicCoordinate::ellipsoidal_height_meters() const noexcept -> std::optional<double>
{
    return ellipsoidal_height_meters_;
}

} // namespace geotracker
