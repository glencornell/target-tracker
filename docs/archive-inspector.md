# Offline archive inspector

`target-tracker` inspects a finite local file of authorized, archived civilian geographic records, reusing the same text grammar and validated value contract as [geotracker-validate](offline-validator.md). It is an aggregate data-quality report, not a moving-object tracker or look-angle calculator.

Use only synthetic or consented records with documented provenance. The initial format is the existing two- or three-field decimal record format (latitude, longitude, optional ellipsoidal height); no time, source, precision or accuracy metadata is assumed or invented. This is not a general CSV parser, GPS receiver or legacy log-file reader.

```sh
printf '0,0\n1,-1,0\n' > archive.txt
./build/debug/target-tracker archive.txt
```

```text
Records: 2
Valid: 2
Invalid: 0
Height present: 1
Height absent: 1
```

The tool counts all lines, checks each record using the common parser, and reports total records, valid/invalid records, and height availability among valid records only. No coordinates or trajectories are printed, and the file is not modified. For a mixed archive, it reports aggregate counts and the first invalid record's line number and reason without echoing its contents.

| Exit | Meaning |
|---|---|
| 0 | Nonempty archive entirely valid, or help printed. |
| 1 | A record is invalid, file unavailable/unreadable/empty, read or output error. |
| 2 | Invalid command syntax. |

One explicit regular file is required. Standard input, multiple files and live reporting are not supported. The caller is responsible for source authorization, reference convention, provenance and measurement quality. Valid records are not necessarily accurate measurements.

The numerical calculator is separately blocked on [independent review](phase-e-review-packet.md). This CLI satisfies only the initial non-numerical archive inspection portion of [#17](https://github.com/glencornell/target-tracker/issues/17).
