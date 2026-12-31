# Real-time GPS look angles

Feed authorized, normalized GPS reports to `target-tracker --live` on stdin. The application reads one line at a time. Once both positions are usable, **each observer or target fix** triggers a fresh [look-angle calculation](look-angle.md). It always points from observer to target, even when the observer triggered the update.

## Try a synthetic stream on Linux

```sh
t=$(date +%s%3N)
printf 'target,%s,0,0,10\nobserver,%s,0,0,0\nobserver,%s,0,0,20\ntarget,%s,0,0,50\n' \
  "$t" "$t" "$t" "$t" | target-tracker --live
```

Expect `waiting`, then vertical elevations of +90°, −90° and +90° at ranges 10, 10 and 30 m. Vertical azimuth is undefined. Equal timestamps still produce separate events.

## Connect a source

Have the receiver adapter label and serialize complete lines from both sources, flushing each immediately. Use either role in either form below. There is no receiver driver or raw NMEA decoder.

```text
observer,UNIX_MS,LAT_DEG,LON_DEG,HEIGHT_M[,ACCURACY_M]
target,UNIX_MS,nofix
```

Use UTC Unix milliseconds from the measurement, nonnegative signed 64-bit integers. Synchronize receiver and host clocks. Use decimal WGS 84 latitude and longitude and **ellipsoidal** height from −12000 through 100000 metres. Convert sea-level altitude upstream using an appropriate reference. Supply optional finite nonnegative receiver accuracy in metres only when known. Zero is distinct from omission. This metadata gives no uncertainty bound for the angles. Report lost fixes explicitly with `nofix`. Nonzero decimal fields that underflow to zero and embedded carriage returns are invalid. The line limit is 4096 bytes excluding LF.

## State and timing

Include `<geotracker/gps_tracker.hpp>` and call `GpsTracker::update(report, now)` serially per pair with UTC receipt time. Use `latest(source)` to inspect the last accepted report. A missing position withdraws a fix. Create a new tracker for a new pair or clock epoch.

- Invalid, future and older same-source reports leave both slots intact. An accepted withdrawal retains its timestamp so delayed fixes cannot revive it. A valid replacement restores that source.
- `--max-age-ms N` sets the inclusive age limit for each fix (default 5000 ms, configurable in C++ with a nonnegative milliseconds duration). Choose it for the slower receiver and acceptable motion error. A retained timestamp ahead of a rolled-back host clock also suppresses output angles.
- The CLI flushes a line per report. Parsed reports identify the triggering source, measurement time, declared accuracy and elapsed monotonic milliseconds since the previous parsed report from that source, including rejections. First interval and omitted accuracy are `unknown`. Accepted events include available pair timestamps.
- Only `ready` includes azimuth, elevation and slant range. Other statuses are `waiting`, `nofix`, `stale`, `future`, `out_of_order`, `invalid`, `coincident` and `transform_failed`. Discard previous angles when unavailable. Malformed lines emit just `status=invalid`.
- No timer runs during silence. Consumers must expire displayed results themselves. Input buffering, scheduling and output backpressure affect receipt cadence. The pair may span different measurement times. There is no prediction, fusion, hardware control or guaranteed latency.

Exit status is 0 at clean EOF, 2 for bad options and 1 for invalid records or transformation failures at EOF. Read, size and detected write errors terminate processing immediately with 1.

## Privacy and verification

The CLI writes no files. Output contains sensitive timing and geometry. Add `--show-positions` to include parsed coordinates, including rejected reports. Redirect stdout to a protected file only with authorization, restrict access and delete it when no longer needed. Keep untrusted input out of the feed.

Run `ctest --test-dir build/debug -R gps --output-on-failure`. The contract tests use controlled timestamps and analytic geometry. The pipe test checks output while stdin stays open. See [#21](https://github.com/glencornell/target-tracker/issues/21) for independent review and verification. Synthetic tests do not establish field accuracy.
