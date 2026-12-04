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
│   └── CelestialBodies/
├── Game/
│   ├── Construction/
│   ├── Vehicles/
│   ├── Missions/
│   ├── World/
│   └── UI/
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

Before adding a third-party library, contributors should check:

1. The upstream repository and official release source.
2. License and compatibility with the MIT-licensed project.
3. Recent maintenance and issue/PR activity.
4. Supported compilers, operating systems, and architectures.
5. Known security advisories and unresolved high-impact bugs.
6. Whether the dependency is necessary and whether a smaller alternative exists.

Record dependencies and their licenses in a central third-party notice before shipping them. Do not vendor binaries from unverified sources.

Potential libraries mentioned in discussions are candidates only until reviewed and accepted.

## 6. Architecture decision records

Significant choices should be recorded as short Architecture Decision Records (ADRs) under `docs/decisions/` once decisions begin to stabilize.

Each ADR should contain:

- Context and problem.
- Options considered.
- Decision and rationale.
- Consequences and migration implications.
- Date and status (proposed, accepted, superseded).

Open questions should be discussed publicly before they become expensive implementation constraints.
