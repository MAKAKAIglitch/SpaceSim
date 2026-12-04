# System Map and Mission Operations

**Status:** proposed core gameplay interface · not implemented.

## 1. Purpose

The system map is the main strategic and operational interface of SpaceSim. Players should be able to understand where their spacecraft and infrastructure are, inspect their condition, plan trajectories, and manage missions without needing to manually search through an unstructured object list.

The map is a view of the simulation, not a separate simplified universe. Displayed positions, orbits, velocities, and predictions must come from the authoritative simulation state.

## 2. Navigation hierarchy

The map should support smooth navigation between scales:
1. Selected spacecraft or local vicinity.
2. Earth orbit and the Earth–Moon neighborhood.
3. Inner Solar System.
4. Full Solar System.
5. Eventually, interstellar and galaxy-scale navigation.

At each scale, use suitable level of detail and coordinate frames. Objects too small to render physically may use readable map symbols, but their displayed positions must remain tied to their real simulation coordinates.

## 3. Map layers

Optional layers should include:
- Celestial bodies, rotation, orbits, and reference frames.
- Player spacecraft, satellites, probes, stations, and surface assets.
- Planned trajectories, maneuver nodes, predicted positions, and encounter markers.
- Ground stations, communication links, line of sight, coverage, and signal outages.
- Resource sites, depots, industrial installations, and infrastructure networks.
- Navigation aids and mission annotations.

Layers should be independently toggled and should not require all simulation details to be visible simultaneously.

## 4. Object selection and inspector

Every simulated object has a stable identifier and an inspectable record. Selecting an object opens an inspector appropriate to its type.

Common fields:
- Name, type, owner, mission, and current status.
- Position, velocity, reference frame, and timestamp.
- Mass and relevant physical dimensions.
- Orbital elements and predicted future state where applicable.
- Power generation/storage/consumption and thermal state where applicable.
- Communications equipment, current links, data rate, delay, and next contact window.
- Current faults, warnings, and operating modes where enabled.

Specialized inspectors may expose propulsion, payload, resource production, compute workloads, or crew/interior systems. Displayed values should identify units and distinguish measured/simulated state from estimates.

## 5. Time and prediction controls

The map should provide pause, resume, time acceleration, and a way to inspect predicted positions at a selected future time. Trajectory predictions must state their assumptions and fidelity. A predicted path is not a guarantee if thrust, attitude, perturbations, or subsystem state may change.

For multiplayer, time control is subject to server authority and shared-world time-warp policy.

## 6. Mission operations

The map should eventually support:
- Create and track missions.
- Select target bodies and spacecraft.
- Plan maneuvers and transfer trajectories.
- Schedule communication contacts and data downlinks.
- Monitor satellite constellations and network health.
- Track deep-space probes and long-duration missions.
- Review historical telemetry and mission events.

The first version only needs object selection, basic orbit visualization, time controls, and a useful inspector for a small number of objects.

## 7. Performance and correctness

- Map UI reads simulation snapshots; it must not directly mutate physics state.
- Expensive trajectory predictions are calculated on demand or cached with explicit invalidation.
- Rendering updates are decoupled from physics updates.
- Stable object IDs are used across saves, networking, and UI selection.
- Large-scale coordinates use the engine's precision and reference-frame strategy.
- UI display rates can be lower than render rates for slow-changing infrastructure telemetry.

## 8. First implementation sequence

1. Show Sun, Earth, Moon, and one satellite.
2. Add selectable objects and a basic inspector.
3. Draw current orbits and predicted positions.
4. Add pause and time acceleration.
5. Add radio visibility/contact status.
6. Add optional layers and mission annotations.
7. Expand to additional bodies, fleets, and infrastructure networks.

This document defines design intent; it does not claim that a map UI has been implemented.
