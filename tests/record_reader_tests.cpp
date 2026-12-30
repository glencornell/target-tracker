#include "../apps/record_parser.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

namespace {

using geotracker::offline::ReadStatus;
using geotracker::offline::read_record;

auto check(bool condition, std::string_view message) -> bool
{
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
    }
    return condition;
}

} // namespace

auto main() -> int
{
    bool passed{true};
    std::string record;

    std::istringstream lines{"\n0,0\r\n1,1"};
    passed &= check(read_record(lines, record) == ReadStatus::record && record.empty(),
                    "blank line is a record, not EOF");
    passed &= check(read_record(lines, record) == ReadStatus::record && record == "0,0\r",
                    "CR is retained for the parser");
    passed &= check(read_record(lines, record) == ReadStatus::record && record == "1,1",
                    "final record need not end in LF");
    passed &= check(read_record(lines, record) == ReadStatus::end && record.empty(),
                    "EOF after final record");

    std::istringstream empty;
    passed &= check(read_record(empty, record) == ReadStatus::end && record.empty(),
                    "empty input ends immediately");

    const std::string limit(geotracker::offline::max_record_bytes, ' ');
    std::istringstream maximum{limit + '\n'};
    passed &= check(read_record(maximum, record) == ReadStatus::record &&
                    record.size() == geotracker::offline::max_record_bytes,
                    "maximum-length record is accepted");
    std::istringstream oversize{limit + ' '};
    passed &= check(read_record(oversize, record) == ReadStatus::too_long &&
                    record.size() == geotracker::offline::max_record_bytes,
                    "oversized record does not expand retained record");

    std::istringstream failing{"0,0"};
    failing.setstate(std::ios::failbit);
    passed &= check(read_record(failing, record) == ReadStatus::input_error,
                    "stream failure without EOF is an input error");
    std::istringstream bad;
    bad.setstate(std::ios::badbit | std::ios::eofbit);
    passed &= check(read_record(bad, record) == ReadStatus::input_error,
                    "badbit takes precedence over EOF");

    return passed ? 0 : 1;
}
