# Architecture

```text
apps/       CLI input, parsing, diagnostics and output
    |
    v
geotracker  Public C++23 library (include/geotracker/, src/)
    |
    v
PROJ        Private implementation dependency
```

- **Library:** coordinate values, fixed-site geometry and GPS report state. Public interfaces use standard-library types; PROJ types do not cross the boundary.
- **Applications:** own input, output, clocks and parsing. The shared record parser is internal to the applications.
- **Build:** CMake exports the static library as `geotracker::geotracker`. The executables are installed separately.
- **Verification:** tests link the real library and exercise executables separately. The standalone [example](../examples/) consumes the installed package.

The library does not manage hardware, application I/O, threads or a background runtime. See [API contracts](api.md), [PROJ dependency](proj.md) and [contributing](../CONTRIBUTING.md).
