#include <geotracker/gps_tracker.hpp>

#include <cmath>

namespace geotracker {

auto GpsTracker::update(const GpsReport& report, GpsTime now) noexcept -> GpsUpdate
{
    using enum GpsSource;
    if ((report.source != observer && report.source != target) ||
        report.measured < GpsTime{} || max_age_.count() < 0 ||
        (report.accuracy_meters && (!report.position ||
         !std::isfinite(*report.accuracy_meters) || *report.accuracy_meters < 0))) {
        return {GpsStatus::invalid};
    }
    if (report.measured > now) {
        return {GpsStatus::future};
    }
    auto& slot = report.source == observer ? observer_ : target_;
    if (slot && report.measured < slot->measured) {
        return {GpsStatus::out_of_order};
    }
    if (report.position) {
        const auto height = report.position->ellipsoidal_height_meters();
        if (!height || *height < -12000 || *height > 100000) {
            return {GpsStatus::invalid};
        }
    }

    slot = report;
    GpsUpdate result{GpsStatus::waiting};
    if (observer_) {
        result.observer_time = observer_->measured;
    }
    if (target_) {
        result.target_time = target_->measured;
    }
    if ((observer_ && !observer_->position) || (target_ && !target_->position)) {
        result.status = GpsStatus::no_fix;
    } else if ((observer_ && (observer_->measured > now || now - observer_->measured > max_age_)) ||
               (target_ && (target_->measured > now || now - target_->measured > max_age_))) {
        result.status = GpsStatus::stale;
    } else if (observer_ && target_) {
        const auto angle = look_angle(*observer_->position, *target_->position);
        if (angle) {
            result.status = GpsStatus::ready;
            result.angle = *angle;
        } else {
            result.status = angle.error() == LookAngleError::coincident
                ? GpsStatus::coincident : GpsStatus::transform_failed;
        }
    }
    return result;
}

} // namespace geotracker
