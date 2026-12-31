# Test instructions

- Link the actual library target; exercise CLI tools as processes.
- Use deterministic synthetic inputs and assertions that remain effective in Release.
- Test both valid and rejected input for changed contracts. Keep independent numerical reference evidence separate from production logic.
- Keep the installed-consumer test separate from examples.
- Update coverage enrollment in `check_coverage.cmake` when adding, removing or moving implementation files under `src/` or `apps/`.
- Use the [verification commands](../CONTRIBUTING.md#verification); report any tests not run.
