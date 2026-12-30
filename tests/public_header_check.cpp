// Standalone public-header consumer: compile through the public target's usage requirements.
#include <geotracker/geographic_coordinate.hpp>

#include <concepts>
#include <type_traits>
#include <utility>

namespace {

using geotracker::CoordinateError;
using geotracker::GeographicCoordinate;

static_assert(!std::default_initializable<GeographicCoordinate>);
static_assert(!std::is_constructible_v<GeographicCoordinate, double, double, std::optional<double>>);
static_assert(std::copyable<GeographicCoordinate>);
static_assert(std::equality_comparable<GeographicCoordinate>);
static_assert(std::is_nothrow_copy_constructible_v<GeographicCoordinate>);
static_assert(std::is_nothrow_move_constructible_v<GeographicCoordinate>);
static_assert(std::is_trivially_destructible_v<GeographicCoordinate>);

static_assert(std::same_as<
    decltype(GeographicCoordinate::create(0.0, 0.0)),
    std::expected<GeographicCoordinate, CoordinateError>>);
static_assert(std::same_as<
    decltype(std::declval<const GeographicCoordinate&>().latitude_degrees()), double>);
static_assert(std::same_as<
    decltype(std::declval<const GeographicCoordinate&>().longitude_degrees()), double>);
static_assert(std::same_as<
    decltype(std::declval<const GeographicCoordinate&>().ellipsoidal_height_meters()),
    std::optional<double>>);

} // namespace
