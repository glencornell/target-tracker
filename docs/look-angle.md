# Fixed-site look angles

`geotracker::look_angle` ([header](../include/geotracker/look_angle.hpp)) returns `std::expected<LookAngle, LookAngleError>` for two WGS 84 sites with ellipsoidal heights. The result describes azimuth, elevation and slant range.

- Both heights are required and must be within −12,000 to 100,000 m inclusive.
- `azimuth_degrees`: clockwise from geodetic north, in [0, 360). Absent at observer poles or for horizontal separation of at most 1 µm.
- `elevation_degrees`: −90° through +90° relative to the local tangent plane.
- `slant_range_meters`: straight-line distance.
- Errors: `missing_height`, `unsupported_height`, `coincident` (range at most 1 µm) and `transform_failed`.

The result describes geometry, not visibility, terrain, atmospheric effects, platform orientation or measurement accuracy. Near-degenerate observations may be ill-conditioned. See [verification](verification.md).

## Command-line tool

`look-angle-calculator` accepts two records using the [record format](offline-validator.md#record-format), in observer-first order, with height required for both. Output reports azimuth (or undefined), elevation and slant range. Exit 0 indicates success or help, 1 an input/computation/output failure, and 2 incorrect usage.
