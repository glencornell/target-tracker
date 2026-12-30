# Retired Qt implementation

Work package [#7](https://github.com/glencornell/target-tracker/issues/7). The following historical files are removed from the v2 working tree, not rewritten or republished as part of the new library:

- `libgeotracker/`: historical Qt types, numerical implementations, position/rotation adapters and qmake files.
- `target-tracker/`, `look-angle-calculator/`: the original event-driven and calculator applications and bundled sample logs/resources.
- Original qmake/deployment/version metadata and QtTest sources.

The supported build uses only the new portable data contract, local input-validation utility and its tests. No old application behavior, device integration or numerical operation is represented as migrated. No Qt Core, GUI, Positioning, Sensors, Test, qmake or metaobject tools are required.

## Attribution and provenance

The [source inventory](legacy-scope-provenance.md) records the historical origins and notices. The complete original source and notices remain available at the pinned [reviewed main commit](https://github.com/glencornell/target-tracker/tree/32d8ba82db9d7ed6db828717fa2484d3424f1d47). In particular, historical Qt example code attributed to The Qt Company carries a BSD notice in its original files; BlackBerry sample-derived code carries an Apache 2.0 notice in its original header. The historical PROJ-derived and externally adapted numerical code and unidentified log data are not reused. This record does not license any historical or new code, nor does it establish distribution clearance.

The working tree no longer contains these legacy files, but the Git history is intentionally preserved and `main` is unchanged. Project licensing and release clearance remain tracked in #11.

## Verification

CI includes a clean Ubuntu 24.04 container with a minimal CMake/GCC toolchain, an installed-package check for Qt, source/build-metadata checks and dependency inspection of built executables. The normal GCC/Clang, sanitizer and coverage jobs also build and test the maintained code.
