#include <geotracker/look_angle.hpp>

#include <cmath>
#include <cstdlib>
#include <iostream>

using geotracker::GeographicCoordinate;
using geotracker::LookAngleError;
using geotracker::look_angle;

static auto point(double lat, double lon, double h) -> GeographicCoordinate
{
    return GeographicCoordinate::create(lat, lon, h).value();
}

static void check(bool ok, int line)
{
    if (!ok) {
        std::cerr << "Look-angle check failed at line " << line << '\n';
        std::exit(1);
    }
}
#define CHECK(expr) check((expr), __LINE__)

static void reference(GeographicCoordinate a, GeographicCoordinate b,
                      double az, double el, double range)
{
    const auto r = look_angle(a, b);
    CHECK(r && r->azimuth_degrees);
    CHECK(*r->azimuth_degrees >= 0 && *r->azimuth_degrees < 360);
    CHECK(std::abs(std::remainder(*r->azimuth_degrees - az, 360.0)) <= 1e-7);
    CHECK(std::abs(r->elevation_degrees - el) <= 1e-7);
    CHECK(std::abs(r->slant_range_meters - range) <= 1e-5);
}

auto main() -> int
{
    // Independent fixed inputs and outputs from tests/reference.py.
    reference(point(55,5,200), point(53.80939444,2.12955,73),
              235.760962396039, -1.057441258882, 228676.249559830);
    reference(point(10,179.999,10), point(10,-179.999,20),
              89.999826351822, 2.610120022635, 219.507145095574);
    reference(point(-34.5,18.2,150), point(-34.6,18.4,50),
              121.201451713477, -0.363476941087, 21449.09909507776);
    reference(point(89.99,10,0), point(89.99,100,0),
              45.000000436332, -0.007071067794, 1579.59139909775);

    const auto a = point(0,0,0);
    const auto b = point(0,0,100);
    const double chord = std::sqrt(2.0) * 6378137;
    reference(a, point(0,90,0), 90, -45, chord);
    reference(a, point(0,-90,0), 270, -45, chord);
    const auto north = look_angle(a, point(1,0,0)).value();
    CHECK(north.azimuth_degrees == 0);
    const auto up = look_angle(a,b).value();
    CHECK(!up.azimuth_degrees && up.elevation_degrees == 90 && up.slant_range_meters == 100);
    CHECK(look_angle(b,a).value().elevation_degrees == -90);
    CHECK(!look_angle(point(90,10,0),a).value().azimuth_degrees);
    CHECK(!look_angle(a,point(0,180,0)).value().azimuth_degrees);
    CHECK(look_angle(a, point(0,0,1e-6)) == std::unexpected{LookAngleError::coincident});
    CHECK(look_angle(point(35,-180,0), point(35,180,-1e-6)) ==
          std::unexpected{LookAngleError::coincident});
    const double above = std::nextafter(1e-6, 1.0);
    const auto tiny = look_angle(point(45,20,0), point(45,20,above)).value();
    CHECK(tiny.slant_range_meters == above && tiny.elevation_degrees == 90 && !tiny.azimuth_degrees);
    const auto polar = look_angle(point(-90,45,0), point(-90,-30,-above)).value();
    CHECK(!polar.azimuth_degrees && polar.elevation_degrees == -90 && polar.slant_range_meters == above);
    CHECK(look_angle(a,a) == std::unexpected{LookAngleError::coincident});
    CHECK(look_angle(point(0,-180,0),point(0,180,0)) == std::unexpected{LookAngleError::coincident});
    CHECK(look_angle(a,point(0,0,0.0000005)) == std::unexpected{LookAngleError::coincident});
    CHECK(look_angle(a,GeographicCoordinate::create(1,1).value()) ==
          std::unexpected{LookAngleError::missing_height});
    CHECK(look_angle(point(0,0,-12001),a) == std::unexpected{LookAngleError::unsupported_height});
    CHECK(look_angle(a,point(1,0,100001)) == std::unexpected{LookAngleError::unsupported_height});
    CHECK(look_angle(point(0,0,-12000),point(0,0,100000)).value().slant_range_meters == 112000);
}
