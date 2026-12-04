# Space Infrastructure Simulation

**Status:** proposed gameplay and simulation design · not implemented.

## 1. Design goal

SpaceSim treats infrastructure as a working, interconnected system. A satellite is not merely a model with a coverage radius: it has an orbit, attitude, power budget, thermal limits, antennas, hardware capabilities, failures, and network relationships.

Players should be able to design and deploy their own satellites and stations, configure their functions, and observe measurable consequences.

## 2. Communications and relay networks

Supported node types should include spacecraft, relay satellites, ground stations, surface terminals, orbital stations, and eventually interplanetary communication nodes.

A link can depend on:
- Geometric line of sight and occultation by planets, moons, and other bodies.
- Antenna pointing, field of view, gain pattern, polarization, and tracking capability.
- Frequency band, bandwidth, transmit power, receiver sensitivity, noise temperature, and coding/modulation profile.
- Free-space path loss, atmospheric attenuation where applicable, interference, and link margin.
- Data rate, error rate or a suitable abstraction, propagation delay, and contact windows.
- Available electrical power, thermal state, and hardware operating limits.

Network behavior should include routing, store-and-forward, queueing, packet loss or retransmission abstractions, handovers, congestion, link outages, and end-to-end latency. Laser inter-satellite links should require suitable pointing, acquisition, and tracking rather than acting as unlimited invisible connections.

A Starlink-like constellation is a possible player-built network: players choose orbital planes, altitudes, inclinations, satellite count, ground gateways, and inter-satellite links. Coverage and capacity emerge from the resulting geometry and hardware, rather than being granted automatically.

## 3. Player-built satellites and payloads

Satellites should be assembled from data-driven modules, including:
- Bus/frame, propulsion, attitude-control actuators, sensors, and onboard computer.
- Solar arrays, batteries, power conditioning, and distribution.
- Thermal radiators, heat pipes, insulation, heaters, and thermal interfaces.
- RF antennas, transceivers, optical terminals, navigation payloads, and relay equipment.
- Scientific instruments, cameras, telescopes, communications payloads, and computing modules.
- Docking, robotic interfaces, servicing tools, and deployable structures where supported.

Mass, dimensions, inertia, power draw, heat generation, pointing accuracy, reliability, and data throughput should come from module definitions and their configuration. Payloads should have explicit operating modes and resource requirements.

## 4. Orbital industry and resource collection

Long-term infrastructure may include robotic collectors, orbital refineries, depots, assembly platforms, repair stations, and surface-to-orbit logistics.

Resource extraction must be tied to a location, resource distribution, equipment capability, power, storage, and transfer logistics. Processing creates outputs with mass and energy costs. Transport requires actual vehicles and propellant or another modeled transport system.

The first version can use abstracted production cycles, but inputs, outputs, throughput, storage limits, and power/thermal costs must remain visible and consistent.

## 5. Orbital data centers and distributed computing

A data-center station is a functional spacecraft installation, not just a decorative building. Its modules may include compute units, memory/storage, networking, power conversion, batteries, solar arrays, radiators, thermal control, shielding, and maintenance systems.

The simulation can model compute capacity as workload throughput and resource consumption without running real neural-network training or large language models. Example workloads include route planning, telemetry analysis, scientific processing, weather prediction, image analysis, and autonomous guidance.

A distributed workload may be split across multiple orbital and ground data centers. Completion time and reliability can depend on:
- Compute capacity and accelerator availability.
- Data location, transfer volume, bandwidth, congestion, and propagation delay.
- Power availability, thermal throttling, and equipment health.
- Workload dependencies, scheduling, queueing, and node outages.

Neural-network architecture may be represented as a graph of layers or compute tasks with configurable compute, memory, and data-transfer requirements. The game should simulate deployment and execution costs, not require actual ML frameworks or pretend to reproduce the training quality of a real model.

## 6. Power and thermal coupling

Power and heat are shared constraints across all infrastructure:
- Solar generation depends on array area, orientation, illumination, distance from the star, and degradation.
- Batteries have capacity, charge/discharge limits, efficiency, and aging where enabled.
- Loads have operating modes, priorities, and power demand.
- Equipment converts a portion of consumed electrical power into heat.
- Radiator performance depends on area, temperature, emissivity, orientation, and environmental view factors at the selected fidelity.
- Thermal limits may throttle or shut down equipment.

This makes orbital data centers and high-power transmitters require deliberate engineering rather than unlimited operation.

## 7. Deep-space probes and long-duration power

Deep-space probes should be able to operate autonomously for long periods with limited communications windows and substantial signal propagation delay. A Voyager-inspired mission profile can demonstrate long-duration cruise, scheduled science observations, onboard data storage, antenna pointing, ground-station contact windows, and gradual degradation of available electrical power.

Radioisotope power systems should be modeled as a distinct power-generation technology:
- Thermal output follows the selected isotope's decay model and half-life.
- Electrical output depends on conversion efficiency and system condition.
- Waste heat and thermal rejection remain part of the spacecraft thermal budget.
- Available power declines over mission time; subsystem loads may need scheduling or shutdown.
- The fidelity level and isotope data source must be documented.

This is a generic deep-space probe capability. Any named historical mission should use appropriately sourced public mission data and must not imply that a simplified gameplay model is an exact engineering reconstruction.

## 8. Data-driven extensibility

Parts, payloads, communication profiles, compute modules, and industrial equipment should be defined through versioned data files and exposed to Lua through a controlled API. Mods should be able to add new equipment classes without native C++ for ordinary content.

Each module definition should declare units, mass properties, attachment interfaces, resource ports, power and thermal characteristics, operating limits, and compatibility.

## 9. Development order

1. Build a single satellite with orbit, attitude, power, and one radio.
2. Implement ground-station visibility, line of sight, link budget approximation, and signal delay.
3. Add two relay satellites and route data through a multi-hop network.
4. Add constellation coverage analysis and orbital internet handovers.
5. Add modular satellite construction and additional payloads.
6. Add resource collection, depots, servicing, and orbital assembly.
7. Add compute modules, data-center power/thermal budgets, and distributed workloads.

These are long-term design goals. The first playable prototype should implement only a small, testable subset.
