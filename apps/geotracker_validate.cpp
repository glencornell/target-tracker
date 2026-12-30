#include "record_parser.hpp"

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <system_error>

namespace {

using geotracker::offline::parse_record;

constexpr std::string_view usage = "Usage: geotracker-validate [FILE|-]\n"
                                   "Validate local geographic records; read stdin if FILE is omitted.\n";

auto validate(std::istream& input, std::ostream& output, std::ostream& errors) -> int
{
    std::string line;
    std::size_t count{0};
    for (;;) {
        const auto status = geotracker::offline::read_record(input, line);
        if (status == geotracker::offline::ReadStatus::end) {
            break;
        }
        if (status == geotracker::offline::ReadStatus::input_error) {
            errors << "error: input read failed\n";
            return 1;
        }
        if (status == geotracker::offline::ReadStatus::too_long) {
            errors << "error: line " << count + 1 << ": record exceeds "
                   << geotracker::offline::max_record_bytes << " bytes\n";
            return 1;
        }
        const auto record = parse_record(line);
        if (!record) {
            errors << "error: line " << count + 1 << ": " << record.error() << '\n';
            return 1;
        }
        ++count;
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
