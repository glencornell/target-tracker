# GPS report handling

The [gps_tracker.hpp](../include/geotracker/gps_tracker.hpp) header declares `GpsTracker`, `GpsReport`, `GpsUpdate` and `GpsStatus`. The accompanying `target-tracker --live` command processes normalized reports rather than interfacing with receiver hardware.

The library represents accepted reports and explicit fix withdrawals, checks report validity and freshness, and distinguishes an available result from waiting, missing, stale or rejected data. A tracker instance requires serialized access; it neither supplies clocks nor manages background work.

The CLI distinguishes normal completion (0), invalid records or processing errors (1), and invalid options (2).

A returned result is geometric, not a guarantee of measurement quality or timing. There is no timer during input silence, prediction, hardware control or guaranteed latency. Input and output may contain sensitive location information. Use only authorized records and protect their confidentiality.

See the [public header](../include/geotracker/gps_tracker.hpp) for types and [verification](verification.md) for contract tests.
