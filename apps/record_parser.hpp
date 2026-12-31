#pragma once

#include <geotracker/geographic_coordinate.hpp>

#include <cstddef>
#include <expected>
#include <iosfwd>
#include <optional>
#include <string>
#include <string_view>

namespace geotracker::offline {

// Bound application record storage before attempting numeric parsing.
inline constexpr std::size_t max_record_bytes{4096};

enum class ReadStatus {
    record,
    end,
    input_error,
    too_long
};

// A record is at most max_record_bytes bytes excluding LF; a CR counts.
[[nodiscard]] auto read_record(std::istream& input, std::string& record) -> ReadStatus;

[[nodiscard]] auto parse_decimal(std::string_view field) -> std::optional<double>;

// Internal application-only parser; the validated value contract lives in the library.
[[nodiscard]] auto parse_record(std::string_view record)
    -> std::expected<GeographicCoordinate, std::string_view>;

} // namespace geotracker::offline
