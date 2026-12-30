# Phase B review dispositions

These are engineering dispositions for the **supported Qt-free code**, not claims that the historical source has been corrected in place.

| Review concern | Disposition | Evidence |
|---|---|---|
| Legacy `GeoPoint` members left uninitialized | Retired legacy type; new value construction is validated | Private constructor, factory and construction/rejection tests. |
| Legacy `LookAngle` partial initialization and always-false equality | Retired legacy type and numerical implementation, rather than transplanting it | Exact stored-value equality and value-semantic tests for the new record; no legacy type in public headers. |
| Manual union/discriminator lifetime in `GeoObserver` | Retired, no direct replacement | Supported library has one independent data record; no union, callback state, pointer or observer hierarchy. |
| Non-owning pointer in `GeoObserver` and mutable reference signal | Retired, no direct replacement | Public API returns values; lifetime tests verify copied data survives its source object's lifetime. |
| Rotation-source allocation and manual deletion/shutdown paths in legacy tracker | Retired from supported target graph; physical legacy removal tracked in #7/#11 | Build target list excludes historical application and adapters; no resources, callback deletion or manual allocation in retained code. |
| CLI input/exit/error handling and log error state | Deferred or retired per utility disposition | #7/#9; no old app or log adapter in the supported build. |
| Legacy numerical correctness and inconsistent unit semantics | No inherited numerical implementation retained; independent assurance pending | Explicit data-only contract; #8 remains open. |
| Build/test verification | Foundation and real library tests in CMake/CI | Separate toolchain probe, standalone consumer check and library-linked value tests. Coverage for the project-owned library source is reported separately; #10 establishes final coverage criteria. |

No stateful runtime or device integration is retained by Phase B. The historical sources are not part of the public API or supported build; #7/#11 are responsible for their removal and preservation of required attribution. Do not report numerical readiness based on the data-contract tests.
