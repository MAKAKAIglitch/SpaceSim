# SpaceSim — Architecture

**Status:** proposed architecture · decisions may change through public discussion and documented review.

This document describes boundaries and constraints to preserve while the codebase is still small. It does not lock the project into specific third-party libraries.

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
