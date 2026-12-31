#include "record_parser.hpp"

#include <cmath>
#include <istream>
#include <locale>
#include <optional>
#include <sstream>
#include <string>

namespace geotracker::offline {
namespace {

[[nodiscard]] auto trim(std::string_view field) noexcept -> std::string_view
{
    constexpr std::string_view whitespace = " \t";
    const auto begin = field.find_first_not_of(whitespace);
    if (begin == std::string_view::npos) {
        return {};
    }
    const auto end = field.find_last_not_of(whitespace);
    return field.substr(begin, end - begin + 1);
}

} // namespace

[[nodiscard]] auto parse_decimal(std::string_view field) -> std::optional<double>
{
    field = trim(field);
    if (field.empty() ||
        field.find_first_not_of("0123456789+-.eE") != std::string_view::npos) {
        return std::nullopt;
    }

    std::istringstream stream{std::string{field}};
    stream.imbue(std::locale::classic());
    double value{};
    if (!(stream >> std::noskipws >> value) || stream.peek() != std::char_traits<char>::eof() ||
        !std::isfinite(value)) {
        return std::nullopt;
    }
    // A nonzero decimal rounded to zero can silently imply perfect accuracy.
    const auto significand = field.substr(0, field.find_first_of("eE"));
    if (value == 0 && significand.find_first_of("123456789") != field.npos) {
        return std::nullopt;
    }
    return value;
}

namespace {
[[nodiscard]] auto error_message(CoordinateError error) noexcept -> std::string_view
{
    switch (error) {
    case CoordinateError::invalid_latitude:
        return "invalid latitude";
    case CoordinateError::invalid_longitude:
        return "invalid longitude";
    case CoordinateError::invalid_height:
        return "invalid ellipsoidal height";
    }
    return "invalid geographic record";
}

} // namespace

auto read_record(std::istream& input, std::string& record) -> ReadStatus
{
    record.clear();
    for (;;) {
        const auto next = input.get();
        if (next == std::char_traits<char>::eof()) {
            if (input.bad() || !input.eof()) {
                return ReadStatus::input_error;
            }
            return record.empty() ? ReadStatus::end : ReadStatus::record;
        }
        if (next == '\n') {
            return ReadStatus::record;
        }
        if (record.size() == max_record_bytes) {
            return ReadStatus::too_long;
        }
        record.push_back(static_cast<char>(next));
    }
}

[[nodiscard]] auto parse_record(std::string_view record)
    -> std::expected<GeographicCoordinate, std::string_view>
{
    if (record.ends_with('\r')) {
        record.remove_suffix(1);
    }
    const auto first = record.find(',');
    if (first == std::string_view::npos) {
        return std::unexpected{"expected two or three comma-separated fields"};
    }
    const auto second = record.find(',', first + 1);
    if (second != std::string_view::npos &&
        record.find(',', second + 1) != std::string_view::npos) {
        return std::unexpected{"expected two or three comma-separated fields"};
    }

    const auto latitude = parse_decimal(record.substr(0, first));
    const auto longitude = parse_decimal(record.substr(
        first + 1,
        second == std::string_view::npos ? std::string_view::npos : second - first - 1));
    if (!latitude) {
        return std::unexpected{"latitude is not a decimal number"};
    }
    if (!longitude) {
        return std::unexpected{"longitude is not a decimal number"};
    }

    std::optional<double> height;
    if (second != std::string_view::npos) {
        height = parse_decimal(record.substr(second + 1));
        if (!height) {
            return std::unexpected{"height is not a decimal number"};
        }
    }

    const auto coordinate = GeographicCoordinate::create(*latitude, *longitude, height);
    if (!coordinate) {
        return std::unexpected{error_message(coordinate.error())};
    }
    return *coordinate;
}

} // namespace geotracker::offline
