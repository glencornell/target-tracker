#include <geotracker/look_angle.hpp>

#include <proj.h>

#include <cmath>
#include <memory>
#include <numbers>

namespace geotracker {

auto look_angle(const GeographicCoordinate& observer, const GeographicCoordinate& site) noexcept
    -> std::expected<LookAngle, LookAngleError>
{
    const auto h0 = observer.ellipsoidal_height_meters();
    const auto h1 = site.ellipsoidal_height_meters();
    if (!h0 || !h1) {
        return std::unexpected{LookAngleError::missing_height};
    }
    if (*h0 < -12000 || *h0 > 100000 || *h1 < -12000 || *h1 > 100000) {
        return std::unexpected{LookAngleError::unsupported_height};
    }

    // Along one ellipsoid normal the signed height difference is exact
    // geometry. Subtracting two Earth-centred positions loses precision here.
    constexpr double resolution = 1e-6;
    const auto latitude = observer.latitude_degrees();
    const auto longitude = observer.longitude_degrees();
    if (latitude == site.latitude_degrees() &&
        (longitude == site.longitude_degrees() || std::abs(latitude) == 90.0 ||
         (std::abs(longitude) == 180.0 && std::abs(site.longitude_degrees()) == 180.0))) {
        const double delta = *h1 - *h0;
        if (std::abs(delta) <= resolution) {
            return std::unexpected{LookAngleError::coincident};
        }
        return LookAngle{std::nullopt, std::copysign(90.0, delta), std::abs(delta)};
    }

    // No shared state, grid downloads, CRS database selection or axis guessing.
    using Context = std::unique_ptr<PJ_CONTEXT, decltype(&proj_context_destroy)>;
    using Operation = std::unique_ptr<PJ, decltype(&proj_destroy)>;
    Context context{proj_context_create(), proj_context_destroy};
    if (!context) {
        return std::unexpected{LookAngleError::transform_failed};
    }
    proj_context_set_enable_network(context.get(), 0);
    proj_log_level(context.get(), PJ_LOG_NONE);
    Operation cart{proj_create(context.get(), "+proj=cart +ellps=WGS84"), proj_destroy};
    if (!cart) {
        return std::unexpected{LookAngleError::transform_failed};
    }

    constexpr double rad = std::numbers::pi / 180.0;
    const auto convert = [&](const GeographicCoordinate& point, double height) {
        return proj_trans(cart.get(), PJ_FWD,
                          proj_coord(point.longitude_degrees() * rad,
                                     point.latitude_degrees() * rad, height, 0));
    };
    const auto a = convert(observer, *h0);
    const auto b = convert(site, *h1);
    const double x = b.xyz.x - a.xyz.x;
    const double y = b.xyz.y - a.xyz.y;
    const double z = b.xyz.z - a.xyz.z;
    const double range = std::hypot(x, y, z);
    if (proj_errno(cart.get()) || !std::isfinite(range)) {
        return std::unexpected{LookAngleError::transform_failed};
    }

    // Suppress directions dominated by Earth-centred subtraction roundoff.
    if (range <= resolution) {
        return std::unexpected{LookAngleError::coincident};
    }
    const double lon = observer.longitude_degrees() * rad;
    const double lat = observer.latitude_degrees() * rad;
    const double radial = std::cos(lon) * x + std::sin(lon) * y;
    const double east = -std::sin(lon) * x + std::cos(lon) * y;
    const double north = -std::sin(lat) * radial + std::cos(lat) * z;
    const double up = std::cos(lat) * radial + std::sin(lat) * z;
    const double horizontal = std::hypot(east, north);
    std::optional<double> azimuth;
    if (horizontal > resolution && std::abs(observer.latitude_degrees()) < 90.0) {
        double angle = std::atan2(east, north) / rad;
        if (angle < 0) {
            angle += 360.0;
        }
        azimuth = angle >= 360.0 || angle == 0 ? 0.0 : angle;
    }
    return LookAngle{azimuth, std::atan2(up, horizontal) / rad, range};
}

} // namespace geotracker
