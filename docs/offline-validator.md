# Offline record validator

`geotracker-validate` checks the syntax and value-domain contract of a finite, local regular file or standard-input stream. It does not calculate positions or directions, verify positional accuracy, or interact with hardware, sensors or remote services.

Build with the documented CMake presets. Run:

```sh
./build/debug/geotracker-validate --help
./build/debug/geotracker-validate path/to/local-records.txt
printf '0,0\n1,-1,0\n' | ./build/debug/geotracker-validate -
```

The simple text format has exactly two or three comma-separated decimal fields per line: latitude in degrees, longitude in degrees, and optional ellipsoidal height in meters. Omit the third field entirely when height is unavailable. Spaces and tabs around fields and an optional terminal carriage return (including CRLF line endings) are accepted; blank lines, headers, quoted fields, empty fields and extra fields are not supported. The validator uses the classic locale and accepts ordinary decimal/scientific notation, and rejects hexadecimal, nonfinite, partial or otherwise malformed numbers. Fields are parsed to the host's finite `double` representation before range checks; decimal rounding may change the represented value. This is not exact-decimal or measurement-accuracy verification. Records are limited to 4096 input bytes excluding LF (a terminal CR counts). An oversized record aborts the operation with its line number and no partial success summary. All accepted records must satisfy the library's [data contract](api-design.md); the caller is responsible for supplying the declared reference-frame convention.

| Status | Meaning |
|---|---|
| 0 | All records passed validation, or help was printed. |
| 1 | Input path was not a regular file, could not be opened/read, was empty, contained a malformed/invalid record, or output (including help output) failed. |
| 2 | Invalid command-line usage. |

A successful validation reports only the number of records. On failure the utility stops and prints a diagnostic (including line number when applicable) to stderr; it does not print a success summary or echo record contents. A final line without a newline is accepted. Supply a finite, completed, unchanged local file or finite standard-input stream; the regular-file pre-open check is not a guarantee that a file remains unchanged or readable during inspection. This is not a general-purpose CSV parser.

The old look-angle calculator, tracker, sample logs and framework adapters were removed; this utility is not a feature-compatible replacement. The new [archive inspector](archive-inspector.md) shares its internal parser and provides aggregate data-quality reporting. Its fixtures are new, synthetic inputs created in the integration test.
