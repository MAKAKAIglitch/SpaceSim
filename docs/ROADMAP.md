# SpaceSim — Roadmap

> For user-visible version milestones and acceptance criteria from 0.0.1 through 1.0.0, see [RELEASE_PLAN.md](RELEASE_PLAN.md). This file tracks the underlying technical work.

This roadmap is directional. It is not a release schedule, and items are not complete until implemented, tested, and documented.

## Phase 0 — Public project foundation

- [x] Publish the repository.
- [x] Establish the project overview and initial specification.
- [x] Select MIT for project code.
- [x] Publish contribution and security guidance.
- [ ] Agree on the first architecture decisions through public discussion.
- [ ] Define coding style, test strategy, and supported compiler versions.
- [ ] Set up a minimal CMake project and CI build matrix.

## Phase 1 — Engine foundation

- [x] Application lifecycle, logging, configuration, and error handling (initial implementation).
- [x] Window and keyboard/mouse input layer (SDL3-backed, engine-facing API is SDL-independent).
- [ ] Minimal renderer using Vulkan.
- [ ] RHI boundary that can support a Direct3D 12 backend.
- [ ] Asset loading and basic resource management.
- [x] Basic event-loop diagnostics in the window title (FPS and frame interval).
- [ ] Developer UI / in-window diagnostics overlay.
- [x] Initial core and input-state unit-test source and CTest targets (build execution still needs platform validation).
- [ ] Integration-test foundation and CI build matrix.
- [ ] Verify clean builds on Windows and Linux.

## Phase 2 — Simulation foundation

- [ ] SI units and explicit unit conversions.
- [ ] Coordinate frames and transformations.
- [ ] Simulation clock and time control.
- [ ] Celestial-body data model.
- [ ] Deterministic generation core: master seed, stable sub-seeds, generator versioning.
- [ ] Generate test star systems from constrained stellar and orbital parameters.
- [ ] Prototype one procedural rocky planet and one gas giant.
- [ ] Establish multi-resolution terrain data and on-demand generation.
- [ ] Two-body orbital propagation and orbital elements.
- [ ] Tests against known analytical/reference cases.
- [ ] Camera-relative rendering and large-world precision strategy.

## Phase 3 — Earth Orbital Sandbox

This is the first major playable milestone. The goal is a coherent Earth–Moon simulation, with the Sun providing illumination, and a map-driven mission-operations workflow.

- [ ] Sun, Earth, and Moon reference data, scale strategy, rotation, illumination, and orbital motion.
- [ ] Hierarchical system/orbital map with zoom, time controls, object selection, and orbit paths.
- [ ] Object inspector for orbital state, physical properties, and subsystem status.
- [ ] Earth and Moon environment.
- [ ] Basic vehicle editor and attachment system.
- [ ] A small set of tanks, engines, and structural parts.
- [ ] Propellant consumption and thrust.
- [ ] Launch and stable-orbit gameplay.
- [ ] Orbital map and maneuver visualization integrated with object inspection.
- [ ] Local save/load, including simulation time and spacecraft state.

## Phase 4 — Spacecraft systems and communications

- [ ] Basic radio links with propagation delay and ground-station visibility.
- [ ] Radioisotope power source model with decay heat and electrical conversion.
- [ ] Deep-space probe scenario with long-duration cruise, onboard data storage, and declining available power.

The infrastructure simulation is developed incrementally. A first relay network should be small and measurable before large constellations or orbital data centers are attempted.

- [ ] Electrical power and batteries.
- [ ] Attitude control and basic onboard automation.
- [ ] Antennas, radios, and ground stations.
- [ ] Line-of-sight and celestial-body occultation.
- [ ] Relay satellites and multi-hop communication paths.
- [ ] Signal delay and configurable link-quality model.
- [ ] Antenna pointing, link budgets, frequency/bandwidth, and link margin.
- [ ] Multi-hop routing, queues, congestion, store-and-forward, and handovers.
- [ ] Player-built relay constellation and orbital internet prototype.
- [ ] Inter-satellite optical link prototype with pointing/acquisition constraints.

## Phase 5 — Multiplayer foundation

- [ ] Versioned protocol and transport layer.
- [ ] Local dedicated server process.
- [ ] LAN discovery and manual IP connection.
- [ ] Shared cooperative session.
- [ ] Authoritative server simulation and state replication.
- [ ] Join/leave and reconnect handling.
- [ ] Headless server build for Windows and Linux.

## Phase 6 — Modding and community servers

- [ ] Lua runtime and documented API.
- [ ] Data-driven parts and engine definitions.
- [ ] Mod manifests, dependencies, and compatibility checks.
- [ ] Server-side mod validation.
- [ ] Persistent world save/recovery.
- [ ] Community server configuration and administration.
- [ ] Official server deployment model, if community demand and resources justify it.

## Phase 7 — Solar System and industrial infrastructure

- [ ] Nuclear thermal and nuclear electric propulsion models with explicit engineering constraints.
- [ ] Walkable spacecraft and station interiors with compartments, hatches, collision, and interactable equipment.

- [ ] Additional planets and moons.
- [ ] Hybrid real Solar System reference catalog with procedural visual layers.
- [ ] Procedural terrain, craters, atmospheres, clouds, and surface materials.
- [ ] Atmosphere and aerodynamic models.
- [ ] Interplanetary transfers.
- [ ] Surface operations and landing systems.
- [ ] Rovers, bases, and orbital stations.
- [ ] Improved multi-body dynamics and long-duration mission support.
- [ ] Modular satellite payloads and player-designed spacecraft infrastructure.
- [ ] Orbital resource collection, depots, refineries, assembly, and servicing.
- [ ] Orbital data-center modules with compute, storage, power, and thermal budgets.
- [ ] Distributed workloads across ground and orbital compute nodes.

## Long-term direction — Interstellar space and procedural galaxy

- [ ] Hierarchical galaxy generation with coherent morphology and stellar populations.
- [ ] On-demand generation and streaming of distant star systems.
- [ ] Star-system data and navigation.
- [ ] Interstellar propulsion and travel-time model.
- [ ] Scalable simulation of distant systems using levels of detail and appropriate analytical models.
- [ ] Exploration and infrastructure beyond the Solar System.

Interstellar travel is a long-term ambition. It should be approached only after the Solar System simulation has a stable, well-tested foundation.


## Cross-cutting engineering track — Hardware acceleration

This work supports every simulation and rendering phase. It should begin with the engine foundation and expand only when representative benchmarks identify useful acceleration opportunities.

- [ ] Establish a portable CPU baseline and supported architecture/compiler matrix.
- [ ] Add runtime CPU feature detection that also verifies OS-managed vector-state support.
- [ ] Add per-kernel dispatch for optimized x86 paths (as applicable: SSE, AVX, AVX2, FMA3, and individually supported AVX-512 subsets).
- [ ] Add optimized paths for other supported CPU architectures, such as ARM NEON/SVE, where practical.
- [ ] Add correctness tests comparing every optimized kernel with its portable baseline.
- [ ] Add benchmarks for orbital propagation, procedural generation, communication geometry, and other measured hot paths.
- [ ] Add a CPU job system with clear task dependencies and data ownership.
- [ ] Prototype Vulkan compute for a workload large enough to benefit from GPU offload.
- [ ] Keep CPU fallback implementations and validate GPU numerical error and synchronization behavior.
- [ ] Add diagnostics for detected CPU/GPU capabilities and selected execution paths.
- [ ] Evaluate Direct3D 12 compute when that backend is implemented.
- [ ] Test fallback startup on machines without optional instruction sets or supported compute GPUs.

Do not enable an ISA globally just because it is available, and do not move simulation work to the GPU without profiling. The widest vector path or GPU path is accepted only when it is correct and measurably faster for its target workload.
