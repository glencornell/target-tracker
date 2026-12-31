# Command-line tools

The [installation](build.md#install-and-use) includes three executables:

| Command | Purpose |
| --- | --- |
| [geotracker-validate](offline-validator.md) | Validate geographic text records |
| [target-tracker FILE](archive-inspector.md) | Summarize quality of a local archive |
| [look-angle-calculator](look-angle.md) | Calculate fixed-site geometry |
| [target-tracker --live](live-gps.md) | Recalculate look angles whenever either GPS source reports a fix |

Use each executable's top-level `--help` for syntax. Invoke it by path from the installation's `bin/` or `build/debug/`, or add that directory to your `PATH`.

Use synthetic or authorized records only.
