# Release readiness

Scope: Qt-free C++23 data-only library and local offline record validator. No legacy API or binary compatibility is promised.

## Technical gates

- Build and test in CI with GCC 14 and Clang 18; diagnostics, sanitizers, retained-source coverage and a minimal Linux environment without Qt.
- Build an ordinary Release installation with tests disabled; install the static library, public header, executable and CMake config/export. Relocate the prefix and build/run a separate consumer. Instrumented configurations do not install instrumented artifacts.
- Verify documentation, example, [review dispositions](review-dispositions.md), [data assurance](data-assurance.md) and [historical attribution](legacy-retirement.md).
- Dependency inventory: C++ standard library, compiler/runtime and OS tools; no project third-party libraries or network configuration dependencies. No vendored CPM.cmake is necessary.
- No numeric geospatial functionality exists; independent qualified review is a future acceptance gate for such functionality.

## Maintainer gates

- Choose a project license for the retained new code and confirm authority to distribute that code; historical attributions and exclusions remain in effect. The [provenance inventory](legacy-scope-provenance.md) is not rights clearance.
- Review the completed evidence and explicitly approve any version/tag, release publication, or merge to the default branch. The install package intentionally has no version compatibility file until a version policy is chosen.
- Do not interpret technical package installation as release authorization.

No release, tag or change to the default branch is authorized by this checklist.
