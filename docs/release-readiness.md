# Release readiness

Current delivered scope: Qt-free C++23 data-only library and local offline record validator plus archive inspector. This is an intermediate foundation, not a functional replacement. No legacy API or binary compatibility is promised.

**Release blockers:** [#17](https://github.com/glencornell/target-tracker/issues/17) must be completed before #11 can close. The initial `target-tracker` archive inspector is delivered as a non-numerical data-quality report only. Fixed-site civilian offline look-angle functionality and `look-angle-calculator` remain missing; see the [review packet](phase-e-review-packet.md). Independent numerical validation and technical review are mandatory; the maintainer’s civilian-use statement is sufficient and no separate attestation is required. Phase F [#19](https://github.com/glencornell/target-tracker/issues/19), [#20](https://github.com/glencornell/target-tracker/issues/20) and [#21](https://github.com/glencornell/target-tracker/issues/21) additionally require the separately reviewed passive civilian GPS reporting workflow and verification. No release is authorized on the current data-only evidence.

## Technical gates

- Build and test in CI with GCC 14 and Clang 18; diagnostics, sanitizers, retained-source coverage and a minimal Linux environment without Qt.
- Build an ordinary Release installation with tests disabled; install the static library, public header, executable and CMake config/export. Relocate the prefix and build/run a separate consumer. Instrumented configurations do not install instrumented artifacts.
- Verify documentation, example, [review dispositions](review-dispositions.md), [data assurance](data-assurance.md) and [historical attribution](legacy-retirement.md).
- Dependency inventory: C++ standard library, compiler/runtime and OS tools; no project third-party libraries or network configuration dependencies. No vendored CPM.cmake is necessary.
- Resolve [#25](https://github.com/glencornell/target-tracker/issues/25): maintainer-approved 80% minimum line coverage per retained implementation file; verify CI enforcement and its negative test.
- Resolve [#28](https://github.com/glencornell/target-tracker/issues/28): check coverage enrollment against retained implementation files and verify missing/stale-entry rejection in CI.
- Complete #17: approved offline civilian use case, independently reviewed numerical functionality, both named CLI applications within the documented scope, dependency decision and provenance, regression tests and full install/consumer evidence. The current data-only assurance does not meet this gate.
- Dependency intake for Phase E: prefer pinned vendored CPM.cmake, or reviewed direct vendoring; verify licenses, provenance, transitive dependencies and offline builds. Repeat Qt-free checks for the expanded delivery.

- Complete Phase F #19, #20, #21: approve the civilian GPS reporting scope, source and privacy requirements, deliver individual-source reporting/recording, and document independently reviewed data fidelity, reporting cadence and limitations. No live relative-angle capability, position estimation/fusion or control readiness is claimed.

## Maintainer gates

- Choose a project license for the retained new code and confirm authority to distribute that code; historical attributions and exclusions remain in effect. The [provenance inventory](legacy-scope-provenance.md) is not rights clearance.
- Review the completed evidence and explicitly approve any version/tag, release publication, or merge to the default branch. The install package intentionally has no version compatibility file until a version policy is chosen.
- Do not interpret technical package installation as release authorization.

No release, tag or change to the default branch is authorized by this checklist.
