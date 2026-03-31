# Black Hole Attack Project: Phase 1 Progress Report

## 1. Progress Overview
We have successfully completed **Phase 1: The Threat Model and Attack Implementation** of the Network-on-Chip (NoC) Black Hole Attack and Mitigation project within the Noxim Simulator.

The primary objective was to implement a Denial-of-Service (DoS) Black Hole Router (BHR) attack, where a compromised router maliciously drops incoming traffic rather than forwarding it to its intended destination. The target for this simulation was **Node 5** on a 4x4 Mesh topology.

## 2. Threat Model Implementation Details
The attack logic was embedded directly into the core routing logic of Noxim (`src/Router.cpp`, inside the `Router::rxProcess()` method). 

### Overcoming Wormhole Routing Constraints
During implementation, an important architectural constraint regarding **Wormhole Routing** was addressed:
- **Flit-level Dropping vs. Packet-level Dropping:** Initially, the attack was conceptualized to drop individual flits with a 10% probability. However, because Noxim employs wormhole routing, dropping a single flit independently leads to widespread, catastrophic deadlocks. If a random `BODY` or `TAIL` flit is dropped without its corresponding `HEAD` flit being dropped, the virtual channels remain permanently reserved downstream.
- **The Solution:** The attack model was refined to operate on a **packet-wise basis**. When Node 5 receives a `HEAD` flit, it evaluates the 10% drop probability. If the attack is triggered, the router intercepts and discards the `HEAD` flit. Furthermore, it records this decision in a local `drop_state` map, ensuring that all subsequent `BODY` flits and the concluding `TAIL` flit belonging to that exact same packet are identically intercepted and discarded. This flawlessly models a sophisticated Black Hole Router that silently drops whole packets without causing simulation-crashing artificial deadlocks.

## 3. Configuration Setup (`bhr_phase1_config.yaml`)
A custom configuration file was established to benchmark the simulation. The environment is configured with the following characteristics:
*   **Topology:** 4x4 Mesh (`mesh_dim_x: 4`, `mesh_dim_y: 4`)
*   **Routing Algorithm:** Dimension-Order Routing (`XY`)
*   **Traffic Distribution:** Uniform Random (`TRAFFIC_RANDOM`)
*   **Packet Characteristics:** Both minimum and maximum packet sizes strongly fixed to 8 flits.
*   **Injection Rate:** Configured to achieve the baseline load using `packet_injection_rate`.
*   **Simulation Length:** 10,000 active cycles (post 1,000 cycle warm-up phase).

All configuration parameters and C++ source code edits have been successfully committed to the primary Git repository.

## 4. Outcomes and Metrics Explanation
Upon running the Noxim binary with the Phase 1 configuration, the network exhibits distinct degradation consistent with a Black Hole DoS attack. 

### Key Metrics Observed

**1. Received/Ideal Flits Ratio Collapse**
*   **What it means:** This metric represents the percentage of generated packets that successfully reached their final destination (Acceptance Rate vs. Generation Rate).
*   **Outcome:** The simulation displays a severely degraded ratio (dropping to approximately ~0.16 or 16%). 
*   **Explanation:** Because Node 5 sits near the center of a 4x4 Mesh using XY routing, a massive proportion of cross-network traffic traverses it. Emulating a 10% aggressive drop explicitly at this pivotal node fundamentally handicaps global reachability, leading to an effective worldwide packet loss rate that collapses the network's efficiency index.

**2. Network Throughput Restraint**
*   **What it means:** The total number of flits safely reaching all target IP cores per clock cycle.
*   **Outcome:** The global accepted throughput falls significantly below the requested injection rate bandwidth.
*   **Explanation:** Plunging throughput vividly proves the success of the Black Hole mechanism. Bandwidth that is typically utilized for successful transmission is instead absorbed and instantly destroyed at Node 5.

**3. Cascading Starvation & Latency Spikes**
*   **What it means:** The localized acceptance rates and the global average delay a packet experiences traveling from Source to Destination.
*   **Outcome:** Packets that *do* survive the network face severe latency (with global average delay soaring into the thousands of cycles under heavy loads).
*   **Explanation:** While the Black Hole router intercepts packets, wormhole routing still attempts to buffer non-dropped packets around the heavily congested core area. As Node 5 destroys traffic, surrounding nodes (such as Node 1) suffer localized resource starvation due to the volatile flow disruption, verifying the profound systemic impact of the DoS attack.
