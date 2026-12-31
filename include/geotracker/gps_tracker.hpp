#pragma once

#include <geotracker/look_angle.hpp>

#include <chrono>
#include <cstdint>
#include <optional>

namespace geotracker {

enum class GpsSource { observer, target };
using GpsTime = std::chrono::sys_time<std::chrono::milliseconds>;

struct GpsReport {
    GpsSource source;
    GpsTime measured;
    std::optional<GeographicCoordinate> position; // nullopt explicitly withdraws a fix
    std::optional<double> accuracy_meters{};
};

enum class GpsStatus {
    ready, waiting, no_fix, stale, out_of_order, invalid, future, coincident, transform_failed
};

struct GpsUpdate {
    GpsStatus status;
    std::optional<LookAngle> angle{};
    std::optional<GpsTime> observer_time{};
    std::optional<GpsTime> target_time{};
};

// One ordered input stream per instance. Callers serialize updates and supply UTC.
class GpsTracker final {
public:
    explicit GpsTracker(std::chrono::milliseconds max_age = std::chrono::seconds{5}) noexcept
        : max_age_{max_age} {}

    [[nodiscard]] auto update(const GpsReport& report, GpsTime now) noexcept -> GpsUpdate;
    [[nodiscard]] auto latest(GpsSource source) const noexcept -> std::optional<GpsReport>
    {
        if (source != GpsSource::observer && source != GpsSource::target) {
            return {};
        }
        return source == GpsSource::observer ? observer_ : target_;
    }

private:
    std::chrono::milliseconds max_age_;
    std::optional<GpsReport> observer_;
    std::optional<GpsReport> target_;
};

} // namespace geotracker
