#include "record_parser.hpp"
#include <geotracker/look_angle.hpp>

#include <iomanip>
#include <iostream>
#include <limits>
#include <string_view>

static auto output_status() -> int
{
    if (std::cout << std::flush) {
        return 0;
    }
    std::cerr << "error: output write failed\n";
    return 1;
}

auto main(int argc, char** argv) -> int
{
    constexpr auto usage = "Usage: look-angle-calculator LAT,LON,HEIGHT LAT,LON,HEIGHT\n"
                           "Observer then site, degrees and WGS 84 ellipsoidal meters.\n";
    if (argc == 2 && std::string_view{argv[1]} == "--help") {
        std::cout << usage;
        return output_status();
    }
    if (argc != 3) {
        std::cerr << usage;
        return 2;
    }
    if (std::string_view{argv[1]}.size() > geotracker::offline::max_record_bytes ||
        std::string_view{argv[2]}.size() > geotracker::offline::max_record_bytes) {
        std::cerr << "error: record exceeds 4096 bytes\n";
        return 1;
    }
    const auto observer = geotracker::offline::parse_record(argv[1]);
    const auto site = geotracker::offline::parse_record(argv[2]);
    if (!observer || !site) {
        std::cerr << (!observer ? "observer: " : "site: ")
                  << (!observer ? observer.error() : site.error()) << '\n';
        return 1;
    }
    const auto result = geotracker::look_angle(*observer, *site);
    if (!result) {
        using enum geotracker::LookAngleError;
        switch (result.error()) {
        case missing_height: std::cerr << "Both heights are required\n"; break;
        case unsupported_height: std::cerr << "Height outside [-12000,100000] m\n"; break;
        case coincident: std::cerr << "Sites coincide within 1 micrometer\n"; break;
        case transform_failed: std::cerr << "PROJ conversion failed\n"; break;
        }
        return 1;
    }
    std::cout << std::setprecision(std::numeric_limits<double>::max_digits10)
              << "azimuth_deg=";
    if (result->azimuth_degrees) {
        std::cout << *result->azimuth_degrees;
    } else {
        std::cout << "undefined";
    }
    std::cout << "\nelevation_deg=" << result->elevation_degrees
              << "\nslant_range_m=" << result->slant_range_meters << '\n';
    return output_status();
}
