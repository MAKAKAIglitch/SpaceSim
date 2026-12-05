# SpaceSim — Architecture

**Status:** proposed architecture · decisions may change through public discussion and documented review.

This document describes boundaries and constraints to preserve while the codebase is still small. The initial platform implementation uses SDL3 behind a narrow interface; other third-party choices remain open to review.

## 1. High-level layers

The project should separate the reusable engine from spaceflight simulation and game-specific content.

```text
SpaceSim/
├── Engine/
│   ├── Core/             # lifecycle, logging, events, jobs, configuration
│   ├── Platform/         # windows, input, filesystem, timing
│   ├── Renderer/
│   │   ├── RHI/          # backend-independent rendering interface
│   │   ├── Vulkan/       # first graphics backend
│   │   └── DirectX12/    # additional Windows backend
│   ├── Audio/
│   ├── UI/
│   ├── ECS/
│   ├── Asset/
│   └── Tools/
├── Simulation/
│   ├── Units/
│   ├── Time/
│   ├── Coordinates/
│   ├── Orbital/
│   ├── RigidBody/
│   ├── Atmosphere/
│   ├── Aerodynamics/
│   ├── Propulsion/
│   ├── Power/
│   ├── Thermal/
│   ├── Communications/
│   ├── PowerSystems/
│   ├── ThermalSystems/
│   ├── ResourceSystems/
│   ├── IndustrialSystems/
│   ├── DistributedComputing/
│   ├── CelestialBodies/
│   └── ProceduralGeneration/ # seeds, systems, planets, terrain, galaxy
├── Game/
├── Networking/
│   ├── Protocol/
│   ├── Transport/
│   ├── Replication/
│   └── Session/
├── Modding/
│   ├── LuaRuntime/
│   └── API/
├── DedicatedServer/
├── Editor/
├── Assets/
└── Tests/
```

This is a logical layout, not a requirement to create every directory immediately. Add modules when there is real code and a clear boundary.

## 2. Core engineering constraints

### C++ and build

- C++20 is the baseline.
- Use CMake for project configuration and builds.
- Keep compiler warnings enabled and treat important warnings as errors in CI where practical.
- Prefer RAII, value semantics, clear ownership, and explicit lifetimes.
- Avoid global mutable state and hidden cross-module dependencies.
- Keep public headers small and stable.
- Isolate platform-specific code behind narrow interfaces.

### Platform and input

The application shell uses SDL3 for native window creation and event delivery. SDL types stay inside `src/platform/`; engine and game code use the project-owned `Window` and `InputState` interfaces. This keeps SDL replaceable and prevents platform events from leaking into simulation code. The current SDL3 version and license are recorded in [Third-party notices](../THIRD_PARTY_NOTICES.md).

### Rendering

The intended graphics APIs are Vulkan first and Direct3D 12 as an additional Windows backend.

A backend-independent Rendering Hardware Interface (RHI) should define resources, command submission, synchronization, descriptors/bindings, pipelines, and presentation. Higher-level rendering code should not call Vulkan or Direct3D 12 directly.

The first implementation should target one backend and prove the RHI with a minimal renderer before a second backend is attempted. Shader compilation and asset pipelines must be designed for backend-specific shader variants.

The project has not yet selected between a custom RHI and an abstraction library. This decision should be made after a small technical prototype and a review of maintenance, API coverage, debugging, and licensing.

### Simulation and precision

Do not treat the physics engine as one monolithic system.

- **Orbital mechanics** operates on celestial and spacecraft states in suitable inertial/reference frames.
- **Local rigid-body physics** handles nearby vehicles, joints, collisions, and construction interactions.
- **Aerodynamics and propulsion** provide forces and torques to the vehicle simulation.
- **Rendering** converts simulation coordinates into camera-relative coordinates.

Use SI units internally. Unit conversions should happen at explicit boundaries. Use double precision for large-scale positions and orbital state where required. Rendering and local physics may use camera-relative or local coordinates to retain precision.

A floating-origin strategy is expected for rendering and local interactions. It must not silently change authoritative orbital state.

Simulation time, wall-clock time, and network time must be distinct concepts. Time acceleration and pause behavior must be explicit.

### ECS and data

An Entity Component System may be used for runtime objects, but not every scientific or mathematical data structure needs to be an entity. Choose data structures based on access patterns and ownership.

Parts, engines, propellants, celestial bodies, and scenarios should use versioned data definitions where practical. Runtime state should be separate from immutable definitions.

### Map and object inspection

The system/orbital map is a core client feature. It should consume simulation state through read-only presentation models rather than owning or modifying authoritative physics. It needs hierarchical navigation (local orbital neighborhood to Solar System), selectable objects, orbit/trajectory visualization, predicted positions at the selected simulation time, and an inspector for physical and subsystem state.

Map rendering must remain useful across extreme scale differences. Use appropriate coordinate frames, camera-relative rendering, level of detail, and explicit transitions between map scales. Selection and displayed values must refer to stable simulation object identifiers, not renderer entity indices.

### Spacecraft interiors

Walkable interiors are a later layer built on the same spacecraft definition used by external geometry and subsystem simulation. Interior compartments, portals/hatches, collision geometry, interactable equipment, and crew movement should be separate from orbital propagation. Interior collision and movement use local rigid-body/world coordinates; the spacecraft's orbital state remains in the orbital simulation domain. Interior detail should be loaded only when relevant.

### Propulsion and radioisotope power

Keep propulsion models distinct from power-generation models. Nuclear thermal propulsion converts reactor heat into propellant exhaust; nuclear electric propulsion uses a reactor or other power source to feed an electric thruster; radioisotope power systems convert decay heat into electricity and do not provide thrust directly. Each model must expose mass, power/thermal flows, propellant or consumable use, operating limits, and documented fidelity assumptions. Decay models should use explicit isotope/half-life data and configurable simulation fidelity.

## 3. Networking architecture

LAN and internet multiplayer should use the same application protocol. Discovery and connection establishment may differ, but gameplay state and validation rules should not.

Proposed responsibilities:

- **Transport:** reliable/unreliable message delivery and connection lifecycle.
- **Protocol:** versioned message schemas and serialization.
- **Authority:** server validation and authoritative simulation.
- **Replication:** deciding which state is sent to which clients and at what rate.
- **Session:** joining, leaving, ownership, permissions, and world identity.
- **Persistence:** saving and restoring server worlds.

LAN discovery can use UDP broadcast or multicast where supported, with manual address entry as a fallback. Discovery must not be required for a direct connection.

The protocol must tolerate latency and packet loss. Do not assume that all simulation state can or should be sent every rendered frame. Separate durable state changes from high-frequency transient updates.

A dedicated server should be able to run without initializing a graphics device or loading client-only assets.

## 4. Modding architecture

Lua is the intended scripting interface. The runtime should expose a narrow, documented host API rather than raw engine internals.

Requirements:

- Versioned API and compatibility declarations.
- Explicit lifecycle hooks.
- Controlled access to simulation objects.
- Execution time/instruction limits where feasible.
- No unrestricted filesystem, process, or network access by default.
- Clear distinction between client-side and server-authoritative scripts.
- Mod manifests, dependencies, and load order.
- Deterministic or server-validated behavior for multiplayer-affecting scripts.

The exact Lua implementation (standard Lua or LuaJIT) remains open pending platform, performance, portability, and license review.

## 5. Dependency policy

Before adding a third-party library, contributors should check its upstream repository and release source, license, recent maintenance, supported compilers and platforms, known security advisories, and whether it is necessary.

Record dependencies and their licenses in a central third-party notice before shipping them. Do not vendor binaries from unverified sources.

Potential libraries mentioned in discussions are candidates only until reviewed and accepted.

## 6. Architecture decision records

Significant choices should be recorded as short Architecture Decision Records (ADRs) under `docs/decisions/` once decisions begin to stabilize.

Each ADR should contain context and problem, options considered, decision and rationale, consequences and migration implications, date, and status (proposed, accepted, superseded).

Open questions should be discussed publicly before they become expensive implementation constraints.

## 7. Procedural universe architecture

Procedural generation is a foundational engine/simulation capability, not a late visual effect. Keep generation data and rules separate from rendering and live simulation.

Proposed logical responsibilities:

- **Generation Core:** master seeds, stable identifiers, deterministic sub-seeds, generator versions, and reproducible random streams.
- **Astronomical Generation:** stars, stellar populations, planetary systems, orbital layouts, moons, rings, and small-body populations.
- **Planet Generation:** physical parameters, composition, atmosphere, surface layers, terrain, craters, and regional data.
- **Galaxy Generation:** hierarchical galaxy morphology, stellar spatial distributions, and compact distant-star catalogs.
- **Streaming and Cache:** on-demand generation, spatial indexing, multi-resolution data, and cache invalidation keyed by seed/version/content.
- **Reference Catalog:** curated astronomical parameters for real Solar System bodies, kept distinct from generated fictional data.
- **Validation:** physical-range checks, consistency constraints, deterministic tests, and generation diagnostics.

### Hybrid reference and procedural content

Real astronomical reference values should remain authoritative where the game claims to represent a known body or orbit. Procedural generation can provide terrain, surface detail, clouds, and deliberately alternate interpretations. Fictional analogues and generated systems must be identified as generated content; they must not be presented as exact copies or scientific measurements of real objects.

### Determinism and multiplayer

Derive independent random streams from stable identifiers, not from mutable global random state or iteration order. Generation results must not change based on which region was loaded first or which worker thread handled it. Store the master seed, generator version, and relevant mod/content versions in world metadata. The server is authoritative for shared generated content; clients must verify compatible generator and content versions before joining.

### Large-world performance

Do not instantiate or fully simulate the entire galaxy. Keep distant systems as compact records and generate detail on demand. Use hierarchical coordinates and level of detail for distant stars, planets, and terrain. Visual detail generation must not alter authoritative orbital state. Distant objects may use lower-fidelity analytical or statistical simulation until they become relevant to active gameplay.

### Testing

Test deterministic output, stable sub-seeds, physical constraints, order-independent region generation, save/load compatibility, and memory/performance budgets. Procedural output should be reproducible across supported platforms to the extent required by multiplayer; serialize authoritative generated definitions where strict cross-platform floating-point determinism cannot be guaranteed.

## 8. Fidelity and performance strategy

The goal is high physical credibility with predictable performance, not maximum numerical detail for every object at every moment. Fidelity must be selected by physical scale, gameplay relevance, and error tolerance.

### Separate simulation domains

- **Orbital propagation:** analytical or high-order numerical propagation for spacecraft and celestial motion, with explicit force models and configurable perturbations.
- **Local dynamics:** fixed-step rigid-body simulation for nearby vehicles, joints, collisions, and construction.
- **Subsystem models:** power, thermal, propulsion, attitude control, communications, and resource processing update at rates appropriate to their dynamics.
- **Network simulation:** links, routing, queues, and signal propagation are event-driven or ticked at a suitable rate, not evaluated every render frame.
- **Distant universe:** compact catalog data and analytical/statistical approximations; promote objects to higher fidelity when they become relevant.
- **Rendering:** interpolates simulation state and never dictates the authoritative physics timestep.

### Accuracy and numerical stability

Use SI units, explicit reference frames, documented integrators, bounded timesteps where required, and automated tests against analytical or trusted reference cases. Select double precision for orbital and large-world state where needed. Keep local physics coordinates near the active vehicle or interaction region.

Conservation properties, integration error, collision stability, and reproducibility must be measured. "Realistic" does not mean blindly using the most expensive solver; it means choosing a model whose assumptions and error are understood.

### Performance principles

- Fixed or controlled simulation steps for dynamics that require them; decouple them from rendering frequency.
- Event-driven updates for contact windows, network state changes, subsystem mode changes, and other infrequent events.
- Adaptive update rates and fidelity based on distance, activity, and required accuracy.
- Spatial partitioning and broad-phase collision filtering.
- Multithreading only across tasks with clear ownership and deterministic boundaries.
- Data-oriented layouts and profiling before low-level optimization.
- Cache derived data such as visibility windows and link geometry with explicit invalidation.
- Avoid simulating every star, satellite subsystem, or network packet at full detail when it cannot affect gameplay.

### Fidelity tiers

A configurable fidelity policy may define:
1. **Active:** full relevant dynamics and subsystem detail near the player or during critical operations.
2. **Operational:** accurate orbital state and essential power, thermal, communication, and resource budgets for active infrastructure.
3. **Background:** analytical propagation and aggregated subsystem/network behavior for distant or unattended assets.
4. **Catalog:** static or slowly updated generated/reference records for remote systems.

Transitions between tiers must preserve state and avoid visible discontinuities. The server remains authoritative in multiplayer.

## 9. Space infrastructure systems

Communications, power, thermal control, resource processing, and distributed computing are separate simulation modules connected by explicit interfaces.

A satellite or station should be assembled from data-driven modules with declared mass properties, attachment interfaces, electrical loads/generation, heat generation/rejection, data ports, operating limits, and failure modes where enabled.

Communication links should be derived from geometry and hardware: visibility/occultation, antenna pointing and gain, frequency, bandwidth, transmit power, receiver characteristics, path loss, noise/interference abstractions, data rate, and propagation delay. Network routing, queueing, handovers, and outages should be modeled separately from the physical link.

Orbital data centers should use workload abstractions with compute throughput, memory/storage capacity, power draw, heat rejection, network transfer requirements, queueing, and task dependencies. Real ML frameworks are not required for gameplay simulation.



## 10. Hardware acceleration and adaptive compute

SpaceSim should use the performance features available on the player's machine while remaining portable across supported CPU architectures and GPU vendors. Hardware acceleration is a runtime capability, not a requirement that every build target one specific processor.

### CPU capability detection and dispatch

- Detect the actual CPU instruction-set features at runtime, including the operating system's ability to preserve and restore the required extended register state.
- On x86/x64, support a conservative baseline plus separately compiled optimized implementations where useful: SSE-family paths, AVX, AVX2, FMA3, and applicable AVX-512 subsets. Do not assume that every AVX-512 subfeature is present just because the CPU reports AVX-512.
- Keep a safe baseline implementation that can run on every supported CPU. Select optimized kernels only after checking all required CPU and OS capabilities.
- Isolate specialized instructions in dedicated translation units or compiler function multiversioning. Do not compile the entire application with an instruction-set target that would make startup fail on older CPUs.
- Add architecture-specific implementations for other supported platforms where appropriate, such as ARM NEON and SVE, with a portable fallback.
- Dispatch per computational kernel or subsystem, not with one global "fast CPU" switch. Different operations may benefit from different vector widths.
- Benchmark real workloads. AVX-512 can reduce throughput on some processors because of frequency behavior or power limits; wider vectors are not automatically faster.
- Record the selected implementation in diagnostics so users can understand which path is active.

### GPU compute

Use GPU compute for workloads that have enough parallel work to offset dispatch, synchronization, and data-transfer costs. Candidate workloads include large batches of independent particle/trajectory calculations, procedural terrain or atmosphere generation, visibility and signal-coverage analysis, and selected numerical kernels after validation.

- Prefer a backend-independent compute abstraction where practical, with Vulkan compute as the initial implementation and Direct3D 12 support aligned with the renderer roadmap.
- Keep CPU implementations for every required simulation operation so the game remains functional without a supported compute GPU.
- Avoid repeatedly copying small or frequently changing simulation state between CPU and GPU.
- Keep authoritative gameplay and network state on a clearly defined owner. GPU results used for authoritative simulation must have tested numerical error and deterministic/reproducibility rules; otherwise use GPU work for presentation, prediction, or non-authoritative acceleration.
- Use asynchronous compute and explicit synchronization only when profiling demonstrates a benefit.
- Do not assume a GPU is faster for small jobs, branch-heavy workloads, or tightly coupled rigid-body interactions.

### Job system and heterogeneous scheduling

The engine should expose a job system that can schedule work across CPU worker threads and supported accelerators without coupling simulation code to a specific vendor API. Jobs must declare dependencies, data ownership, and whether they require deterministic execution. CPU vectorization, multithreading, and GPU offload are complementary techniques, not interchangeable switches.

### Build, testing, and user control

- Ship portable baseline binaries and optional optimized CPU code paths in the same build where toolchains permit.
- Never require users to know their CPU model or manually select AVX flags.
- Provide an automatic mode and, for diagnostics/troubleshooting, a way to display or override the selected backend when safe.
- Test each optimized kernel against the baseline using correctness tolerances appropriate to the operation.
- Test startup and fallback behavior on CPUs without optional instruction sets, and test feature detection under virtual machines where exposed capabilities may differ.
- Maintain performance benchmarks for representative orbital, procedural, communication, and rendering workloads. Optimize measured bottlenecks rather than maximizing instruction-set usage for its own sake.
