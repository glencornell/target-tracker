# Phase E numerical review

[Issue #17](https://github.com/glencornell/target-tracker/issues/17) covers the [offline fixed-site calculator](look-angle.md) and separate [archive inspector](archive-inspector.md). The maintainer confirmed civilian use. The numerical scope is the geometric straight chord between two explicit WGS 84 sites with supplied ellipsoidal heights. No platform motion, tracking, control, terrain or propagation model is included.

## Evidence and method

A separate AI reviewer generated the [reference calculations](../tests/reference.py) independently before examining the production source. The script evaluates the WGS 84 ellipsoid directly at 80 decimal digits with mpmath 1.3.0, projects the chord onto an orthonormal local basis and checks agreement between the Cartesian and local vector lengths. It calls neither PROJ nor the retired implementation. Run `python3 tests/reference.py` to regenerate the constants. The normal [C++ tests](../tests/look_angle_tests.cpp) use checked-in values and need no Python installation.

The first input pair comes from the [PROJ topocentric worked example](https://proj.org/en/stable/operations/conversions/topocentric.html). Only the published input values are used. The oracle evaluates WGS 84 explicitly, independent of the example's default ellipsoid. The other three pairs are synthetic, chosen to cover the antimeridian, southern hemisphere and near-polar geometry. All expected values were calculated for this project. No legacy survey logs or third-party output tables were imported.

| Case | Azimuth (°) | Elevation (°) | Slant range (m) |
|---|---:|---:|---:|
| Mid-latitude | 235.760962396039 | −1.057441258882 | 228676.249559830 |
| Antimeridian | 89.999826351822 | 2.610120022635 | 219.507145095574 |
| Southern hemisphere | 121.201451713477 | −0.363476941087 | 21449.09909507776 |
| Near pole | 45.000000436332 | −0.007071067794 | 1579.59139909775 |

The reviewer agreed the test limits before comparison. For these four cases require absolute errors at most 10⁻⁷ degrees per angle (circular difference for azimuth) and 10⁻⁵ m for range. These bounds allow double-precision subtraction and rounding of Earth-scale coordinates while detecting axis, sign, unit and datum mistakes. Analytic quarter-equator checks and vertical, coincident, wrapped-longitude, antipodal, exact-pole, missing-height and height-domain tests exercise separate contracts. Numerical tolerances for well-conditioned fixtures do not bound physical errors, nearly singular observations or all possible inputs.

## Review outcome

The delegated reviewer checked the implementation, reference values, error comparisons and CI evidence on [PR #30](https://github.com/glencornell/target-tracker/pull/30). The [initial matrix](https://github.com/glencornell/target-tracker/actions/runs/52886276955) passed with the Ubuntu PROJ 9.4 package. No discrepancy exceeded the agreed limits. The reviewer requested explicit diagnostics for failed output writes. Both help and normal output now have regression tests for that path. This is independent software and numerical cross-checking by an AI agent. No professional certification or field accuracy is claimed.

The earlier archive review and coverage dispositions are in the [plan](modernization-plan.md#phase-e-software-peer-review-burn-down). See [dependency provenance](proj.md) for version choices and [release readiness](release-readiness.md) for remaining work.
