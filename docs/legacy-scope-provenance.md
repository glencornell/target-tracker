# Legacy scope, provenance and dependency inventory

Baseline: [main at 32d8ba8](https://github.com/glencornell/target-tracker/tree/32d8ba82db9d7ed6db828717fa2484d3424f1d47).  
Work package: [#3](https://github.com/glencornell/target-tracker/issues/3).  
Purpose: decide what belongs in the Qt-free civilian/offline modernization before designing an API. This is a source inventory and engineering disposition, not a legal clearance or numerical validation.

**Phase C update:** the legacy files described below have been removed from the active `v2` tree. This inventory remains a historical record; see [retired implementation](legacy-retirement.md) for the removal disposition. The pinned baseline preserves the original files and notices.

## Scope decisions

- Keep the project's passive civilian observation, surveying and offline geospatial analysis intent.
- No old public API or ABI is a compatibility constraint. Do not port classes merely because they already exist.
- Keep portable data/value abstractions and local I/O only if their need is established. Leave device integrations, live hardware-facing behavior, network services and actuation out of the supported scope.
- Current CMake targets contain only the portable data contract and offline utility; none of the legacy sources are included.

## Legacy functionality inventory

| Legacy component | Disposition | Reason / next step |
|---|---|---|
| `GeoPoint` | Reconsider value concept; do not transplant inherited implementation | General civilian/offline data contract may be useful; establish purpose, provenance and independent assurance before accepting numerical behavior (#4, #5, #8). |
| `LookAngle` | Reconsider value concept; do not transplant inherited implementation | Legacy class has unreliable value semantics and uncertain source provenance. Preserve no API contract; independent evidence required for any retained passive civilian use (#4, #5, #8). |
| `GeoEntity`, `GeoObserver` | Retire existing Qt stateful design | The offline scope does not justify carrying forward the mutable QObject, sensor and manually managed state/lifetime machinery. Reconsider only data abstractions required by the approved scope (#4, #6). |
| `RotationReadingSource` | Retire | Qt/platform sensor adapter, not required by the agreed offline scope. |
| `LogFilePositionSource`, `logfile.qrc` | Retire legacy adapters/resources | Qt sample and an application-specific binding. Any approved local-input utility should own its own input handling (#9). |
| `target-tracker` application | Retire legacy application | Framework/platform-dependent event application. No live integration replacement is authorized by this plan. |
| `look-angle-calculator` application | Reconsider as an offline utility; rewrite or retire | Establish a useful civilian use, independent numerical evidence and explicit input/error contracts before carrying a utility forward (#8, #9). |
| `sim-data/log-short.txt`, `sim-data/log-long.txt` | Exclude from new tests and distribution until provenance established; retire if unnecessary | Origin and permissions not documented. Use new synthetic, non-sensitive fixtures where appropriate. |
| Legacy tests | Retire Qt Test implementation; replace | Existing tests are historical evidence, not an independently verified oracle. Future tests link the new library artifact. |
| qmake `.pro/.pri`, legacy deployment and version scripts | Retire after migration | Retained in history for review; CMake is the supported path. |

The dispositions specify migration boundaries, not claims about the original code's rights or quality. #4 will define the public interface, #7 will complete Qt removal, and #11 will remove obsolete files after migration.

## Provenance inventory

No top-level project license was found in the reviewed tree. Do not infer redistribution permission from GitHub visibility or an isolated comment.

| Source / data | Evidence in legacy tree | Disposition |
|---|---|---|
| [GeoPoint.cpp](https://github.com/glencornell/target-tracker/blob/32d8ba82db9d7ed6db828717fa2484d3424f1d47/libgeotracker/GeoPoint.cpp#L1-L52) | Identifies historical PROJ/geocentric code and contains inherited attribution and historical license statements. Exact upstream revision and complete terms not established by this inventory. | Do not transplant or rely on the inherited implementation in the modernization; preserve historical notices pending retirement. |
| [LookAngle.cpp](https://github.com/glencornell/target-tracker/blob/32d8ba82db9d7ed6db828717fa2484d3424f1d47/libgeotracker/LookAngle.cpp#L1-L9) | Identifies an external port source. No explicit license is visible in the adaptation comment. | Do not reuse implementation without confirmed provenance/rights; historical reference only. |
| [RotationReadingSource.hpp](https://github.com/glencornell/target-tracker/blob/32d8ba82db9d7ed6db828717fa2484d3424f1d47/libgeotracker/RotationReadingSource.hpp#L1-L17) and matching implementation | BlackBerry sample attribution and an Apache 2.0 notice in the header. Exact upstream revision and distribution notice set not independently checked. | Retire adapter; retain notice while historical source remains. |
| [LogFilePositionSource.hpp](https://github.com/glencornell/target-tracker/blob/32d8ba82db9d7ed6db828717fa2484d3424f1d47/libgeotracker/data-sources/LogFilePositionSource.hpp#L1-L42) and matching implementation | Qt Toolkit example attribution, BSD notice and archived example references. | Retire Qt adapter; keep notices while retained. |
| [gitversion.pri](https://github.com/glencornell/target-tracker/blob/32d8ba82db9d7ed6db828717fa2484d3424f1d47/gitversion.pri#L1-L5) | References an external gist and blog; exact provenance/license of adapted portions not established. | Retire in favor of ordinary CMake version configuration; do not transfer borrowed snippets. |
| [Simulation resource manifest](https://github.com/glencornell/target-tracker/blob/32d8ba82db9d7ed6db828717fa2484d3424f1d47/target-tracker/logfile.qrc) and underlying logs | Resource filenames identify sample inputs; the reviewed README and manifest do not establish origin or permissions. | Exclude from new runtime/test artifacts. Establish provenance before reuse, or remove. |
| Other repository sources | No top-level license; original authorship and any additional external contributions not conclusively established. | Ask maintainer to decide a project license before redistribution. Record new dependencies and sources as they are added. |

This inventory is not an independent upstream license audit. Reuse of uncertain-provenance code is not approved; independent review and maintainer authorization are required if that decision changes. A project license does not by itself resolve rights in borrowed code or data.

## Dependency intake

Use the standard library and CTest by default. An approved third-party package must have a documented reason, supported platforms, maintenance status, compatible license review, transitive dependency inventory, immutable version/source reference, and an alternative/exit strategy. Prefer obtaining it using a pinned vendored `cmake/CPM.cmake` release including its license and provenance; reviewed direct vendoring is permitted under the updated Phase E plan. Document cache and offline build instructions. Do not add any dependency solely to preserve the Qt-shaped interface.

At Phase A there is no approved third-party runtime or test library, so no CPM file or external library is needed. GCC/libstdc++ or Clang/libc++ are standard-library toolchains, not project runtime-library choices managed by CPM.

## Open release gates

- Establish the project license and resolve ownership/redistribution questions before a packaged release (#11).
- If any legacy external implementation or data is proposed for reuse, require separate source/rights verification and documented owner approval before migration.
- Require independent numerical assurance and stated limitations for retained offline functions (#8); neither provenance nor test coverage establishes accuracy.
- Phase E [#17](https://github.com/glencornell/target-tracker/issues/17) records the missing civilian offline look-angle and CLI workflows; preserve the historical exclusions and require separate independent numerical evidence. New live integration/device-control capabilities are out of scope.

