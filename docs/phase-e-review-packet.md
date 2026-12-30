# Phase E: independent numerical-review packet

Tracking issue: [#17](https://github.com/glencornell/target-tracker/issues/17). Status: **pending independent review; no numerical functionality approved or implemented**.

The maintainer has confirmed civilian-only intent. No separate written civilian-use attestation, identity document or certification is required. This packet concerns technical evidence, not proof of intent, a numerical specification or professional certification. The existing data-contract assessment in #8 was accepted for data validity only.

## Intended civilian scope

- Offline fixed-site surveying and passive observation of surveyed stationary locations, using locally supplied non-sensitive data.
- A standalone offline calculator for the approved look-angle workflow. The technical result conventions, supported domain, limitations, error behavior and validation criteria must be defined and independently reviewed before numerical acceptance.
- A separate archive inspection CLI that reports aggregate data quality for a finite local file without producing directional results. This non-numerical component does not establish measurement accuracy.
- Exclusions: live relative-angle output, paired real-time positions, moving-object tracking/prediction, device integration, automatic following or control. Phase F's passive civilian GPS reporting is a separate work package.

## Review questions and requested evidence

| Item | Reviewer response required |
|---|---|
| Use case and scope | Confirm the stated fixed-site civilian use case, intended inputs/outputs and limitations; identify any unsupported use. |
| Data representation | Confirm the applicable reference conventions and units, treatment of absent height, provenance requirements and supported domain. Existing WGS 84 data validation alone is not evidence of numerical accuracy. |
| Numerical acceptance | Review the result contract, error/uncertainty limitations, acceptance criteria and appropriate tolerances before numerical acceptance. |
| Independent reference evidence | Identify independently sourced reference material, fixture provenance and redistribution rights; agree the verification method, reference-data coverage and discrepancy disposition. Do not use the legacy implementation or the proposed dependency as its own oracle. |
| Dependency review | Review suitability for this particular civilian use case, independent correctness evidence, footprint, maintainability, licensing and reproducibility. No dependency is yet selected. |
| Final evidence | Review the delivered functionality, documentation, actual independent comparisons, unresolved limitations and any discrepancies. Record the technical review disposition and supporting evidence. |

## AI software peer-review record (2026-12-30)

A delegated AI peer reviewer, separate from the implementation agent, examined the non-numerical archive inspector, shared parser, tests, packaging, assurance packet and release issue. Review disposition: functionally coherent for ordinary completed, unchanged local files. Findings: bound record storage and test duration; clarify the file and floating-point conversion guarantees; expand archive regressions and verify source preservation; keep the coverage threshold approval separate. The first four findings were resolved in [PR #24](https://github.com/glencornell/target-tracker/pull/24), merged into `v2` with [all seven post-merge CI jobs passing](https://github.com/glencornell/target-tracker/actions/runs/52830844412). The maintainer-approved 80% per-file line coverage gate is tracked separately as [#25](https://github.com/glencornell/target-tracker/issues/25); the [modernization plan](modernization-plan.md#phase-e-software-peer-review-burn-down) contains the finding-by-finding disposition. This review is not a professional geospatial assessment, numerical reference evidence or numerical approval.

## Reviewer record

Independent technical review requires relevant subject-matter expertise. Review records should document the reviewer role, review date, agreed scope, reference material and rights, requirements and acceptance criteria, findings, unresolved concerns and technical disposition. Do not commit unnecessary personal data or private survey/location records. A delegated software reviewer may independently review engineering evidence; do not present that as professional geospatial certification or claim numerical results that were not tested.

| Gate | Status |
|---|---|
| Maintainer confirms civilian-only intent | Confirmed; no separate record required |
| Detailed technical requirements and independent acceptance criteria | Pending |
| Independent reference evidence | Pending |
| Dependency assessment and numerical implementation | Not delivered |
| Independent validation of delivered results | Not started |

`#17` and `#11` must remain open while these gates are unmet. No independent numerical validation is claimed by this document, and a successful build or data-contract test is not a substitute.
