# Offline look angles

Supply two WGS 84 positions in observer-first order. Each argument uses the [validator grammar](offline-validator.md) with **all three fields required**. Latitude and longitude are degrees, positive north and east. Height is in metres above the WGS 84 ellipsoid. Convert orthometric (mean sea level) heights separately. The supported height interval is −12,000 through 100,000 m, inclusive, chosen to cover terrestrial survey sites without extrapolating to arbitrary finite heights.

```sh
look-angle-calculator 0,0,0 0,0,10
```
```text
azimuth_deg=undefined
elevation_deg=90
slant_range_m=10
```

For a nonvertical example, `look-angle-calculator 10,179.999,10 10,-179.999,20` gives approximately 89.999826° azimuth, 2.610120° elevation and 219.507145 m range. The command prints round-trip precision. The number of digits makes no measurement accuracy guarantee.

Exit 0 indicates a result or help, 2 indicates the wrong argument count, and 1 indicates an invalid record, computation or output failure. Input diagnostics go to stderr. Check the exit code before consuming output.

## C++23

```cpp
#include <geotracker/look_angle.hpp>

auto observer = geotracker::GeographicCoordinate::create(10, 179.999, 10);
auto site = geotracker::GeographicCoordinate::create(10, -179.999, 20);
if (observer && site) {
    auto result = geotracker::look_angle(*observer, *site);
    if (result && result->azimuth_degrees) {
        // Read *result->azimuth_degrees, result->elevation_degrees,
        // and result->slant_range_meters.
    }
}
```

The function returns `std::expected<LookAngle, LookAngleError>`. It uses a private per-call PROJ context with networking disabled. PROJ converts longitude and latitude in radians plus height in metres to Earth-centred Cartesian coordinates using WGS 84. The library projects the straight chord onto the observer's local east, north and ellipsoid-normal axes.

- Azimuth runs clockwise from geodetic north in [0, 360). At either observer pole, or with at most 1 µm of horizontal separation in the tangent plane, the optional azimuth is empty.
- Elevation runs from −90° to 90° relative to the local tangent plane. Range is the three-dimensional chord length in metres. Curvature can give negative elevation for two sites of equal height.
- Missing and unsupported heights produce `missing_height` and `unsupported_height`. Range at or below 1 µm gives `coincident`, including equivalent longitudes at the date line. PROJ initialization or conversion failures produce `transform_failed`.

The 1 µm cutoffs suppress numerically indeterminate directions near Earth-centred subtraction noise. Results can be ill-conditioned near those limits. Input error can dominate at short distances or near vertical. The result describes geometry only. Visibility, terrain, atmospheric refraction, magnetic declination, platform attitude and time alignment are outside this calculation. See the [numerical review](phase-e-review-packet.md).
