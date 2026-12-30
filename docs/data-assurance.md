# Offline geographic data assurance

Work package [#8](https://github.com/glencornell/target-tracker/issues/8). This record is an evidence-based review of the **retained data contract only**. No physical measurement, coordinate transformation, direction computation, dynamic tracking or device-facing result is supplied by the new library.

## Independent reference evidence

The public representation is consistent with the geographic coordinate axes and units documented for [EPSG:4326 (WGS 84 geographic 2D)](https://epsg.io/4326) and [EPSG:4979 (WGS 84 geographic 3D)](https://epsg.io/4979), using the published EPSG definitions reproduced by EPSG.io. The IETF [RFC 5870, sections 2 and 3.4.2](https://www.rfc-editor.org/rfc/rfc5870.html#section-3.4.2) independently describes the horizontal decimal-degree domain. Only that horizontal range is used here; this library does not implement the geo URI specification or adopt its altitude representation rules. The optional height contract specifically follows the ellipsoidal-height unit in the geographic 3D CRS definition, not mean sea level.

| Retained contract | Reference / project decision | Verification |
|---|---|---|
| Geographic latitude / longitude as named degree fields | EPSG:4326 axes and RFC 5870 horizontal domain | Positive and negative inclusive limits, immediately exterior representable values, nonfinite rejection. |
| Optional ellipsoidal height in meters | EPSG:4979 axis/unit; absence is a project value-representation choice | Missing value distinct from zero, finite positive/negative examples and nonfinite rejection. |
| Validity and error semantics | Project policy: all supplied values finite, invalid inputs return explicit errors | Direct factory rejection tests, including precedence. |
| Representation equality | Project policy: equality of stored values, not geographic equivalence or measurement tolerance | Independent value tests; no geographic normalization claimed. |
| Caller-supplied reference-frame declaration | Project limitation; no datum conversion or verification | Interface/documentation review; no claims of verified input provenance. |

Test inputs are synthetic boundary and value-contract checks derived from published domains and documented policies, not from the retired algorithms or their outputs. Tests are linked to the actual C++ library; the CI matrix supplies compiler, sanitizer and coverage evidence. The local validator checks text/record validity under this same contract, not physical accuracy.

## Dispositions and limitations

The legacy unit inconsistencies and unvalidated numerical implementations are not fixed by transferring their calculations. The legacy implementations and applications have been retired and deleted from the active branch; their historical source remains accessible at the reviewed baseline. There are **no retained numerical algorithms** to certify.

No independent qualified geodesist has reviewed any new numerical implementation, and no numerical accuracy claim is made. The reference comparison is a limited data-domain review, not expert certification of a real-world measurement or fitness for any application. Any future proposal to add numerical geographic operations must have independent technical review with relevant subject-matter expertise, agreed reference evidence and acceptance criteria before numerical acceptance. A separate written civilian-use attestation is not required. Do not use these tests as evidence for such operations.

Release limitation: the supported library is a passive data-value foundation and offline syntax/domain validator. No transformation, physical accuracy, device, or tracking capability is supported.

**Maintainer decision (2026-12-30):** close #8 for the data-only scope after the reference-domain and retirement evidence is verified. Require independent review before any future numerical functionality is accepted. This is scope acceptance, not independent expert or numerical certification.

**Phase E follow-up:** [#17](https://github.com/glencornell/target-tracker/issues/17) tracks restoration of civilian offline numerical functionality and both named CLI workflows. It requires independent technical review with relevant subject-matter expertise, traceable reference evidence and prior agreed tolerances; the historical closure of #8 does not satisfy that new gate. #11 remains blocked pending that work.

**Phase F follow-up:** [#19](https://github.com/glencornell/target-tracker/issues/19), [#20](https://github.com/glencornell/target-tracker/issues/20) and [#21](https://github.com/glencornell/target-tracker/issues/21) require an independent assessment of the passive civilian GPS reporting workflow, including source-report fidelity, observed cadence, quality/uncertainty metadata, privacy and limitations. Such evidence does not certify numerical direction computation or operational tracking; Phase E's separate offline numerical review remains required.

The initial Phase E [archive inspector](archive-inspector.md) shares the existing parser and validated data-value contract. Its aggregate counts do not establish measurement accuracy or numerical correctness. The [review packet](phase-e-review-packet.md) remains pending independent approval; no numerical implementation or dependency has been selected.
