# Archive inspector

`target-tracker FILE` summarizes one completed local regular file of geographic records using the [validator format](offline-validator.md#record-format). It does not modify the file or print coordinates.

```sh
printf '0,0\n1,-1,0\n' > archive.txt
target-tracker archive.txt
```

```text
Records: 2
Valid: 2
Invalid: 0
Height present: 1
Height absent: 1
```

Height counts include valid records only. Mixed archives report aggregate counts and the first invalid line; an oversized record or read failure aborts without a summary.

Exit 0: nonempty valid archive/help; 1: invalid record, empty archive or I/O failure; 2: invalid usage. Standard input is not accepted in archive mode.
