# target-tracker modernization plan

**Target branch:** `v2`  
**Review baseline:** [`32d8ba8`](https://github.com/glencornell/target-tracker/commit/32d8ba82db9d7ed6db828717fa2484d3424f1d47) (main)  
**Status:** Phases A–C and Phase D technical work complete for the data-only foundation. Phase E is in progress: an initial non-numerical archive inspector and [independent review packet](phase-e-review-packet.md) are available; the numerical implementation remains blocked pending review. Phase F adds passive civilian GPS reporting at the cadence of received reports. Release #11 remains open and blocked.  
**Scope:** Passive civilian observation, surveying, offline geospatial software, and authorized individual GPS position reporting.

## 1. Objective and constraints

Build a dependable, maintainable, Qt-free C++ library and only those utilities justified by the agreed civilian use. The legacy implementation is a prototype, not a compatibility contract. Preserve the intended civilian offline functionality, not its implementation or API shape. The Phase D data-only library is an intermediate deliverable, not a functional replacement for the original project.

- **C++23 and CMake.** Modernize the build first, establish automated tests and diagnostics early, and then migrate retained code.
- **No Qt dependency whatsoever:** no Qt public types, runtime libraries, build tooling, test framework, or Qt-specific generated/build artifacts in supported deliverables.
- **No backward API/ABI compatibility obligation.** Simplify or remove legacy abstractions rather than reproducing them mechanically.
- **Minimal dependencies.** Prefer the C++ standard library; third-party libraries are acceptable only when justified. Prefer a pinned, vendored `cmake/CPM.cmake` for approved dependencies; direct vendoring is acceptable if justified and reviewed. No implicit network bootstrap or floating versions.
- **Separation of concerns.** Keep portable data/value contracts independent of I/O and examples. Retain only needed civilian/offline numerical functionality. Phase F separately addresses passive civilian GPS reporting; live relative-angle computation, automated following, prediction and device control are outside this plan.
- **Evidence over assumptions.** Do not promote legacy numerical outputs, a passing build, or a high coverage percentage to claims of physical accuracy or suitability.

No changes to `main` are planned. No implementation, release, or merge is authorized by this document alone.

## 2. Baseline and principal risks

The source review found undefined object-lifetime behavior in a manually managed union; potentially indeterminate value-type members; inconsistent equality behavior; ambiguous ownership and error contracts; weak input and shutdown handling; incomplete numerical assurance; and a legacy Qt/qmake build.

The historical baseline test suite has two test methods in one source file, recompiles library sources instead of linking the library artifact, and has no checked-in CI workflow. No functioning Qt build/test was available during the review. The historical numerical behavior was not independently validated. As of Phase D, the supported library contains no numerical geographic calculations and neither original CLI is available. The project must address that functional gap before release. During Phase E the new archive inspector addresses only the non-numerical archive workflow.

Track each review finding as **fixed**, **retired**, **deferred with rationale**, or **open**. Retiring an unnecessary abstraction is preferable to porting it solely to preserve historical API shape. The old branch is the historical baseline, not the correctness oracle.

## 3. Architecture and engineering conventions

The new API will be designed from the requirements rather than the existing Qt interface. Keep:

| Boundary | Responsibility |
|---|---|
| Portable library | Documented data/value contracts and independently reviewed offline civilian geospatial functionality within the approved fixed-site survey/observation scope. |
| Application/utility layer | Offline input/output, diagnostics and exit status. The passive GPS reporting utility is separate from offline numerical functionality; no framework dependency leaks into the library. |
| Tests | Deterministic unit and consumer-level checks against the actual library artifact; fixtures distinct from examples. |
| Examples | Small, documented, opt-in demonstrations, not production dependencies or disguised tests. |
| Build and packaging | Target-based CMake, install/export support, explicit supported toolchains and reproducible dependency intake. |

Use C++23 idioms based on need rather than novelty: RAII, Rule of Zero, explicit ownership, scoped enums, trailing return types, const-correctness, `[[nodiscard]]`, `std::expected` and optional values where appropriate. Exceptions versus explicit result types, namespace/naming, public headers and code formatting are settled in #4. Do not introduce an event runtime unless an independently justified requirement emerges.

## 4. Dependency policy

- Default runtime dependencies: the C++ standard library. CMake and a supported compiler are build prerequisites.
- Use CTest and lightweight standard C++ tests by default. Consider a narrowly scoped testing or other library only after a documented comparison of need, maintenance, license, portability, size and alternatives.
- For geospatial mathematics, compare suitable established libraries after the civilian requirements are defined. PROJ is neither mandatory nor excluded; select on independently reviewable correctness evidence, suitability, footprint, maintenance, portability, licensing and dependencies, not familiarity.
- Prefer vendoring an identified upstream `CPM.cmake` release into `cmake/`, including applicable license and version/source information. Direct vendoring of an approved dependency is also acceptable when the rationale, source/version, integrity, notices and update procedure are recorded. Pin dependencies to immutable versions; avoid floating branches and automatic unreviewed upgrades.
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
| T2 | [#25](https://github.com/glencornell/target-tracker/issues/25) | Verify and decide the retained implementation coverage gate | #10, PR #24 |
| T3 | [#28](https://github.com/glencornell/target-tracker/issues/28) | Detect retained implementation files missing coverage enrollment | #25 |
| F1 | [#17](https://github.com/glencornell/target-tracker/issues/17) | Restore missing civilian offline look-angle functionality and both named CLI workflows; independent numerical assurance | #4, #5, #7, #8, #9, #10 |
| P1 | [#19](https://github.com/glencornell/target-tracker/issues/19) | Define passive GPS reporting cadence, data-quality and privacy requirements | #17 |
| P2 | [#20](https://github.com/glencornell/target-tracker/issues/20) | Civilian GPS report inspection and recording | #17, #19 |
| P3 | [#21](https://github.com/glencornell/target-tracker/issues/21) | Independent verification of reporting, cadence and release checks | #17, #19, #20 |
| R1 | [#11](https://github.com/glencornell/target-tracker/issues/11) | Package the library, publish concise documentation and review release readiness | #10, #17, #19, #20, #21, #25, #28 |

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

Complete #10 to consolidate coverage, diagnostics, tests and review-finding dispositions. The technical packaging portion of #11 is implemented: install/export, clean downstream consumer verification and concise docs. #11 remains open; package mechanics do not establish that the product's intended functionality is present.

**Exit gate:** technical verification and package mechanics pass; no release decision until Phases E and F are complete and the maintainer approves the release gates.

### Phase E — Restore civilian offline functionality

[#17](https://github.com/glencornell/target-tracker/issues/17) is a new release-blocking work package prompted by the missing capability in the Phase D foundation. Retain the existing validated geographic record and local record validator. Restore approved look-angle functionality for offline fixed-site civilian survey/observation use, with explicit units, data/reference conventions, validity and limitations. Provide the `look-angle-calculator` CLI for that fixed-site workflow and the `target-tracker` CLI for offline inspection/reporting of archived civilian observation/survey records. Define both CLI contracts anew, with explicit errors and documented examples. Live tracking, moving-target prediction, hardware integration and control are excluded.

The maintainer confirmed the project is intended for civilian purposes only. This establishes the intended use; no separate written civilian-use attestation or certification is required. Technical correctness and independent numerical evidence remain distinct. The [Phase E review packet](phase-e-review-packet.md) records the pending independent assurance gates. The [archive inspector](archive-inspector.md) implements the initial non-numerical data-quality portion only.

Sequence:

1. Record the maintainer-confirmed civilian workflow and exclusions. Define technical requirements, limitations and numerical acceptance criteria; review technical evidence independently, without requiring a separate civilian-use attestation.
2. Evaluate and review geospatial library candidates (or another justified approach). Use CPM.cmake preferentially or reviewed direct vendoring; pin provenance and retain license notices. No selected library is assumed.
3. Deliver the scoped numerical functionality and both offline CLI workflows without copying legacy numerical implementation or uncertain-provenance data. Preserve the Qt-free C++23 architecture.
4. Independently validate against traceable reference evidence not derived from the chosen implementation or the old code. Agree tolerances in advance; document applicable domain, uncertainty and any discrepancies, and require independent technical review of the actual numerical evidence by a reviewer with relevant subject-matter expertise. Do not equate passing CI with numerical assurance.
5. Re-run full build/test/coverage/sanitizer/install/consumer verification, document the delivered APIs and CLI examples, and update the release checklist.

#### Phase E software peer-review burn-down

The delegated software review is recorded in the [Phase E review packet](phase-e-review-packet.md). Findings and dispositions:

| Finding | Disposition |
|---|---|
| Unbounded record processing | Fixed in [PR #24](https://github.com/glencornell/target-tracker/pull/24); bounded storage, overlong record and stream-state tests, CLI test timeouts. |
| Unclear input file lifecycle contract | Fixed in PR #24; completed, unchanged regular files explicitly required. |
| Missing archive regressions | Fixed in PR #24; tests cover output/no sensitive record echo and source preservation as well as failure paths. |
| Floating-point conversion guarantees | Fixed in PR #24; distinguish decimal conversion/rounding from physical measurement or numerical accuracy. |
| Coverage threshold not enforced | [#25](https://github.com/glencornell/target-tracker/issues/25); maintainer approved 80% per retained implementation file on 2026-12-30; CI enforces the threshold and verifies its failure path. |

PR #24 and its [post-merge CI](https://github.com/glencornell/target-tracker/actions/runs/52830844412) passed all seven jobs. The five CTest tests include 31 validator and 20 archive CLI cases. This engineering evidence does not establish numerical assurance for #17. The four archive findings and the coverage-policy finding are resolved. The additional generic coverage-inventory safeguard is tracked in [#28](https://github.com/glencornell/target-tracker/issues/28). Numerical work remains incomplete.

**Exit gate:** all acceptance criteria in #17 are met, including recorded independent numerical review, otherwise leave #17 and #11 open. No release or merge into `main` until Phase F and #11 are also approved.

### Phase F — Passive civilian GPS reporting

Maintainer clarification: real-time in this phase refers to the cadence at which civilian GPS position reports are received from authorized local and remote sources, rather than a fixed-frequency calculation. The objective is passive inspection and recording of individual source reports, with honest indication of availability, declared quality, uncertainty and measured reporting cadence. No live relative-angle calculations, synchronization for aiming, prediction, automatic following or hardware-control outputs are included. Keep the Phase E offline calculations and this reporting workflow separate.

Sequence:

1. [#19](https://github.com/glencornell/target-tracker/issues/19): define approved source/data contracts, user-facing cadence requirements, quality and uncertainty metadata, failure/status behavior, consent and retention/privacy expectations, and independent verification criteria. Do not invent source-specific rates, timing guarantees or numerical accuracy targets before requirements and evidence are available.
2. [#20](https://github.com/glencornell/target-tracker/issues/20): deliver a distinct, non-controlling civilian GPS reporting utility. Show or record each authorized source's supplied reports independently and clearly surface unavailable or invalid data. Establish source and dependency choices through the documented review process; preserve C++23, Qt independence and minimal dependencies.
3. [#21](https://github.com/glencornell/target-tracker/issues/21): measure and independently review the reporting and cadence behavior against approved requirements, including data fidelity, limitations, interruptions, failure handling and privacy. Repeat the complete CI/package/consumer checks and record results before acceptance.

**Exit gate:** #19, #20, #21 closed with documented independent reporting evidence, privacy and scope review, and no unsupported accuracy/timing claims. Phase E numerical assurance and Phase F reporting assurance are distinct; neither is evidence of live directional calculation or control readiness. Keep #11 open until both phases and maintainer release requirements are satisfied.

**Deferred research (not Phase F or release requirements):** the maintainer identified dead reckoning of observer/target positions and sensor fusion, including Bayesian methods and Kalman filtering, as possible future enhancements. These are recorded as ideas only; no implementation, algorithm selection, tracking or prediction task is authorized by this phase. Any future proposal requires a separate civilian scope, privacy/safety and independent assurance review.

## 6. Verification and definition of done

| Gate | Evidence |
|---|---|
| Build | Clean, out-of-source CMake builds; Debug and Release; explicit C++23 compiler/standard-library baseline; supported GCC/Clang CI. |
| Tests | CTest exercises the actual library artifact and retained utilities; deterministic test fixtures; failure output and nonzero status on failure. |
| Diagnostics | Warning policy enforced on project-owned code; supported ASan/UBSan checks run, with failures treated as failures. |
| Coverage | Measure baseline and report project-owned retained code, excluding vendored sources with rationale. Maintainer-approved 80% minimum line coverage for each retained implementation file (#25); fail CI for any file below the floor or omitted from coverage enrollment (#28), and test negative enforcement independently. Critical public contracts require direct tests irrespective of the aggregate metric. |
| Correctness | Documented invariants and error behavior; independent technical review of numerical evidence, traceable independent fixtures, prior agreed acceptance tolerances and explicit limitations for approved civilian/offline numerical functionality; no unresolved correctness blockers. |
| Passive reporting | Independently reviewed source-report fidelity, observed reporting cadence, documented quality/uncertainty/status behavior, authorization/privacy and known limitations; no real-time directional output or control guarantee. |
| Qt independence | Successful build/test/install/consumer check in an environment with no Qt installed; review direct/transitive link and runtime dependencies. |
| Packaging | Clean CMake install/export and downstream consumer smoke test. No legacy API commitment. |
| Maintainability | Concise README/quick start, architecture and contributor guidance, API docs and examples; source/data provenance and dependency decisions recorded. |
| Release | #17 closed with independent numerical assurance; #19–#21 closed with independent passive reporting verification; #25 coverage policy resolved; #11 release gates met; remaining limitations documented; explicit maintainer approval prior to default-branch merge or publication. |

## 7. Decisions and open questions

Confirmed: no Qt, no backward compatibility, minimal dependencies, CPM.cmake preferred for approved third-party packages (reviewed direct vendoring permitted), development on `v2`. Offline look-angle functionality and the two named CLI applications are tracked in #17. Passive civilian GPS reporting at incoming-report cadence is tracked in #19–#21. Dead reckoning and sensor fusion are deferred, not release scope.

Working defaults requiring review during implementation: C++23; Linux/GCC and Clang as the initial build baseline; no new compulsory third-party dependency; 80% per-retained-implementation-file line coverage threshold approved by the maintainer (#25). Additional platform support, license choice, detailed approved offline CLI contracts, dependency selection, independent numerical acceptance criteria, approved GPS report sources, reporting requirements and privacy arrangements remain to be agreed. Do not silently assume old platform integrations or external interfaces must survive.

## 8. Working agreement

Work issue by issue on branches based on `v2`; create focused, reviewable PRs back to `v2`. Include issue references, verification commands/results, and limitations. Update issue state only after acceptance criteria are met. After a PR is merged into `v2`, verify its work branch has no commits outside `v2` and remove that stale branch. Preserve `main`, `v2` and all unmerged work. If prerequisites or independent assurance cannot be established, stop and record the blocker. Do not merge to `main` or publish a release without the maintainer's approval.

The GitHub issues are the execution checklist and this document is the shared rationale and sequencing record.
