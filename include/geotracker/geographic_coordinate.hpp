#pragma once

#include <expected>
#include <optional>

namespace geotracker {

enum class CoordinateError {
    invalid_latitude,
    invalid_longitude,
    invalid_height
};

// A validated, data-only WGS 84 geographic coordinate supplied by the caller.
// This class does not transform, measure, or establish the accuracy of input data.
class GeographicCoordinate final {
public:
    [[nodiscard]] static auto create(
        double latitude_degrees,
        double longitude_degrees,
        std::optional<double> ellipsoidal_height_meters = std::nullopt) noexcept
        -> std::expected<GeographicCoordinate, CoordinateError>;

    [[nodiscard]] auto latitude_degrees() const noexcept -> double;
    [[nodiscard]] auto longitude_degrees() const noexcept -> double;
    [[nodiscard]] auto ellipsoidal_height_meters() const noexcept -> std::optional<double>;

    // Exact stored-value equality, not geographic equivalence or tolerance.
    friend auto operator==(const GeographicCoordinate&, const GeographicCoordinate&) noexcept
        -> bool = default;

private:
    GeographicCoordinate(double latitude_degrees,
                         double longitude_degrees,
                         std::optional<double> ellipsoidal_height_meters) noexcept;

    double latitude_degrees_;
    double longitude_degrees_;
    std::optional<double> ellipsoidal_height_meters_;
};

} // namespace geotracker
