# Development setup

This guide covers the SpaceSim `0.0.2` application-shell milestone.

## Requirements

- CMake 3.21 or newer.
- A C++20-capable compiler and a C compiler:
  - Windows: Visual Studio 2022 with the Desktop development with C++ workload.
  - Linux: GCC 11+ or Clang 13+ with the platform development packages required by SDL3.
- Ninja when using the included presets. Alternatively, use another CMake generator with the manual commands below.
- Internet access for the first configure, to retrieve the pinned SDL3 source archive. CMake verifies its SHA-256 before extraction; subsequent builds use CMake's local dependency cache.

## Dependency

SpaceSim uses SDL3 **3.4.22**, pinned to the upstream `release-3.4.22` tag (commit `4efb4a0d95e8187a77f2574d197e6843e483c5bf`). SDL3 is built from source by CMake FetchContent as a static library. The source archive is checked against SHA-256 `60311d7eb782ba4db8dcf29c01c25e04071973a464a31dd96016dcdbe3ec9427` before extraction. No prebuilt DLLs or executable installers are downloaded.

SDL3 is used for native windows, event delivery, keyboard and mouse input; controller support is a later milestone. The engine-facing window and input headers do not expose SDL types.

SDL3 is distributed under the zlib license. See [THIRD_PARTY_NOTICES.md](../THIRD_PARTY_NOTICES.md).

## Configure and build

From the repository root:

```sh
cmake --preset default
cmake --build --preset default
ctest --preset default
```

The first configure downloads the SDL3 source and builds only the configured SDL subsystems. This may take longer than later incremental builds.

The executable is produced in the build directory. Typical locations:

- Windows: `build/Debug/spacesim.exe` with multi-configuration generators, or `build/spacesim.exe` with Ninja.
- Linux: `build/spacesim`.

Run it from the repository root so the local `spacesim.ini` settings file is read and written in the expected location:

```sh
./build/spacesim
```

On Windows PowerShell:

```powershell
.\build\spacesim.exe
```

## Configure without Ninja

```sh
cmake -S . -B build -DSPACESIM_BUILD_TESTS=ON
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

On a single-configuration generator, select the build type during configure, for example `-DCMAKE_BUILD_TYPE=Debug`. On Visual Studio, `--config Debug` selects the configuration.

## Controls

- **Escape** — close SpaceSim.
- **F1** — toggle basic diagnostics in the window title.
- **W/A/S/D, Space, Shift, Ctrl** — keyboard state is exposed through the platform input abstraction for future gameplay.
- Mouse position, relative movement, and the five common mouse buttons are tracked.

The current window is intentionally empty: Vulkan rendering is the next milestone. The diagnostic title reports event-loop FPS and average frame interval, not GPU rendering performance.

## Settings

SpaceSim reads and writes `spacesim.ini` in the current working directory. If the file is absent, defaults are used.

Copy [`spacesim.ini.example`](../spacesim.ini.example) to `spacesim.ini` in the working directory, then edit the values.

Supported keys:

```ini
window_width=1280
window_height=720
window_resizable=true
show_diagnostics=false
```

Window dimensions are validated before use. Unknown keys are ignored for forward compatibility.

## Project structure

- `include/spacesim/core/` — core interfaces such as logging and settings.
- `include/spacesim/platform/` — backend-independent window and input interfaces.
- `src/app/` — application lifecycle and entry point.
- `src/core/` — core implementation.
- `src/platform/` — SDL3 platform implementation.
- `tests/` — automated core and input-state tests.
- `.clang-format` — shared C++ formatting rules.

## Current limitations

- No Vulkan renderer, graphics device, or 3D scene yet.
- No spacecraft simulation or orbital mechanics yet.
- Gamepad and controller support are not enabled in this milestone.
- The settings file is currently stored in the working directory; a per-user platform configuration path will be added later.
- The event loop is paced with a short delay while no renderer is present.
- CPU SIMD dispatch and GPU compute remain future milestones.

Keep the portable C++20 baseline buildable. Optional CPU instruction sets and GPU compute will be introduced behind runtime capability checks.
