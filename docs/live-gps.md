# GPS report handling

The [gps_tracker.hpp](../include/geotracker/gps_tracker.hpp) header declares `GpsTracker`, `GpsReport`, `GpsUpdate` and `GpsStatus`. The accompanying `target-tracker --live` command processes normalized reports rather than interfacing with receiver hardware.

## Stream reports

Send one line per update to `target-tracker --live [--max-age-ms N] [--show-positions]`. Either role accepts either form.

```text
observer,UNIX_MS,LAT_DEG,LON_DEG,HEIGHT_M[,ACCURACY_M]
target,UNIX_MS,nofix
```

Use nonnegative Unix milliseconds at measurement time and synchronize the host and receiver clocks. Follow the [record format](offline-validator.md#record-format) with [mandatory WGS 84 ellipsoidal height](look-angle.md). The entire line is limited to 4096 bytes. Optional nonnegative receiver accuracy in metres is separate from the accuracy of calculated angles. Omission means unknown.

```sh
t=$(date +%s%3N)
printf 'observer,%s,0,0,0\ntarget,%s,0,0,10\nobserver,%s,0,0,20\n' "$t" "$t" "$t" |
  target-tracker --live
```

Expect `waiting`, then two results with elevations +90° and −90°, both at 10 m range. Each line produces a flushed status. Only `ready` includes angles and range. Receipt intervals measure monotonic milliseconds between parsed reports from the same source, including rejected reports. Raw coordinates appear only with `--show-positions`, including parsed but rejected positions.

## Pairing and recovery

Call `GpsTracker::update(report, now)` serially with UTC receipt time. Each accepted position from **either source** triggers a calculation from observer to target when both fixes are usable. Equal timestamps count as separate events. Inspect the last accepted report with `latest(source)`.

- A missing position (`nofix`) withdraws that fix until replaced. Its timestamp still counts for ordering.
- Invalid, future and older same-source reports leave both stored reports intact.
- Both fixes must be within the inclusive age limit (default 5000 ms, configurable in milliseconds). A clock rollback can also make the retained pair unusable. Age is checked only when reports arrive.

The CLI returns 0 at clean EOF, 2 for invalid options and 1 for invalid records or processing errors. Malformed lines and transformation failures allow further input. Oversized lines and detected I/O failures stop processing.

A returned result is geometric, not a guarantee of measurement quality or timing. There is no timer during input silence, prediction, hardware control or guaranteed latency. Input and output may contain sensitive location information. Use only authorized records and protect their confidentiality.

See the [public header](../include/geotracker/gps_tracker.hpp) for types and [verification](verification.md) for contract tests.
