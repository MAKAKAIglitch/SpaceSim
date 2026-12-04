# SpaceSim — Project Specification

**Status:** living design document · **Stage:** concept / pre-alpha

This document records the current direction of SpaceSim. It distinguishes project goals from implementation decisions that still need research.

## 1. Product vision

SpaceSim is an open-source spaceflight simulation and game. Its central experience is designing spacecraft, operating missions, and building a space infrastructure that behaves as a connected system.

The project takes inspiration from the engineering depth and sandbox structure of Kerbal Space Program, with additional depth in orbital operations, communications, navigation, spacecraft systems, and multiplayer cooperation.

The game should be approachable enough to experiment with, while allowing players to understand and work with meaningful engineering constraints.

## 2. Core pillars

### 2.1 Vehicle engineering

The construction system should support modular launch vehicles and spacecraft. Planned properties include:

- Part mass, dimensions, attachment nodes, and structural limits.
- Propellant tanks, engine types, feed systems, and fuel mixtures.
- Thrust, specific impulse, throttle limits, and engine operating conditions.
- Staging, separation, fairings, payloads, and deployment mechanisms.
- Center of mass, center of thrust, inertia, and stability.
- Electrical power, batteries, thermal behavior, and communications equipment.
- Failures and reliability as optional or configurable simulation layers.

Parts should be data-driven where practical. Lua should extend behavior through a documented API rather than requiring arbitrary native code for ordinary content.

### 2.2 Flight and orbital mechanics

The simulation should cover launches, orbital insertion, orbit changes, rendezvous, docking, atmospheric entry, descent, landing, transfers between planets and moons, and perturbations or multi-body effects at an appropriate level of fidelity.

Long-term propulsion families may include chemical, electric, nuclear thermal, and nuclear electric propulsion. Each must have a distinct physical model and explicit mass, energy, propellant, thermal, and operating constraints. Radioisotope power systems are separate from propulsion: radioactive decay supplies heat that can be converted into electricity, but does not directly produce thrust.

The simulation should use explicit units and well-defined reference frames. SI units are the default internal convention. Precision requirements must be considered separately for orbital state, local rigid-body simulation, and rendering.

Physical credibility and performance are joint requirements. The engine should use appropriate models and update rates for each domain: high-fidelity dynamics for active vehicles and critical operations; efficient analytical or reduced-order models for distant and unattended objects; event-driven updates for infrequent events such as contact windows and subsystem mode changes. Rendering frequency must not determine the physics timestep. Accuracy, numerical stability, conservation behavior, and performance budgets must be measured with automated tests and profiling. The project should not promise maximum fidelity for every object at all times, which would be computationally wasteful and physically unnecessary.

### 2.3 Spacecraft systems

Spacecraft are intended to be more than external models. Long-term, suitably designed crewed vehicles and stations should have traversable interiors: compartments, corridors, equipment, hatches, airlocks, and interactable onboard systems. Interior layout should correspond to the vehicle's modular construction and remain consistent with its mass, power, thermal, and life-support systems where those systems are simulated. Walking inside a spacecraft is a later gameplay layer; it is not part of the first orbital prototype.

Propulsion options may eventually include chemical, electric, nuclear thermal, and nuclear electric systems, each with distinct engineering constraints and operating characteristics. Radioisotope power systems are power sources, not propulsion engines: their thermal/electrical output should be modeled separately from nuclear propulsion. Advanced systems are long-term goals and must be introduced with documented physical assumptions and validation.


Planned systems include propulsion and propellant management, electrical generation and distribution, thermal control, attitude determination and control, onboard computers and automation, sensors and navigation, communications equipment, and payloads.

The depth of each subsystem can be configurable so players can choose between a lighter experience and a more demanding simulation.

Long-term, crewed spacecraft and stations should support traversable interiors. Interior compartments, corridors, hatches, airlocks, and interactable equipment should correspond to the vehicle's actual modular design. Interior movement and collision are a local gameplay simulation domain; they must remain connected to the same spacecraft mass, power, thermal, and other subsystem state. Walkable interiors are not required for the first orbital prototype.

### 2.4 Communications and infrastructure

Communications are a first-class gameplay and simulation system, not a cosmetic range indicator.

The long-term model should be able to account for:

- Line of sight and occultation by celestial bodies.
- Ground stations, antennas, relay satellites, and spacecraft radios.
- Antenna orientation and gain.
- Transmit power, frequency bands, receiver sensitivity, and data rate.
- Signal delay over distance.
- Coverage windows and handovers between stations or relays.
- Communication blackouts when no valid path exists.

The first implementation can use a simplified, documented link model. More detailed link budgets can be introduced incrementally.

Long-term communications gameplay includes player-designed relay constellations, Starlink-like orbital internet, inter-satellite RF and optical links, ground gateways, routing, queues, congestion, handovers, store-and-forward, and end-to-end latency. Coverage and capacity must emerge from orbital geometry and equipment rather than an arbitrary coverage-radius statistic.

Deep-space probes should support long-duration autonomous operation, onboard data storage, scheduled observations, delayed radio communication, and limited ground-station contact windows. A Voyager-inspired probe scenario can demonstrate these systems together with a radioisotope power source whose available electrical output gradually declines over mission time. This is a generic gameplay capability, not a claim to reproduce a historical spacecraft's exact engineering design.

### 2.5 Player-built space infrastructure

Players should be able to design and operate their own satellites and orbital installations from modular, data-driven components. Planned infrastructure includes:
- Communications and navigation satellites, relay constellations, optical terminals, and ground gateways.
- Robotic collectors, resource depots, orbital refineries, assembly platforms, repair and servicing stations.
- Power-generation and storage systems, thermal-control equipment, and radiators.
- Orbital data centers with compute, memory/storage, networking, power, and heat-rejection modules.
- Distributed computing networks that can schedule workloads across ground and orbital facilities.

Infrastructure modules should have meaningful mass, power demand/generation, heat, throughput, storage, pointing and operating limits, and reliability where enabled. Industrial production should have explicit inputs, outputs, throughput, energy costs, and logistics.

Data-center gameplay can simulate compute workloads without running real neural-network frameworks. Neural-network-like workloads may be represented as graphs of tasks/layers with compute, memory, and data-transfer requirements. Their execution depends on available accelerators, network latency/bandwidth, power, thermal limits, and node availability.

### 2.6 Procedural universe

Procedural generation is a core world-building system. SpaceSim should create distinctive planets, moons, star systems, and eventually a structured galaxy from reproducible seeds.

The visual and physical design should be scientifically inspired:
- Rocky planets may have recognizable real-world analogues while receiving distinct procedural geography, craters, surface materials, and atmospheres.
- Gas giants may have generated bands, storms, rings, and moons.
- Star systems should be generated from constrained stellar and orbital parameters rather than arbitrary random placement.
- Galaxy-scale generation should create coherent morphology and stellar populations, not a uniform random cloud.
- The known Solar System may combine curated astronomical reference data with procedural visual layers; generated fictional worlds must be clearly distinguished from exact real-world data.

A master seed, stable sub-seeds, and explicit generator versions must make worlds reproducible. The same seed and generator version should produce the same generated definitions regardless of loading order or thread scheduling. Saves and multiplayer sessions must record generator and content versions.

The universe must be streamed hierarchically. Distant stars and systems remain compact records; detailed planets and terrain are generated on demand with level of detail and caching. The game must not fully simulate the entire galaxy at all times.

### 2.7 Celestial bodies and exploration

The initial world target is the complete Solar System, developed in stages: Earth and the Moon first, then other planets and moons, atmospheres, surfaces, orbital environments, landing sites, interplanetary navigation, stations, bases, surface vehicles, and long-duration infrastructure.

Interstellar travel and a larger galaxy are long-term goals, not requirements for the first playable release. The world model should avoid assumptions that make this expansion impossible.

## 3. Multiplayer and networking

Multiplayer is a foundational architectural requirement, even if it is not part of the first prototype.

### Supported play styles

- **Single-player:** a local world that does not require an account or internet connection.
- **Cooperative sessions:** friends work together in a shared session.
- **Persistent worlds:** long-running worlds that continue to exist between player sessions.

### Connection methods

- **LAN:** local server discovery and direct connection without an external service.
- **Internet:** direct or server-mediated connections, depending on the hosting environment.
- **Dedicated server:** a headless server process that can run independently of the graphical client.

### Server ecosystem

The intended ecosystem includes official servers maintained by the project and community/private servers operated by players or groups. Server operators should be able to configure their worlds, install compatible server-side content, and manage access.

The network protocol should not depend on a proprietary platform account or storefront. LAN play must remain possible without an internet connection.

### Networking principles

- The server is authoritative for shared-world state.
- Clients send player intent and commands; the server validates and simulates authoritative changes.
- The protocol is versioned.
- Simulation state, visual presentation, and transient effects are replicated at appropriate rates.
- Interpolation and prediction are used where they improve responsiveness without changing authoritative outcomes.
- Long-running worlds need persistence, migration/versioning, and recovery strategies.
- Mod compatibility is checked before a client joins a modded server.

Time acceleration is a major multiplayer design problem. The project must define shared time-warp rules, pause behavior, catch-up, and handling of players or vehicles that need different simulation detail before persistent multiplayer is considered complete.

## 4. Modding

Lua is the intended scripting language for gameplay extensions and automation.

Planned modding capabilities include parts, engines, propellants, spacecraft configuration, mission and scenario definitions, onboard automation and control logic, user interface extensions, supported celestial-body data, server rules, and approved gameplay extensions.

The mod API must be versioned and documented. Scripts should run in a controlled environment with explicit permissions and resource limits. A mod should not automatically receive unrestricted filesystem, process, or network access.

Native C++ plugins may be considered later, but they require a separate compatibility and security policy.

## 5. Technology direction

| Area | Current direction | Status |
| --- | --- | --- |
| Language | C++20 baseline | Intended |
| Build | CMake | Intended |
| Graphics | Vulkan first, Direct3D 12 additional backend | Intended |
| Rendering | Backend-independent RHI | Proposed architecture |
| World generation | Seeded, deterministic procedural systems and planets; hierarchical galaxy generation | Foundational design goal |
| Platforms | Windows first; Linux-compatible architecture | Goal |
| Scripting | Lua | Intended |
| Multiplayer | Shared LAN/internet protocol | Required design goal |
| Servers | Dedicated, official, community, and private | Required design goal |
| License | MIT | Selected for project code |

Specific libraries are not yet locked in. Every dependency must be reviewed for license compatibility, maintenance activity, supported platforms, known security issues, and suitability for the actual requirements.

## 6. Open-source and governance goals

SpaceSim is developed in public. Anyone should be able to read and fork the source, open issues and propose features, submit pull requests, improve documentation and tests, discuss technical decisions, and build compatible mods and community servers.

All contributions are reviewed for correctness, maintainability, compatibility, licensing, and project direction. A pull request is welcome even when the proposed approach may need changes.

The project uses the MIT License for its code. Third-party dependencies and future assets retain their own licenses, which must be recorded clearly.

## 7. Non-goals for the first playable milestone

The first playable milestone does not need the entire galaxy or a complete procedural galaxy generator, full real-world engineering fidelity for every subsystem, persistent online worlds, a public server directory or account service, a complete in-game mod browser, or every planned graphics backend.

The first goal is a small, technically sound vertical slice that proves the core architecture.

## 8. First vertical-slice target — Earth Orbital Sandbox

The first major playable target is a polished, coherent Earth–Moon simulation, with the Sun providing illumination and the gravitational/reference context needed for the initial scene. The first release should focus on a small number of systems implemented well rather than a broad but shallow Solar System.

The system map is a primary interface, not a decorative secondary screen. Players should be able to navigate from the Earth–Moon neighborhood toward the wider Solar System, select any known object, inspect its state, and see its orbit or trajectory.

A useful first vertical slice should eventually demonstrate:

1. Sun, Earth, and Moon with coherent reference data, scale strategy, rotation, illumination, and orbital motion.
2. A hierarchical map with zoom, time controls, object selection, orbit paths, and predicted positions.
3. At least one controllable satellite with inspectable orbital state and basic subsystem status.
4. An object inspector showing identity/type, reference frame, position, velocity, orbital elements, mass, power state, and available equipment data.
5. A minimal launch/vehicle workflow or a predefined satellite deployment scenario.
6. Basic ground-station visibility and a simple radio link with propagation delay.
7. Save/load of the local world, including simulation time and spacecraft state.
8. Automated tests for units, coordinate transforms, time handling, and orbital calculations.

The first slice does not require walkable interiors, nuclear propulsion, a complete radio-frequency engineering model, full Solar System surface exploration, or multiplayer. These remain architectural and roadmap goals.

This is a target for planning, not a claim that these features are implemented.


## 9. Hardware utilization and adaptive acceleration

SpaceSim should make effective use of the hardware available on each player's computer without excluding older or lower-power systems. Performance features are detected at runtime and selected automatically; unsupported instructions or APIs are never executed.

### CPU

The engine should provide a portable baseline and optimized code paths selected per workload. On x86/x64, candidate paths include SSE, AVX, AVX2, FMA3, and individually detected AVX-512 subsets. Detection must include OS support for saving/restoring extended vector state, not just CPU feature bits. Other supported CPU architectures should use their appropriate vector facilities, such as ARM NEON or SVE, when available.

The application must not require AVX2, FMA3, or AVX-512 to launch. Optimized code must be isolated so the baseline remains runnable on CPUs without those features. Wider vector instructions should be benchmarked on actual workloads; the widest available ISA is not necessarily the fastest on every processor.

### GPU

The engine should be able to offload suitable parallel workloads to a supported GPU, initially through the planned Vulkan path and later through the Direct3D 12 backend where appropriate. Candidate tasks include large batches of independent calculations and selected procedural or visibility workloads. CPU implementations remain available as a fallback. GPU offload must account for transfer and synchronization costs and must not compromise authoritative simulation correctness or multiplayer consistency.

### Scheduling and diagnostics

A job system should coordinate CPU threads and accelerators based on task dependencies, data ownership, workload size, and determinism requirements. The game should expose diagnostics showing detected capabilities and the implementation selected for important kernels. An automatic mode is the default; safe overrides may be provided for troubleshooting and benchmarking.

The goal is to use the fastest measured implementation that is correct on the current hardware—not to enable every instruction set indiscriminately. Correctness tests, fallback tests, cross-architecture builds, and representative performance benchmarks are required.
