# Engineering review dispositions

Baseline: [historical main](https://github.com/glencornell/target-tracker/tree/32d8ba82db9d7ed6db828717fa2484d3424f1d47).
These dispositions apply to the supported data-only implementation, not to historical code in other branches. See [legacy inventory](legacy-scope-provenance.md), [retirement](legacy-retirement.md) and [data assurance](data-assurance.md).

| Finding | Disposition | Evidence |
|---|---|---|
| Uninitialized value fields, inconsistent equality | Retired legacy types; fixed in new contract | Private construction, explicit error, exact equality and boundary/lifetime tests. |
| Manual union/discriminator lifetime, non-owning references, mutable callback arguments | Retired | No manual union, observer hierarchy or callback machinery in the supported API. |
| Allocation, manual deletion and shutdown paths | Retired | No owned device state or application runtime; ordinary RAII and value semantics. |
| Qt/qmake, deployment/version scripts and adapters | Retired | Deleted active legacy sources; no Qt build/link requirements; minimal-container CI. |
| Legacy CLI and log input, error handling, status | Retired; fixed for the new offline validator and non-numerical archive inspector | Process tests assert status, diagnostics and output; decimal whitespace, nonfinite-token portability, and help-output error regressions covered. |
| Inconsistent units and unverified numerical implementation | Retired; future numerical work deferred | Explicit named data fields; no numerical geospatial implementation or accuracy claims. Independent technical review of actual numerical evidence by a reviewer with relevant subject-matter expertise is required before accepting numerical functionality. |
| Recompiled test copies, weak assertions, absent CI | Fixed | Tests link real library; assertions remain effective in Release; self-contained public header compile check. |
| Coverage restricted to library | Fixed | Report retained implementation translation units and branch outcomes separately; exclude test harnesses, probe, headers and standard libraries. |
| Missing install/export and consumer verification | Fixed in Phase D | Install static library, header, executables and CMake config; relocate staging prefix and test standalone consumer. |
| Historical source/data provenance and project license | Release gate | No uncertain-provenance code or logs reused. Maintainer decision and rights confirmation required before distribution. |

The independent data-contract checks are not a numerical certification. The library has no numerical operations, live integrations or hardware control. Unsupported platforms, numerical functionality, and release approval are not implied by a successful build or high coverage.

## Verification

The CI matrix exercises GCC and Clang Debug/Release with warnings as errors, GCC ASan/UBSan and GCC coverage. The process suites include 31 validator and 20 archive inspector cases on Linux, including four output-failure checks using `/dev/full`. The internal reader also has direct checks for EOF, CRLF, size boundaries and stream-error states. Both process suites have a 60-second CTest timeout. Source coverage includes `src/geographic_coordinate.cpp`, `apps/record_parser.cpp`, `apps/geotracker_validate.cpp` and `apps/target_tracker.cpp`; branch execution is informational, not an accuracy metric. Defensive error paths (e.g., a regular file becoming unreadable between status/open checks) may not be exercised deterministically. Tests of explicit data contracts remain required regardless of aggregate coverage.
