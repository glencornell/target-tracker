# Release readiness

The Qt-free C++23 package includes the fixed-site look-angle API, calculator, validator and archive inspector. No legacy compatibility is promised.

**Release blockers:** [#17](https://github.com/glencornell/target-tracker/issues/17) must be completed before #11 can close. See the [independent numerical comparisons](phase-e-review-packet.md) and [PROJ intake](proj.md). Phase F [#19](https://github.com/glencornell/target-tracker/issues/19), [#20](https://github.com/glencornell/target-tracker/issues/20) and [#21](https://github.com/glencornell/target-tracker/issues/21) additionally require the separately reviewed passive civilian GPS reporting workflow and verification. No release is authorized on the Phase E evidence alone.

## Technical gates

- Build and test in CI with GCC 14 and Clang 18; diagnostics, sanitizers, retained-source coverage and a minimal Linux environment without Qt.
- Build an ordinary Release installation with tests disabled; install the static library, public headers, three executables and CMake config/export. Relocate the prefix and build/run a separate consumer. Instrumented configurations do not install instrumented artifacts.
- Verify documentation, example, [review dispositions](review-dispositions.md), [data assurance](data-assurance.md) and [historical attribution](legacy-retirement.md).
- Check [PROJ dependency provenance](proj.md), package-specific runtime dependencies and license notices.
- Resolve [#25](https://github.com/glencornell/target-tracker/issues/25): maintainer-approved 80% minimum line coverage per retained implementation file; verify CI enforcement and its negative test.
- Resolve [#28](https://github.com/glencornell/target-tracker/issues/28): check coverage enrollment against retained implementation files and verify missing/stale-entry rejection in CI.
- Complete #17: approved offline civilian use case, independently reviewed numerical functionality, both named CLI applications within the documented scope, dependency decision and provenance, regression tests and full install/consumer evidence. See the Phase E review for scope and limitations.
- Dependency intake for Phase E: prefer pinned vendored CPM.cmake, or reviewed direct vendoring; verify licenses, provenance, transitive dependencies and offline builds. Repeat Qt-free checks for the expanded delivery.

- Complete Phase F #19, #20, #21: approve the civilian GPS reporting scope, source and privacy requirements, deliver individual-source reporting/recording, and document independently reviewed data fidelity, reporting cadence and limitations. No live relative-angle capability, position estimation/fusion or control readiness is claimed.

## Maintainer gates

- Choose a project license for the retained new code and confirm authority to distribute that code; historical attributions and exclusions remain in effect. The [provenance inventory](legacy-scope-provenance.md) is not rights clearance.
- Review the completed evidence and explicitly approve any version/tag, release publication, or merge to the default branch. The install package intentionally has no version compatibility file until a version policy is chosen.
- Do not interpret technical package installation as release authorization.

No release, tag or change to the default branch is authorized by this checklist.
