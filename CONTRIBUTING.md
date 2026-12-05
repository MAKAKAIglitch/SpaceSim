# Contributing to SpaceSim

Thank you for your interest in SpaceSim! Contributions of all sizes are welcome: code, bug reports, design proposals, documentation, tests, translations, and constructive reviews.

The project is in the 0.0.2 application-shell milestone. The current code provides an SDL3 window, keyboard/mouse input abstraction, logging, settings, and basic frame diagnostics. The Vulkan renderer and simulation are not implemented yet. See [the development build guide](docs/DEVELOPMENT.md).

## Before you start

1. Read the [README](README.md), [Project Specification](docs/PROJECT_SPEC.md), and [Architecture](docs/ARCHITECTURE.md).
2. Search existing issues and pull requests to avoid duplicating work.
3. For a substantial feature or architecture change, open an issue first so the approach can be discussed.
4. For small fixes, documentation improvements, or clear bugs, you can open a PR directly.

You do not need prior approval to submit a pull request. First-time contributors are welcome.

## Issues

When opening an issue:

- Use the relevant issue template where possible.
- Describe the problem or proposal clearly.
- Include reproduction steps, expected behavior, and actual behavior for bugs.
- Include logs or screenshots only after removing personal information, access tokens, private paths, and other sensitive data.
- Keep one main topic per issue.

Issues are a place to discuss ideas, not a promise that every proposal will be implemented.

## Pull requests

1. Fork the repository.
2. Create a focused branch in your fork.
3. Make the smallest coherent change that solves the problem.
4. Add or update tests when behavior changes.
5. Update documentation when public behavior, configuration, or APIs change.
6. Check that the project builds and relevant tests pass.
7. Open a PR against `main` and explain the motivation, approach, and trade-offs.

A PR should ideally address one logical change. Large refactors are easier to review when split into smaller steps.

### PR checklist

- [ ] The change has a clear purpose and scope.
- [ ] Existing behavior is preserved unless the change intentionally alters it.
- [ ] Tests were added or updated where appropriate.
- [ ] Documentation was updated where appropriate.
- [ ] No personal data, credentials, private URLs, or machine-specific paths were added.
- [ ] New dependencies and assets have their licenses documented.
- [ ] The change does not silently break save formats, mod APIs, or network compatibility.

All PRs receive human review. Reviewers may request changes, ask for a smaller scope, or decline a proposal with an explanation. Opening a PR does not guarantee a merge.

## Code conventions

The shared C++ formatting configuration is in `.clang-format`. Until automated formatting checks are added:

- Use C++20-compatible code.
- Prefer clear names and straightforward control flow.
- Use RAII and make ownership/lifetime explicit.
- Avoid unnecessary dependencies and global mutable state.
- Keep platform-specific code isolated.
- Use 4 spaces for C++ indentation and 2 spaces for YAML/CMake where appropriate.
- Keep comments focused on intent, constraints, and non-obvious behavior.
- Do not commit generated build output or local IDE state.
- Build and run tests using the commands in [docs/DEVELOPMENT.md](docs/DEVELOPMENT.md).

Do not introduce a formatter, static-analysis tool, or large dependency solely for a small change without discussing it first.

## Dependencies and assets

Before proposing a dependency, check its upstream source, license, maintenance, platform support, and known security issues. Record accepted dependencies and their licenses in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md). Include the license in the project's third-party notices when a dependency is accepted.

Only contribute assets that you created or are clearly licensed for redistribution. State the source and license for imported assets. Do not assume that a publicly viewable asset is free to redistribute.

## Compatibility

Changes to save formats, network protocols, simulation data, or Lua APIs can affect existing worlds and mods. Such changes need explicit versioning and migration considerations.

Do not claim deterministic multiplayer behavior unless it has been tested and its limitations are documented.

## Licensing

By submitting a contribution, you agree that it is distributed under the project's MIT License. You retain copyright in your contribution. No separate Contributor License Agreement is currently required.

Third-party material included in a contribution must be compatible with the project's distribution and clearly identified.

## Be kind and constructive

Please follow the [Code of Conduct](CODE_OF_CONDUCT.md). Technical disagreement is welcome; personal attacks are not.
