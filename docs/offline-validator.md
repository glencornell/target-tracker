# Record validator

`geotracker-validate [FILE|-]` checks a finite local regular file or standard input (default). It reports the record count on success, or stops with a diagnostic on failure.

```sh
printf '0,0\n1,-1,0\n' | geotracker-validate -
```

## Record format

One record per line:

```text
latitude,longitude[,ellipsoidal_height]
```

See the [coordinate contract](api.md#geographiccoordinate) for units and ranges. Height is optional; omit the entire third field when unavailable.

- Decimal and scientific notation; spaces or tabs around fields and CRLF accepted.
- No headers, blank lines, quoted fields, empty fields or extra fields.
- Maximum 4096 input bytes per line excluding LF (including any CR); final newline optional.
- Values are parsed as finite doubles before validation, not exact decimals. Nonzero values that underflow to zero are rejected.

Supply completed, unchanged files. The validator checks syntax and represented values, not measurement accuracy. It does not echo records.

Exit 0: success/help; 1: invalid record, empty input or I/O failure; 2: invalid usage.
