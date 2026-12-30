#include <geotracker/geographic_coordinate.hpp>

#include <cmath>
#include <cstddef>
#include <expected>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <locale>
#include <optional>
#include <sstream>
#include <string>
#include <string_view>
#include <system_error>

namespace {

using geotracker::CoordinateError;
using geotracker::GeographicCoordinate;

constexpr std::string_view usage = "Usage: geotracker-validate [FILE|-]\n"
                                   "Validate local geographic records; read stdin if FILE is omitted.\n";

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
    return value;
}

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

auto validate(std::istream& input, std::ostream& output, std::ostream& errors) -> int
{
    std::string line;
    std::size_t count{0};
    while (std::getline(input, line)) {
        const auto record = parse_record(line);
        if (!record) {
            errors << "error: line " << count + 1 << ": " << record.error() << '\n';
            return 1;
        }
        ++count;
    }

    if (input.bad() || !input.eof()) {
        errors << "error: input read failed\n";
        return 1;
    }
    if (count == 0) {
        errors << "error: no records\n";
        return 1;
    }

    output << "Validated " << count << " record(s).\n";
    output.flush();
    if (!output) {
        errors << "error: output write failed\n";
        return 1;
    }
    return 0;
}

} // namespace

auto main(int argc, char* argv[]) -> int
{
    if (argc > 2) {
        std::cerr << usage;
        return 2;
    }

    const auto argument = argc == 2 ? std::string_view{argv[1]} : std::string_view{"-"};
    if (argument == "--help") {
        std::cout << usage;
        std::cout.flush();
        if (!std::cout) {
            std::cerr << "error: output write failed\n";
            return 1;
        }
        return 0;
    }
    if (argument == "-") {
        return validate(std::cin, std::cout, std::cerr);
    }
    if (argument.empty() || argument.starts_with('-')) {
        std::cerr << usage;
        return 2;
    }

    const std::filesystem::path path{argument};
    std::error_code file_status;
    if (!std::filesystem::is_regular_file(path, file_status) || file_status) {
        std::cerr << "error: cannot open input file\n";
        return 1;
    }

    std::ifstream file{path};
    if (!file) {
        std::cerr << "error: cannot open input file\n";
        return 1;
    }
    return validate(file, std::cout, std::cerr);
}
