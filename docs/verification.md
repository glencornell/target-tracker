# Verification

| Area | Evidence |
| --- | --- |
| Coordinates | [Value-contract tests](../tests/geographic_coordinate_tests.cpp), including boundaries, rejection and equality |
| Fixed-site geometry | [Reference tests](../tests/look_angle_tests.cpp) and [independent reference script](../tests/reference.py) |
| GPS reports | [Contract tests](../tests/gps_tracker_tests.cpp) and [CLI tests](../tests/live_cli.sh) |
| Text records and utilities | [Reader tests](../tests/record_reader_tests.cpp), [validator tests](../tests/validate_cli.cmake), [archive tests](../tests/archive_cli.cmake) |
| Public interfaces and package | [Header check](../tests/public_header_check.cpp), [installed consumer](../tests/consumer/), [CI](../.github/workflows/ci.yml) |

Reference regeneration requires Python and mpmath 1.3.0; ordinary C++ tests do not. The reference script evaluates independent WGS 84 calculations. Review evidence is retained in [PR #30](https://github.com/glencornell/target-tracker/pull/30), [PR #31](https://github.com/glencornell/target-tracker/pull/31) and the [numerical review record](https://github.com/glencornell/target-tracker/blob/d115ff2900e3775b22ba84ec23295e9dcfb0127c/docs/phase-e-review-packet.md).

Synthetic tests, independent software review and coverage establish neither field accuracy nor professional certification.
