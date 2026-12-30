#include <geotracker/geographic_coordinate.hpp>

#include <cmath>
#include <iostream>
#include <limits>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using geotracker::CoordinateError;
using geotracker::GeographicCoordinate;

class TestContext final {
public:
    auto check(bool condition, std::string_view message) -> void
    {
        if (!condition) {
            std::cerr << "FAIL: " << message << '\n';
            ++failures_;
        }
    }

    [[nodiscard]] auto result() const noexcept -> int
    {
        return failures_ == 0 ? 0 : 1;
    }

private:
    int failures_{0};
};

auto expect_error(TestContext& context,
                  const std::expected<GeographicCoordinate, CoordinateError>& result,
                  CoordinateError error,
                  std::string_view message) -> void
{
    context.check(!result.has_value() && result.error() == error, message);
}

auto construction(TestContext& context) -> void
{
    const auto origin = GeographicCoordinate::create(0.0, 0.0);
    const auto boundary_positive = GeographicCoordinate::create(90.0, 180.0, 0.0);
    const auto boundary_negative = GeographicCoordinate::create(-90.0, -180.0, -1.0);
    context.check(origin.has_value(), "zero coordinate accepted");
    context.check(boundary_positive.has_value(), "inclusive positive boundaries accepted");
    context.check(boundary_negative.has_value(), "inclusive negative boundaries accepted");

    if (origin) {
        context.check(origin->latitude_degrees() == 0.0, "latitude stored");
        context.check(origin->longitude_degrees() == 0.0, "longitude stored");
        context.check(!origin->ellipsoidal_height_meters().has_value(), "missing height stays missing");
    }
    if (boundary_positive) {
        context.check(boundary_positive->ellipsoidal_height_meters() == 0.0, "zero height is present");
    }
    if (boundary_negative) {
        context.check(boundary_negative->ellipsoidal_height_meters() == -1.0, "negative height accepted");
    }
}

auto rejection(TestContext& context) -> void
{
    constexpr auto nan = std::numeric_limits<double>::quiet_NaN();
    constexpr auto inf = std::numeric_limits<double>::infinity();

    for (const auto invalid : {91.0, -91.0, nan, inf, -inf}) {
        expect_error(context, GeographicCoordinate::create(invalid, 0.0),
                     CoordinateError::invalid_latitude, "invalid latitude rejected");
    }
    for (const auto invalid : {181.0, -181.0, nan, inf, -inf}) {
        expect_error(context, GeographicCoordinate::create(0.0, invalid),
                     CoordinateError::invalid_longitude, "invalid longitude rejected");
    }
    for (const auto invalid : {nan, inf, -inf}) {
        expect_error(context, GeographicCoordinate::create(0.0, 0.0, invalid),
                     CoordinateError::invalid_height, "invalid height rejected");
    }
    expect_error(context, GeographicCoordinate::create(91.0, 181.0, inf),
                 CoordinateError::invalid_latitude, "error precedence is latitude first");
    expect_error(context, GeographicCoordinate::create(0.0, 181.0, inf),
                 CoordinateError::invalid_longitude, "error precedence is longitude second");
}

// Synthetic checks of the published horizontal data domain (RFC 5870,
// sections 2 and 3.4.2). No numerical geographic outputs are involved.
auto reference_domain(TestContext& context) -> void
{
    constexpr auto inf = std::numeric_limits<double>::infinity();
    context.check(GeographicCoordinate::create(-90.0, -180.0).has_value(),
                  "published lower bounds accepted");
    context.check(GeographicCoordinate::create(90.0, 180.0).has_value(),
                  "published upper bounds accepted");
    expect_error(context, GeographicCoordinate::create(std::nextafter(-90.0, -inf), 0.0),
                 CoordinateError::invalid_latitude, "immediately below lower latitude rejected");
    expect_error(context, GeographicCoordinate::create(std::nextafter(90.0, inf), 0.0),
                 CoordinateError::invalid_latitude, "immediately above upper latitude rejected");
    expect_error(context, GeographicCoordinate::create(0.0, std::nextafter(-180.0, -inf)),
                 CoordinateError::invalid_longitude, "immediately below lower longitude rejected");
    expect_error(context, GeographicCoordinate::create(0.0, std::nextafter(180.0, inf)),
                 CoordinateError::invalid_longitude, "immediately above upper longitude rejected");
    const auto sample = GeographicCoordinate::create(0.25, -0.5, 1.0);
    context.check(sample && sample->latitude_degrees() == 0.25 &&
                      sample->longitude_degrees() == -0.5 &&
                      sample->ellipsoidal_height_meters() == 1.0,
                  "named fields preserve supplied data");
}

auto value_semantics(TestContext& context) -> void
{
    const auto first = GeographicCoordinate::create(0.0, 0.0);
    const auto same = GeographicCoordinate::create(-0.0, -0.0);
    const auto with_height = GeographicCoordinate::create(0.0, 0.0, 0.0);
    const auto other = GeographicCoordinate::create(1.0, 0.0);
    const auto other_longitude = GeographicCoordinate::create(0.0, 1.0);
    const auto west = GeographicCoordinate::create(0.0, -180.0);
    const auto east = GeographicCoordinate::create(0.0, 180.0);

    context.check(first && same && with_height && other && other_longitude && west && east,
                  "equality fixtures construct successfully");
    if (!first || !same || !with_height || !other || !other_longitude || !west || !east) {
        return;
    }

    context.check(*first == *first, "equality is reflexive");
    context.check(*first == *same && *same == *first, "equal stored values compare symmetrically");
    context.check(*first != *with_height, "unavailable height differs from measured zero");
    context.check(*first != *other, "latitude difference is unequal");
    context.check(*first != *other_longitude, "longitude difference is unequal");
    context.check(*west != *east, "stored-value equality does not normalize longitude");

    auto copy = *first;
    context.check(copy == *first, "copy preserves value");
    copy = *other;
    context.check(copy == *other && *first != copy, "assignment does not mutate independent value");

    const auto moved = std::move(copy);
    context.check(moved == *other, "move construction preserves destination value");

    const auto elevated = GeographicCoordinate::create(0.0, 0.0, 1.0);
    context.check(elevated && *elevated != *with_height, "present heights compare by value");
    const auto another = GeographicCoordinate::create(0.0, -0.0);
    context.check(another && *first == *same && *same == *another && *first == *another,
                  "equality is transitive");
    auto assigned = *with_height;
    auto source = *other_longitude;
    assigned = std::move(source);
    context.check(assigned == *other_longitude, "move assignment preserves destination value");
}

auto lifetime(TestContext& context) -> void
{
    std::vector<GeographicCoordinate> owned_values;
    {
        auto temporary = GeographicCoordinate::create(0.0, 0.0, 2.0);
        context.check(temporary.has_value(), "temporary constructs");
        if (!temporary) {
            return;
        }

        owned_values.push_back(*temporary);
        temporary = GeographicCoordinate::create(1.0, 0.0, 3.0);
        context.check(owned_values.front().ellipsoidal_height_meters() == 2.0,
                      "stored value does not borrow temporary state");
    }

    context.check(owned_values.size() == 1, "container retains its own value");
    context.check(owned_values.front().latitude_degrees() == 0.0 &&
                      owned_values.front().ellipsoidal_height_meters() == 2.0,
                  "value remains valid after original object's lifetime");
}

} // namespace

auto main() -> int
{
    TestContext context;
    construction(context);
    rejection(context);
    reference_domain(context);
    value_semantics(context);
    lifetime(context);
    return context.result();
}
