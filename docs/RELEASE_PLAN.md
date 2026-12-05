# SpaceSim — Release and Development Plan

**Status:** living plan; milestone 0.0.2 application shell is in progress  
**Current project state:** C++20/CMake application shell with SDL3 window/input, logging, settings, and basic diagnostics; no renderer or simulation yet.

This document turns the project vision into incremental, verifiable milestones. Version numbers describe completed capabilities, not dates. A milestone is complete only when its acceptance criteria are met, tested, and documented.

The plan is intentionally adjustable. New ideas can be added at any time; their scope and dependencies are reviewed before changing the active milestone.

## 1. Versioning policy

SpaceSim uses three-part versions: `MAJOR.MINOR.PATCH`.

- **0.x.0 — development milestones:** each minor version adds a coherent, demonstrable layer of the game. APIs and save formats may still change, with migration notes where practical.
- **0.x.y — maintenance releases:** fixes, performance improvements, documentation, and small compatible changes within the current milestone.
- **1.0.0 — first stable release:** the agreed first complete game scope is implemented, tested, documented, and suitable for ordinary players and modders.
- **1.x.0 — post-1.0 expansion:** larger additions such as advanced interiors, broader interstellar gameplay, and galaxy-scale systems.

A version is not released just because its code compiles. It must meet its acceptance criteria and have a reproducible build.

## 2. Milestone overview

| Version | Milestone | Main result |
| --- | --- | --- |
| 0.0.1 | Build foundation | A clean C++20/CMake project that builds and runs |
| 0.0.2 | Application shell | Window, input, logging, settings, diagnostics |
| 0.0.3 | First renderer | Vulkan initializes and renders a frame |
| 0.0.4 | 3D scene foundation | Camera, transforms, meshes, lighting, debug tools |
| 0.0.5 | First celestial scene | Sun, Earth, and Moon visible at useful scales |
| 0.0.6 | Time and coordinates | Simulation clock, units, reference frames |
| 0.0.7 | Orbital mechanics | Tested Earth–Moon orbital motion |
| 0.0.8 | System map | Zoomable map, selectable celestial bodies, orbit paths |
| 0.0.9 | First satellite | A satellite with inspectable state and a saved world |
| **0.1.0** | **Earth Orbital Sandbox** | **First coherent interactive orbital prototype** |
| 0.2.0 | Spacecraft operations | Basic vehicle construction, launch, maneuvering, and docking foundations |
| 0.3.0 | Communications | Ground stations, radio links, delay, visibility, and a first relay |
| 0.4.0 | Satellite engineering | Modular satellites, power, attitude, thermal and payload systems |
| 0.5.0 | Solar System expansion | Additional planets/moons, transfers, and exploration |
| 0.6.0 | Procedural worlds | Seeded terrain, atmospheres, and generated systems |
| 0.7.0 | Space infrastructure | Relay constellations, orbital industry, resource logistics, data-center workloads |
| 0.8.0 | Multiplayer and modding | LAN co-op foundation and supported Lua/data-driven extensions |
| 0.9.0 | Beta | Feature freeze for 1.0 scope, stability, usability, performance, compatibility |
| **1.0.0** | **First stable release** | **A complete, documented, moddable Solar System sandbox** |

This sequence is a planning baseline, not a promise that every item will remain in exactly this version. Dependencies and implementation results may justify moving features.

## 3. Detailed release goals

### 0.0.1 — Build foundation

**Goal:** establish a reproducible, understandable project that contributors can build.

- C++20 project structure and CMake configuration.
- Supported compiler and platform policy.
- Minimal executable and clean shutdown.
- Unit-test target and a small smoke test.
- Formatting/style rules and warning policy.
- Dependency and license inventory.
- Basic developer build instructions.

**Acceptance criteria:** a fresh checkout can be configured, built, and tested using documented commands on the first supported development platform. No unreviewed binary dependencies.

### 0.0.2 — Application shell

- SDL3 pinned to a stable upstream release and built from source.
- Platform-owned window interface with logical and pixel dimensions.
- Keyboard state, press/release transitions, mouse position, motion, and buttons.
- Logging with timestamps and severity levels.
- Validated INI-style settings persistence.
- Bounded frame-time measurement and basic FPS/frame-interval diagnostics in the window title.
- Clean shutdown and separation between SDL platform code and engine-facing interfaces.

**Acceptance criteria:** the application opens a native window, Escape closes it, F1 toggles diagnostics, settings survive a restart, core/input/settings tests pass, and the SDL dependency/version/license are documented. A Vulkan renderer is explicitly outside this milestone.

### 0.0.3 — First renderer

- Vulkan instance/device/swapchain lifecycle.
- Resource and command submission basics.
- Shader compilation/build integration.
- Validation-layer support in development builds.
- A simple clear/present frame.
- Renderer interface boundaries that do not leak Vulkan types into game/simulation code.

**Acceptance criteria:** a reproducible Vulkan build opens a window and renders continuously without validation errors in the supported test configuration.

### 0.0.4 — 3D scene foundation

- Camera and camera controls.
- Transform hierarchy and mesh rendering.
- Basic material and lighting model.
- Debug lines, axes, and coordinate-frame visualization.
- Resource lifetime and resize handling.
- Initial asset import path.

**Acceptance criteria:** a test scene can be navigated, inspected, resized, and rendered with stable resource handling.

### 0.0.5 — Sun, Earth, and Moon scene

- Curated initial reference data.
- Earth globe, Moon, and Sun light source.
- Rotation and day/night lighting.
- Scale-aware camera and visual representation.
- Placeholder surface materials where production assets are not ready.

**Acceptance criteria:** the three bodies can be viewed together and individually without precision-related rendering failures. Visual scale compromises are documented rather than hidden.

### 0.0.6 — Time and coordinates

- SI unit conventions and explicit conversions.
- Simulation clock separate from wall-clock/frame time.
- Pause, step, and time acceleration.
- Named reference frames and tested transformations.
- Large-world coordinate strategy and camera-relative rendering.
- Save metadata for simulation time.

**Acceptance criteria:** time controls behave predictably, coordinate transforms pass tests, and changing rendering origin does not alter authoritative simulation state.

### 0.0.7 — Orbital mechanics

- Two-body propagation.
- Position/velocity state and orbital elements.
- Initial Earth–Moon reference scenarios.
- Tests against analytical solutions and trusted reference cases.
- Numerical error reporting and documented assumptions.

**Acceptance criteria:** test orbits remain within defined error tolerances over specified durations and time steps. Accuracy claims include the model and assumptions used.

### 0.0.8 — System map

- Hierarchical navigation between local orbit and system scale.
- Zoom and pan with stable scale transitions.
- Celestial-body selection.
- Orbit paths and predicted positions at selected simulation time.
- Time controls available from the map.
- Stable object IDs shared with the simulation and inspector.

**Acceptance criteria:** a player can navigate the Earth–Moon system, select a body, and understand its orbit without the map changing authoritative simulation state.

### 0.0.9 — First satellite

- One predefined or simple configurable satellite.
- Orbital state and trajectory shown on the map.
- Object inspector with position, velocity, orbital elements, mass, and basic status.
- Local save/load of simulation time and satellite state.
- Basic scenario reset and deterministic test setup.

**Acceptance criteria:** a player can load a scenario, inspect the satellite, advance/pause time, save, reload, and obtain a consistent state.

### 0.1.0 — Earth Orbital Sandbox

This is the first public interactive prototype, not the full game.

- Coherent Sun–Earth–Moon scene and orbital simulation.
- Interactive map as the primary operations interface.
- Selectable celestial objects and spacecraft.
- At least one functioning satellite scenario.
- Time acceleration, pause, and save/load.
- Basic diagnostics and documented limitations.
- Reproducible development build and automated core tests.

**Acceptance criteria:** a new player can launch the prototype, understand the map, inspect a satellite, advance simulation time, and save/reload the scenario without developer-only steps.

### 0.2.0 — Spacecraft operations

- Data-driven structural parts, tanks, and a small engine set.
- Basic vehicle assembly workflow.
- Mass, thrust, propellant consumption, and staging.
- Launch and orbital insertion scenario.
- Maneuver planning and execution foundations.
- Rendezvous/docking foundations where stable.
- Vehicle state visible through the system map and inspector.

**Acceptance criteria:** a player can assemble or select a simple vehicle, launch it, reach orbit, and inspect its state with tested mass and propulsion calculations.

### 0.3.0 — Communications

- Ground station and spacecraft radio components.
- Geometric line-of-sight and body occultation.
- Signal propagation delay.
- Basic link budget approximation with documented assumptions.
- Communication availability windows.
- First relay satellite and a multi-hop path demonstration.
- Onboard data storage and delayed transmission basics.

**Acceptance criteria:** the same spacecraft can have, lose, and regain communication as geometry changes; signal delay and link state are visible and testable.

### 0.4.0 — Satellite engineering

- Modular satellite bus and payload definitions.
- Electrical generation, distribution, and batteries.
- Attitude and antenna pointing.
- Thermal generation and rejection at a documented fidelity.
- Radioisotope power source with decay and conversion model.
- Equipment operating limits and status reporting.
- First satellite design/inspection workflow.

**Acceptance criteria:** payload operation depends on available power, pointing, and thermal limits. A satellite can continue operating autonomously when communication is unavailable.

### 0.5.0 — Solar System expansion

- Additional planets and major moons using curated reference data.
- Interplanetary transfer planning and propagation.
- Improved multi-body effects where required.
- Basic atmospheric entry/landing groundwork.
- Navigation and map scale expansion.
- Deep-space probe scenario inspired by long-duration missions such as Voyager, with generic and clearly documented assumptions.

**Acceptance criteria:** players can plan and simulate at least one tested interplanetary mission between supported bodies. Distant objects remain efficient to simulate.

### 0.6.0 — Procedural worlds

- Versioned deterministic seed system.
- Procedural terrain and craters.
- Atmosphere/cloud generation layers.
- Planet-specific material and geography parameters.
- On-demand generation, caching, and level of detail.
- Reproducibility and save compatibility tests.

**Acceptance criteria:** the same seed and generator version reproduce the same world definition, independent of load order. Generated content respects configured physical constraints.

### 0.7.0 — Space infrastructure

- Player-designed relay constellations and ground gateways.
- Improved RF link budgets, antenna gain, bandwidth, and link margin.
- Multi-hop routing, queues, congestion, handovers, and store-and-forward.
- Inter-satellite optical link prototype.
- Resource collectors, depots, processing, and orbital assembly foundations.
- Orbital data-center modules with compute, memory, networking, power, and thermal budgets.
- Distributed task/workload simulation.

**Acceptance criteria:** a small player-built infrastructure network provides measurable coverage and capacity from actual orbital geometry and hardware properties. Industrial and compute workloads obey input, throughput, power, heat, and network constraints.

### 0.8.0 — Multiplayer and modding

- Versioned network protocol and authoritative server.
- LAN discovery and direct connection.
- Cooperative shared-world session.
- State replication and reconnect handling.
- Headless dedicated server foundations.
- Lua runtime with documented, versioned, permission-limited API.
- Data-driven mod manifests and compatibility checks.

**Acceptance criteria:** two clients can join the same LAN world and observe consistent authoritative state. A documented example mod can add supported content without native code.

### 0.9.0 — Beta and 1.0 preparation

- Feature freeze for the agreed 1.0 scope.
- Save compatibility and migration policy.
- Performance profiling on representative low-, mid-, and high-tier hardware.
- CPU capability detection and per-kernel SIMD dispatch.
- GPU compute only for measured, validated workloads.
- Crash/error reporting that respects user privacy.
- UI/UX and onboarding improvements.
- Accessibility, localization, and documentation review.
- Security, dependency-license, and release-package review.
- Multiplayer stability and server recovery tests.
- Bug fixing and regression testing.

**Acceptance criteria:** no known release-blocking defects; clean install/build instructions; tested save/load; supported platform matrix; measured performance budgets; documented known limitations.

### 1.0.0 — First stable release

The first stable release should deliver a coherent Solar System sandbox, not every long-term ambition.

Expected 1.0 scope:
- Stable core engine and renderer on the declared supported platforms.
- Earth and a meaningful set of Solar System bodies.
- Spacecraft construction, launch, orbital operations, and mission management.
- System map and detailed object inspection.
- Core spacecraft power, propulsion, attitude, thermal, and communications systems.
- Useful satellite and relay infrastructure.
- Save/load and documented content formats.
- Supported Lua/data-driven modding.
- Stable single-player experience and the agreed multiplayer scope.
- Reproducible builds, tests, documentation, and license notices.

A complete procedural galaxy, unrestricted interstellar civilization simulation, advanced walkable interiors for every ship, and highly detailed models of every nuclear technology are not required for 1.0. They remain long-term expansion goals unless later explicitly moved into the release scope.

## 4. Work process for new ideas and changes

The project owner can change priorities and propose features at any time. New ideas are not rejected simply because they are not in the current milestone.

For each new request:

1. **Capture:** write down the idea in plain language, preserving the intended gameplay result.
2. **Clarify:** identify only essential ambiguities; do not make the user repeat decisions already recorded.
3. **Classify:** mark it as a bug, improvement, new feature, architectural change, or long-term idea.
4. **Assess:** identify dependencies, performance cost, technical risks, multiplayer/save implications, and likely affected documents.
5. **Place:** assign it to the current milestone, a later milestone, or the long-term backlog.
6. **Document:** update the relevant specification, architecture, roadmap, or decision record.
7. **Implement:** break approved work into small, reviewable changes and commits.
8. **Verify:** build and test the change, then report what is implemented versus still planned.

When a new request conflicts with an earlier decision, preserve the earlier decision until the new one is understood and explicitly accepted as a replacement. Update all affected documents together so they do not contradict one another.

The project owner has final say over product direction. Contributors may propose alternatives and explain trade-offs; technical review should make consequences clear rather than silently changing the intended game.

## 5. Definition of done for every feature

A feature is not complete merely because a visual placeholder exists. Depending on its scope, completion should include:

- A documented behavior and known limitations.
- Correct ownership and module boundaries.
- Tests for mathematical, state, and serialization behavior where applicable.
- Performance measurement for expensive or frequently executed work.
- Save/network compatibility consideration.
- User-facing diagnostics or error handling where useful.
- Updated documentation and example content.
- License and provenance review for third-party code/assets.
- A focused commit or small sequence of logical commits.

## 6. Rules that keep development manageable

- Work on one small vertical slice at a time.
- Keep `main` buildable; use small logical commits.
- Do not introduce a dependency before reviewing its source, maintenance, license, platform support, and security history.
- Do not add a large framework solely for a hypothetical future need.
- Avoid implementing multiple renderers, every planet, or every physics subsystem simultaneously.
- Measure before low-level optimization; preserve portable CPU fallbacks for specialized instructions and GPU compute.
- Do not add frequent scheduled CI jobs. Prefer builds on relevant pushes and manual runs; any recurring workflow must respect the project's minimum one-hour interval policy.
- Keep personal and confidential information out of public repository content.
- Record major architectural choices and why they were made.

## 7. Relationship to the technical roadmap

`ROADMAP.md` tracks technical work across modules. This document maps that work into user-visible milestones and acceptance criteria. If the two disagree, update both in the same logical documentation change.

The release plan is a living proposal. It should evolve with implementation evidence and the project owner's priorities, without losing the overall direction.
