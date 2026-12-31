# Repository instructions

- Start with [README](README.md), then read the relevant [API contract](docs/api.md) or [architecture](docs/architecture.md).
- Follow [CONTRIBUTING.md](CONTRIBUTING.md) for coding conventions, dependency policy and verification. Keep changes scoped and preserve existing user changes.
- Treat public headers, implementation, CMake configuration and tests as the sources of truth. Change documentation and regression tests when changing a contract.
- Keep application I/O separate from the library, and examples separate from tests.
- The scoped [docs/AGENTS.md](docs/AGENTS.md) and [tests/AGENTS.md](tests/AGENTS.md) supplement these instructions within their respective subtrees.
- Report actual validation results and any checks not run. Follow the [release requirements](docs/release-readiness.md); obtain maintainer approval for releases, tags/versioning or default-branch merges.
