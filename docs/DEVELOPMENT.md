# Development setup

This guide covers the current `0.0.1` foundation. SpaceSim currently has a C++20 core-library skeleton, a small executable, and one smoke test. Rendering, simulation, and game features are not implemented yet.

## Requirements

- CMake 3.21 or newer.
- A C++20-capable compiler:
  - Windows: Visual Studio 2022 (MSVC) or a recent MinGW-w64 toolchain.
  - Linux: GCC 11+ or Clang 13+.
- Ninja, when using the included CMake presets. Alternatively, configure with any supported CMake generator using the manual commands below.

No third-party C++ libraries are required for this milestone.

## Configure and build

From the repository root:

```sh
cmake --preset default
cmake --build --preset default
ctest --preset default
```

The executable is produced in the build directory. Typical locations:

- Windows: `build/Debug/spacesim.exe` with multi-configuration generators, or `build/spacesim.exe` with Ninja.
- Linux: `build/spacesim`.

Run it:

```sh
./build/spacesim
```

On Windows PowerShell:

```powershell
.\build\spacesim.exe
```

Expected output:

```text
SpaceSim 0.0.1
Development build — engine foundation initialized.
```

## Configure without Ninja

If Ninja is not installed, use another CMake generator. For example, with the default generator selected by CMake:

```sh
cmake -S . -B build -DSPACESIM_BUILD_TESTS=ON
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

On a single-configuration generator, the Debug configuration is selected during configure. On a multi-configuration generator such as Visual Studio, `--config Debug` selects the build configuration.

## Release build

```sh
cmake --preset release
cmake --build --preset release
```

## Project structure

- `include/spacesim/` — public engine headers.
- `src/app/` — executable entry point.
- `src/core/` — foundational core implementation.
- `tests/` — automated tests.
- `.clang-format` — shared C++ formatting rules.
- `docs/` — product and engineering documentation.

## Current limitations

- No renderer or window is created yet.
- No external dependencies are downloaded or bundled.
- CPU SIMD dispatch and GPU compute are design requirements only; they are not implemented in 0.0.1.
- The current test checks only version metadata.

Keep the portable C++20 baseline buildable. Optional CPU instruction sets and GPU APIs will be introduced behind runtime capability checks in later milestones.
