# Library API

Public headers are in [include/geotracker](../include/geotracker/), in namespace `geotracker`. Link `geotracker::geotracker`; see [integration](build.md#install-and-use).

| Header | Purpose |
| --- | --- |
| [geographic_coordinate.hpp](../include/geotracker/geographic_coordinate.hpp) | Validated geographic value |
| [look_angle.hpp](../include/geotracker/look_angle.hpp) | [Fixed-site geometry](look-angle.md) |
| [gps_tracker.hpp](../include/geotracker/gps_tracker.hpp) | [GPS report handling](live-gps.md) |

## GeographicCoordinate

`GeographicCoordinate::create(latitude, longitude, height = std::nullopt)` returns `std::expected<GeographicCoordinate, CoordinateError>`.

| Field | Contract |
| --- | --- |
| Latitude | Finite decimal degrees, −90 through +90 inclusive |
| Longitude | Finite decimal degrees, −180 through +180 inclusive |
| Height | Optional finite ellipsoidal height in metres |

Validation returns `invalid_latitude`, `invalid_longitude` or `invalid_height`, in that order. Accessors return values; no unchecked public constructor or field setters are provided.

Equality compares stored values, not geographic equivalence: missing height differs from zero, and −180° and +180° longitude compare unequal.

The caller supplies WGS 84 coordinates ([EPSG:4326](https://epsg.io/4326) or [EPSG:4979](https://epsg.io/4979)). Validation checks represented values, not the datum, measurement accuracy or source provenance. Mean-sea-level altitude is not ellipsoidal height.
