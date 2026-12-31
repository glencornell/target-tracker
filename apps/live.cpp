#include "live.hpp"
#include "record_parser.hpp"

#include <geotracker/gps_tracker.hpp>

#include <array>
#include <charconv>
#include <chrono>
#include <system_error>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <string_view>

namespace {
using namespace geotracker;
using namespace std::chrono;

auto number(std::string_view token, std::int64_t& value) -> bool
{
    const auto end = token.data() + token.size();
    const auto parsed = std::from_chars(token.data(), end, value);
    return parsed.ec == std::errc{} && parsed.ptr == end && value >= 0;
}

auto take_field(std::string_view& rest) -> std::string_view
{
    const auto comma = rest.find(',');
    const auto token = rest.substr(0, comma);
    rest.remove_prefix(comma == rest.npos ? rest.size() : comma + 1);
    return token;
}

auto parse(std::string_view line) -> std::optional<GpsReport>
{
    if (line.ends_with('\r')) {
        line.remove_suffix(1);
    }
    if (line.find('\r') != line.npos) {
        return {};
    }
    const auto role = take_field(line);
    std::int64_t time{};
    if ((role != "observer" && role != "target") || !number(take_field(line), time)) {
        return {};
    }
    GpsReport report{role == "observer" ? GpsSource::observer : GpsSource::target,
                     GpsTime{milliseconds{time}}, std::nullopt};
    if (line == "nofix") {
        return report;
    }
    auto fields = line;
    take_field(fields);
    take_field(fields);
    const auto comma = fields.find(',');
    if (comma != fields.npos) {
        const auto token = fields.substr(comma + 1);
        report.accuracy_meters = offline::parse_decimal(token);
        if (!report.accuracy_meters || *report.accuracy_meters < 0) {
            return {};
        }
        line.remove_suffix(token.size() + 1);
    }
    const auto point = offline::parse_record(line);
    if (!point || !point->ellipsoidal_height_meters()) {
        return {};
    }
    report.position = *point;
    return report;
}

auto label(GpsStatus status) -> std::string_view
{
    using enum GpsStatus;
    switch (status) {
    case ready: return "ready";
    case waiting: return "waiting";
    case no_fix: return "nofix";
    case stale: return "stale";
    case out_of_order: return "out_of_order";
    case invalid: return "invalid";
    case future: return "future";
    case coincident: return "coincident";
    case transform_failed: return "transform_failed";
    }
    return "invalid";
}

void print_optional(std::optional<double> value, std::string_view absent)
{
    if (value) {
        std::cout << *value;
    } else {
        std::cout << absent;
    }
}

using Arrival = std::optional<steady_clock::time_point>;

void emit(const GpsReport& report, const GpsUpdate& result, Arrival& previous,
          steady_clock::time_point received, bool show)
{
    std::cout << "source=" << (report.source == GpsSource::observer ? "observer" : "target")
              << " time_ms=" << report.measured.time_since_epoch().count()
              << " interval_ms=";
    if (previous) {
        std::cout << duration_cast<milliseconds>(received - *previous).count();
    } else {
        std::cout << "unknown";
    }
    previous = received;
    std::cout << " accuracy_m=";
    print_optional(report.accuracy_meters, "unknown");
    if (show && report.position) {
        std::cout << " position=" << report.position->latitude_degrees() << ','
                  << report.position->longitude_degrees() << ','
                  << *report.position->ellipsoidal_height_meters();
    }
    std::cout << " status=" << label(result.status);
    if (result.observer_time) {
        std::cout << " observer_ms=" << result.observer_time->time_since_epoch().count();
    }
    if (result.target_time) {
        std::cout << " target_ms=" << result.target_time->time_since_epoch().count();
    }
    if (result.angle) {
        std::cout << " azimuth_deg=";
        print_optional(result.angle->azimuth_degrees, "undefined");
        std::cout << " elevation_deg=" << result.angle->elevation_degrees
                  << " slant_range_m=" << result.angle->slant_range_meters;
    }
}
} // namespace

auto run_live(int argc, char** argv) -> int
{
    bool show = false;
    std::int64_t limit = 5000;
    for (int i = 2; i < argc; ++i) {
        const std::string_view option{argv[i]};
        if (option == "--show-positions") {
            show = true;
        } else if (option == "--max-age-ms" && i + 1 < argc && number(argv[i + 1], limit)) {
            ++i;
        } else {
            std::cerr << "Usage: target-tracker --live [--max-age-ms N] [--show-positions]\n";
            return 2;
        }
    }
    GpsTracker tracker{milliseconds{limit}};
    std::array<Arrival, 2> arrivals{};
    std::cout << std::setprecision(std::numeric_limits<double>::max_digits10);
    std::string line;
    bool failed = false;
    for (;;) {
        const auto read = offline::read_record(std::cin, line);
        if (read == offline::ReadStatus::end) {
            return failed ? 1 : 0;
        }
        if (read != offline::ReadStatus::record) {
            std::cerr << "error: input read failed or record exceeds 4096 bytes\n";
            return 1;
        }
        const auto received = steady_clock::now();
        const auto now = time_point_cast<milliseconds>(system_clock::now());
        if (const auto report = parse(line)) {
            const auto result = tracker.update(*report, now);
            emit(*report, result, arrivals[report->source == GpsSource::observer ? 0 : 1],
                 received, show);
            failed = failed || result.status == GpsStatus::invalid ||
                     result.status == GpsStatus::transform_failed;
        } else {
            std::cout << "status=invalid";
            failed = true;
        }
        if (!(std::cout << '\n' << std::flush)) {
            std::cerr << "error: output write failed\n";
            return 1;
        }
    }
}
