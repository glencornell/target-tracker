#include "live.hpp"
#include "record_parser.hpp"

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <system_error>

namespace {

constexpr std::string_view usage =
    "Usage: target-tracker FILE\n"
    "Inspect an archived geographic record file; report aggregate data quality only.\n       target-tracker --live [--max-age-ms N] [--show-positions]\n";

struct ArchiveSummary final {
    std::size_t records{};
    std::size_t invalid{};
    std::size_t height_present{};
    std::size_t height_absent{};
};

auto inspect(std::istream& input, std::ostream& output, std::ostream& errors) -> int
{
    ArchiveSummary summary;
    std::string line;
    std::size_t first_invalid{};
    std::string first_error;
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
            errors << "error: line " << summary.records + 1 << ": record exceeds "
                   << geotracker::offline::max_record_bytes << " bytes\n";
            return 1;
        }
        ++summary.records;
        const auto record = geotracker::offline::parse_record(line);
        if (!record) {
            ++summary.invalid;
            if (first_invalid == 0) {
                first_invalid = summary.records;
                first_error = record.error();
            }
        } else if (record->ellipsoidal_height_meters().has_value()) {
            ++summary.height_present;
        } else {
            ++summary.height_absent;
        }
    }

    if (summary.records == 0) {
        errors << "error: no records\n";
        return 1;
    }

    output << "Records: " << summary.records
           << "\nValid: " << summary.records - summary.invalid
           << "\nInvalid: " << summary.invalid
           << "\nHeight present: " << summary.height_present
           << "\nHeight absent: " << summary.height_absent << '\n';
    output.flush();
    if (!output) {
        errors << "error: output write failed\n";
        return 1;
    }

    if (summary.invalid != 0) {
        errors << "error: first invalid record at line " << first_invalid
               << ": " << first_error << '\n';
        return 1;
    }
    return 0;
}

} // namespace

auto main(int argc, char* argv[]) -> int
{
    if (argc >= 2 && std::string_view{argv[1]} == "--live") {
        return run_live(argc, argv);
    }
    if (argc != 2) {
        std::cerr << usage;
        return 2;
    }

    const std::string_view argument{argv[1]};
    if (argument == "--help") {
        std::cout << usage;
        std::cout.flush();
        if (!std::cout) {
            std::cerr << "error: output write failed\n";
            return 1;
        }
        return 0;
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
    return inspect(file, std::cout, std::cerr);
}
