# Release readiness

The Qt-free C++23 package includes the [live GPS tracker](live-gps.md), fixed-site look-angle API, calculator, validator and archive inspector. No legacy compatibility is promised.

Review #17 [numerical comparisons](phase-e-review-packet.md), [PROJ intake](proj.md) and [Phase F verification](https://github.com/glencornell/target-tracker/issues/21) before closing #11.

## Technical gates

- Build and test in CI with GCC 14 and Clang 18; diagnostics, sanitizers, retained-source coverage and a minimal Linux environment without Qt.
- Build an ordinary Release installation with tests disabled; install the static library, public headers, three executables and CMake config/export. Relocate the prefix and build/run a separate consumer. Instrumented configurations do not install instrumented artifacts.
- Verify documentation, example, [review dispositions](review-dispositions.md), [data assurance](data-assurance.md) and [historical attribution](legacy-retirement.md).
- Check [PROJ dependency provenance](proj.md), package-specific runtime dependencies and license notices.
- Resolve [#25](https://github.com/glencornell/target-tracker/issues/25): maintainer-approved 80% minimum line coverage per retained implementation file; verify CI enforcement and its negative test.
- Resolve [#28](https://github.com/glencornell/target-tracker/issues/28): check coverage enrollment against retained implementation files and verify missing/stale-entry rejection in CI.
- Complete #17: approved offline civilian use case, independently reviewed numerical functionality, both named CLI applications within the documented scope, dependency decision and provenance, regression tests and full install/consumer evidence. See the Phase E review for scope and limitations.
- Dependency intake for Phase E: prefer pinned vendored CPM.cmake, or reviewed direct vendoring; verify licenses, provenance, transitive dependencies and offline builds. Repeat Qt-free checks for the expanded delivery.

- Confirm #19–#21 closed after independent review of GPS report quality, privacy, freshness and real-time calculations on every usable observer or target update.

## Maintainer gates

- Choose a project license for the retained new code and confirm authority to distribute that code; historical attributions and exclusions remain in effect. The [provenance inventory](legacy-scope-provenance.md) is not rights clearance.
- Review the completed evidence and explicitly approve any version/tag, release publication, or merge to the default branch. The install package intentionally has no version compatibility file until a version policy is chosen.
- Do not interpret technical package installation as release authorization.

No release, tag or change to the default branch is authorized by this checklist.
