# Offline geographic data assurance

Work package [#8](https://github.com/glencornell/target-tracker/issues/8). This record is an evidence-based review of the **retained data contract only**. The subsequent PROJ-backed calculation has [separate numerical evidence](phase-e-review-packet.md).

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

The historical implementation was retired. Issue #8 was accepted for data validity only. Its checks establish neither measurement quality nor numerical accuracy. The [Phase E review](phase-e-review-packet.md) covers the new fixed-site operation. The archive inspector reports only aggregate data quality. [Phase F](live-gps.md) checks report pairing, freshness and event-driven results separately.
