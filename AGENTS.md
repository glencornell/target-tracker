# Repository instructions

- Start with [README](README.md), then read the relevant [API contract](docs/api.md) or [architecture](docs/architecture.md).
- Follow [CONTRIBUTING.md](CONTRIBUTING.md) for coding conventions, dependency policy and verification. Keep changes scoped and preserve existing user changes.
- Treat public headers, implementation, CMake configuration and tests as the sources of truth. Change documentation and regression tests when changing a contract.
- Keep application I/O separate from the library, and examples separate from tests.
- Read the scoped instructions in [docs/AGENTS.md](docs/AGENTS.md) or [tests/AGENTS.md](tests/AGENTS.md) when working there.
- Report actual validation results and any checks not run. Do not publish a release or merge to the default branch without maintainer approval.
