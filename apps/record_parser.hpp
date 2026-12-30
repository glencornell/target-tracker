#pragma once

#include <geotracker/geographic_coordinate.hpp>

#include <expected>
#include <string_view>

namespace geotracker::offline {

// Internal application-only parser; the validated value contract lives in the library.
[[nodiscard]] auto parse_record(std::string_view record)
    -> std::expected<GeographicCoordinate, std::string_view>;

} // namespace geotracker::offline
