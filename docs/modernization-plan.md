# target-tracker modernization plan

**Target branch:** `v2`  
**Review baseline:** [`32d8ba8`](https://github.com/glencornell/target-tracker/commit/32d8ba82db9d7ed6db828717fa2484d3424f1d47) (main)  
**Status:** Proposed implementation sequence; tickets created.  
**Scope:** Passive civilian observation, surveying and offline geospatial software.

## 1. Objective and constraints

Build a dependable, maintainable, Qt-free C++ library and only those utilities justified by the agreed civilian use. The legacy implementation is a prototype, not a compatibility contract.

- **C++23 and CMake.** Modernize the build first, establish automated tests and diagnostics early, and then migrate retained code.
- **No Qt dependency whatsoever:** no Qt public types, runtime libraries, build tooling, test framework, or Qt-specific generated/build artifacts in supported deliverables.
- **No backward API/ABI compatibility obligation.** Simplify or remove legacy abstractions rather than reproducing them mechanically.
- **Minimal dependencies.** Prefer the C++ standard library; third-party libraries are acceptable only when justified. If used, obtain them through a pinned, vendored `cmake/CPM.cmake`, not an implicit network bootstrap or scattered dependency mechanisms.
- **Separation of concerns.** Keep portable data/value contracts independent of I/O and examples. Retain only needed civilian/offline functionality; platform-specific live integrations or device control are outside this plan.
- **Evidence over assumptions.** Do not promote legacy numerical outputs, a passing build, or a high coverage percentage to claims of physical accuracy or suitability.

No changes to `main` are planned. No implementation, release, or merge is authorized by this document alone.

## 2. Baseline and principal risks

The source review found undefined object-lifetime behavior in a manually managed union; potentially indeterminate value-type members; inconsistent equality behavior; ambiguous ownership and error contracts; weak input and shutdown handling; incomplete numerical assurance; and a legacy Qt/qmake build.

The existing test suite has two test methods in one source file, recompiles library sources instead of linking the library artifact, and has no checked-in CI workflow. No functioning Qt build/test was available during the review. The current numerical behavior has not been independently validated.

Track each review finding as **fixed**, **retired**, **deferred with rationale**, or **open**. Retiring an unnecessary abstraction is preferable to porting it solely to preserve historical API shape. The old branch is the historical baseline, not the correctness oracle.

## 3. Architecture and engineering conventions

The new API will be designed from the requirements rather than the existing Qt interface. Keep:

| Boundary | Responsibility |
|---|---|
| Portable library | Documented, independently verifiable data/value contracts for the retained civilian/offline scope. |
| Application/utility layer | Input handling, output formatting and exit status. No framework dependency leaks into the library. |
| Tests | Deterministic unit and consumer-level checks against the actual library artifact; fixtures distinct from examples. |
| Examples | Small, documented, opt-in demonstrations, not production dependencies or disguised tests. |
| Build and packaging | Target-based CMake, install/export support, explicit supported toolchains and reproducible dependency intake. |

Use C++23 idioms based on need rather than novelty: RAII, Rule of Zero, explicit ownership, scoped enums, trailing return types, const-correctness, `[[nodiscard]]`, `std::expected` and optional values where appropriate. Exceptions versus explicit result types, namespace/naming, public headers and code formatting are settled in #4. Do not introduce an event runtime unless an independently justified requirement emerges.

## 4. Dependency policy

- Default runtime dependencies: the C++ standard library. CMake and a supported compiler are build prerequisites.
- Use CTest and lightweight standard C++ tests by default. Consider a narrowly scoped testing or other library only after a documented comparison of need, maintenance, license, portability, size and alternatives.
- If a dependency is approved, vendor an identified upstream `CPM.cmake` release into `cmake/`, including applicable license and version/source information. Pin dependencies to immutable versions and record provenance; avoid floating branches and automatic unreviewed upgrades.
- Document how to build with pre-fetched/cached dependencies and disclose network requirements. A clean build must fail clearly if a required dependency is unavailable.
- No dependency may reintroduce Qt transitively into the supported deliverable. No mandatory third-party library is selected by this plan.
- Conduct provenance review of historically adapted code and data (#3) before redistribution; preserve required notices. Maintainer review is required for license choices.

## 5. Execution sequence and issue register

The following is a dependency graph, not merely a list of suggestions. Resolve issues in dependency order; the provenance/scope inventory (#3) may run alongside the build foundation (#1–#2). Each issue is a separate reviewable work package with acceptance criteria.

| Package | GitHub issue | Deliverable | Requires |
|---|---|---|---|
| B1 | [#1](https://github.com/glencornell/target-tracker/issues/1) | Establish C++23 and Qt-free CMake build foundation | — |
| B2 | [#2](https://github.com/glencornell/target-tracker/issues/2) | Set up CI, compiler diagnostics and test infrastructure | #1 |
| D1 | [#3](https://github.com/glencornell/target-tracker/issues/3) | Inventory legacy functionality, source provenance and dependency decisions | — |
| D2 | [#4](https://github.com/glencornell/target-tracker/issues/4) | Define clean portable API and C++23 coding conventions | #1, #3 |
| C1 | [#5](https://github.com/glencornell/target-tracker/issues/5) | Resolve unsafe value-type initialization and equality contracts | #2, #4 |
| C2 | [#6](https://github.com/glencornell/target-tracker/issues/6) | Resolve object lifetime, ownership and state representation defects | #2, #4 |
| Q1 | [#7](https://github.com/glencornell/target-tracker/issues/7) | Eliminate Qt and retire framework-specific adapters | #5, #6 |
| C3 | [#8](https://github.com/glencornell/target-tracker/issues/8) | Establish independent correctness assurance for offline geospatial results | #5, #7 |
| A1 | [#9](https://github.com/glencornell/target-tracker/issues/9) | Redesign offline utilities and input/error handling | #7 |
| T1 | [#10](https://github.com/glencornell/target-tracker/issues/10) | Expand regression coverage and close the engineering review findings | #2, #5, #6, #7, #8, #9 |
| R1 | [#11](https://github.com/glencornell/target-tracker/issues/11) | Package the library, publish concise documentation and review release readiness | #10 |

### Phase A — Build and scope

Start with #1. C++23/CMake scaffolding must configure and build without Qt, and distinguish migrated functionality from temporarily excluded legacy code. Complete #2 to establish maintained CI actions, diagnostics, CTest, sanitizer and coverage capability. Perform #3 concurrently: approve retained/retired components, provenance, limitations and dependency rationale.

**Exit gate:** reproducible non-Qt foundation and a documented migration scope. Do not claim feature parity from a scaffold.

### Phase B — API and general correctness

Complete #4 before rewriting types. Address #5 and #6 against the retained API: initialization, equality, validity, generic state/lifetime and ownership contracts. Port or retire rather than preserve broken abstractions. Use isolated tests and sanitizer evidence.

**Exit gate:** reviewable value and ownership contracts, defined behavior and regression evidence for retained components.

### Phase C — Qt removal and offline acceptance

Complete #7 and demonstrate a clean Qt-free build, including public headers and linked artifacts. Carry out #8 (independent assurance and limitations for retained offline civilian geospatial functions) and #9 (documented offline utilities, input/error behavior).

**Exit gate:** no Qt-required supported feature; no unverified claim of mathematical correctness or real-world suitability. Unresolved evidence gaps are visible blockers.

### Phase D — Verification and packaging

Complete #10 to consolidate coverage, diagnostics, tests and review-finding dispositions. Complete #11 to install/export the library, verify a clean downstream consumer, provide concise docs, and remove obsolete build artifacts after migration.

**Exit gate:** maintainer reviews the complete evidence and decides whether to merge/release.

## 6. Verification and definition of done

| Gate | Evidence |
|---|---|
| Build | Clean, out-of-source CMake builds; Debug and Release; explicit C++23 compiler/standard-library baseline; supported GCC/Clang CI. |
| Tests | CTest exercises the actual library artifact and retained utilities; deterministic test fixtures; failure output and nonzero status on failure. |
| Diagnostics | Warning policy enforced on project-owned code; supported ASan/UBSan checks run, with failures treated as failures. |
| Coverage | Measure baseline and report project-owned retained code, excluding vendored sources with rationale. Proposed initial target: **80% eligible line coverage**, subject to maintainer acceptance after measuring baseline. Critical public contracts require direct tests irrespective of the aggregate metric. |
| Correctness | Documented invariants and error behavior; independent verification evidence and explicit limitations for civilian/offline geospatial functionality; no unresolved correctness blockers. |
| Qt independence | Successful build/test/install/consumer check in an environment with no Qt installed; review direct/transitive link and runtime dependencies. |
| Packaging | Clean CMake install/export and downstream consumer smoke test. No legacy API commitment. |
| Maintainability | Concise README/quick start, architecture and contributor guidance, API docs and examples; source/data provenance and dependency decisions recorded. |
| Release | All tracking issues dispositioned; remaining limitations documented; explicit maintainer approval prior to merge or publication. |

## 7. Decisions and open questions

Confirmed: no Qt, no backward compatibility, minimal dependencies, vendored CPM.cmake for approved third-party packages, development on `v2`.

Working defaults requiring review during implementation: C++23; Linux/GCC and Clang as the initial build baseline; no new compulsory third-party dependency; proposed 80% line coverage threshold. Additional platform support, precise compiler/CMake minima, namespace conventions, license choice, retained utilities/features and independent numerical-validity criteria remain to be agreed. Do not silently assume old platform integrations or external interfaces must survive.

## 8. Working agreement

Work issue by issue on branches based on `v2`; create focused, reviewable PRs back to `v2`. Include issue references, verification commands/results, and limitations. Update issue state only after acceptance criteria are met. If prerequisites or independent assurance cannot be established, stop and record the blocker. Do not merge to `main` or publish a release without the maintainer's approval.

The GitHub issues are the execution checklist and this document is the shared rationale and sequencing record.
