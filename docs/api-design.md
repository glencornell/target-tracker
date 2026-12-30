# Portable library API and coding conventions

Work packages [#4](https://github.com/glencornell/target-tracker/issues/4), [#5](https://github.com/glencornell/target-tracker/issues/5), and [#6](https://github.com/glencornell/target-tracker/issues/6). See [legacy scope and provenance](legacy-scope-provenance.md).

## Boundary and scope

The portable C++23 library is a data-only foundation for passive civilian/offline geographic records. CMake target: `geotracker::geotracker`. Public headers are under `include/geotracker/`; implementation is under `src/`. Tests consume the target rather than compiling the library's sources again. Application I/O (including the separate offline validator and archive inspector) and hardware/framework concerns are outside the library.

The first public value is `geotracker::GeographicCoordinate`: a validated WGS 84 geographic record supplied by the caller. No coordinate transformation, numerical geospatial algorithm, target tracking, device integration or control functionality is implemented. Input range validation does not establish measurement accuracy, reference-frame provenance or physical suitability. Data-contract assurance is recorded in #8; future civilian offline numerical functionality and the two CLI workflows are tracked in [#17](https://github.com/glencornell/target-tracker/issues/17) with a separate independent review gate.

Phase F [#19](https://github.com/glencornell/target-tracker/issues/19)–[#21](https://github.com/glencornell/target-tracker/issues/21) plans a separate passive civilian GPS reporting utility, independent of Phase E's offline numerical functionality. Its reporting and data-quality contracts must be reviewed before implementation; no live relative-angle output, extrapolation, fusion or control is included.

## Public value contract

| Aspect | Contract |
|---|---|
| Datum | Caller supplies WGS 84 values; the library performs no reference-frame conversion or datum verification. |
| Latitude | Finite decimal degrees, inclusive range -90 to +90. |
| Longitude | Finite decimal degrees, inclusive range -180 to +180. No normalization. |
| Height | Optional finite ellipsoidal height in meters; absent is not zero. No assumption about sea-level altitude. |
| Construction | `create()` returns `std::expected<GeographicCoordinate, CoordinateError>`; failure identifies invalid latitude, longitude or height, in that precedence order. No default or public unchecked constructor. |
| Access | Read-only scalar/optional values returned by value. No mutable references to representation. Require a new validated value to change fields. |
| Equality | Exact stored-value equality; signed zero compares equal, absent height differs from zero, opposite longitude endpoints remain distinct representations. Not approximate or geographic-equivalence comparison. |
| Copy/move/assignment | Ordinary independent value semantics; no external lifetime dependencies. |
| Threading | No global state, I/O, callbacks or internally managed threads; ordinary C++ rules apply to simultaneous access and mutation of the same object. |

## Coding conventions

- C++23; primary namespace `geotracker`, no compatibility aliases. Public headers are self-contained.
- PascalCase types, snake_case functions and variables, trailing return types for functions (constructors/destructors excepted).
- Prefer Rule of Zero and automatic storage; use owning RAII objects only when needed. Borrowed references, if later required, must have explicit lifetime contracts; no ambiguous ownership.
- Use const-correct interfaces, scoped enums, appropriate `[[nodiscard]]`, `std::expected` for fallible value construction and `std::optional` for genuinely absent data. Do not mix failure with a plausible-looking default.
- No framework-shaped hierarchy, manual tagged union, event runtime, or heavyweight dependency by default. Use private representation and narrowly scoped functions.
- State units, validity, absence, lifetime and equality semantics in the public contract. Add tests for invariants and rejected input. CI warnings and sanitizers apply to project-owned code; tests must be effective in release builds.
- For a new library dependency, follow the updated dependency intake in the modernization plan: prefer pinned vendored CPM.cmake, or use reviewed direct vendoring.

## Legacy dispositions

- `GeoPoint` / `LookAngle`: retired as legacy implementation, including their unsafe initialization paths, inconsistent comparison and numerical code of uncertain provenance. No compatibility shim and no inherited calculation implementation. The new geographic record is not a replacement for their numerical operations.
- `GeoEntity` / `GeoObserver`, rotation source, log source and old tracker application: retired from the supported target graph. There is no observer/target object graph, union discriminator, mutable callback argument, borrowed sensor pointer or manual callback deletion path in the new API. Legacy source was removed from the v2 working tree in Phase C; the historical baseline and attributions remain accessible.
- New tests include standalone consumer-header compilation, construction and rejection contracts, exact equality, copy/move/assignment and ordinary independent value lifetime. They link the real library. The toolchain probe remains separately labeled. The offline validator and archive inspector share an application-only parser and have separate process-level integration tests; see [data assurance](data-assurance.md).

This design deliberately avoids adding capabilities merely to match the historical API. Any subsequently retained offline operation requires independently established scope, provenance and correctness evidence.
