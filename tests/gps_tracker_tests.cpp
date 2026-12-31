#include <geotracker/gps_tracker.hpp>

#include <chrono>
#include <cmath>
#include <iostream>
#include <limits>

#define CHECK(expr) do { if (!(expr)) { std::cerr << "failed at " << __LINE__ << '\n'; return 1; } } while (false)

auto main() -> int
{
    using namespace geotracker;
    using namespace std::chrono_literals;
    using enum GpsSource;
    using enum GpsStatus;
    const GpsTime t{10s};
    const auto a = GeographicCoordinate::create(0, 0, 0).value();
    const auto b = GeographicCoordinate::create(0, 60, 0).value();
    const auto c = GeographicCoordinate::create(0, 0, 10).value();
    const auto high = GeographicCoordinate::create(0, 0, 20).value();
    GpsTracker tracker;
    CHECK(!tracker.latest(target));
    CHECK(tracker.update({target, t, c}, t).status == waiting);
    const auto up = tracker.update({observer, t, a, 0.0}, t);
    CHECK(up.status == ready && up.angle && !up.angle->azimuth_degrees);
    CHECK(up.angle->elevation_degrees == 90 && up.angle->slant_range_meters == 10);
    CHECK(tracker.latest(observer)->accuracy_meters == 0 && !tracker.latest(target)->accuracy_meters);
    for (int i = 0; i < 2; ++i) {
        const auto down = tracker.update({observer, t, high}, t);
        CHECK(down.angle && down.angle->elevation_degrees == -90);
        CHECK(down.angle->slant_range_meters == 10);
    }
    CHECK(tracker.update({observer, t, c}, t).status == coincident);
    CHECK(tracker.update({observer, t, a}, t).angle);
    // 60 degrees on the equator forms an equilateral triangle with Earth's centre.
    const auto east = tracker.update({target, t + 1s, b}, t + 5s);
    CHECK(east.angle && east.angle->azimuth_degrees == 90);
    CHECK(std::abs(east.angle->elevation_degrees + 30) < 1e-9);
    CHECK(std::abs(east.angle->slant_range_meters - 6378137) < 1e-6);
    CHECK(east.observer_time == t && east.target_time == t + 1s);
    const auto old = tracker.update({target, t + 2s, b}, t + 5001ms);
    CHECK(old.status == stale && !old.angle);
    CHECK(tracker.update({observer, t + 1s, a}, t + 5s).angle);
    CHECK(tracker.update({target, t, {}}, t + 5s).status == out_of_order);
    CHECK(tracker.update({target, t + 10s, {}}, t + 5s).status == future);
    CHECK(tracker.latest(target)->position == b);
    CHECK(tracker.update({target, t + 3s, {}}, t + 5s).status == no_fix);
    CHECK(tracker.update({target, t + 2s, c}, t + 5s).status == out_of_order);
    CHECK(tracker.update({observer, t + 4s, a}, t + 5s).status == no_fix);
    CHECK(tracker.update({target, t + 5s, c}, t + 5s).angle);
    CHECK(tracker.update({observer, t + 4s, a}, t + 4s).status == stale);
    const auto now = t + 6s;
    CHECK(tracker.update({observer, now, a, -1}, now).status == invalid);
    CHECK(tracker.update({observer, now, {}, 1}, now).status == invalid);
    CHECK(tracker.update({observer, now, a, std::numeric_limits<double>::infinity()}, now).status == invalid);
    for (const auto h : {std::optional<double>{}, std::optional{-12001.0}, std::optional{100001.0}}) {
        CHECK(tracker.update({observer, now, GeographicCoordinate::create(0, 0, h).value()}, now).status == invalid);
    }
    CHECK(tracker.latest(observer)->measured == t + 4s);
    CHECK(GpsTracker{-1ms}.update({observer, now, a}, now).status == invalid);
    CHECK(tracker.update({observer, GpsTime{-1ms}, a}, now).status == invalid);
    CHECK(tracker.update({observer, GpsTime::max(), a}, GpsTime::max()).status == stale);
    return 0;
}
