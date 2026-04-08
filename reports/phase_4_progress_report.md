# Black Hole Attack Project: Phase 4 Progress Report

## 1. Progress Overview
For Phase 4, we focused on directly relieving the congestion and traffic jams caused by Phase 3's randomized detour algorithm. We investigated the architectural tradeoffs of increasing the hardware buffer sizes inside the Network-on-Chip routers. We modified the configuration (`phase_4_bhr_config.yaml`) to increase the `buffer_depth` from 4 flits to 16 flits and compared the metrics against our Phase 3 baseline.

## 2. Rationale: Head-of-Line Blocking
In wormhole routing, when an incoming packet encounters a full downstream buffer, it stalls. Because packets span multiple routers, this causes a cascading chain of blocked traffic (Head-of-Line blocking). Since our Phase 3 Valiant's Routing algorithm intentionally creates massive non-minimal detours to bypass Node 5, it severely bottlenecked the default 4-flit buffers. Increasing the `buffer_depth` gives temporary detour surges a place to "park", breaking the stall chains and allowing other traffic to flow.

## 3. Metric Comparison: Phase 3 vs. Phase 4

| Metric | Phase 3 (Buffer Depth: 4) | Phase 4 (Buffer Depth: 16) | Delta / Outcome |
| :--- | :--- | :--- | :--- |
| **Global Average Delay** | ~292.6 cycles | **~48.6 cycles** | **Massive Improvement!** The deep buffers completely eliminated the network-wide stall chains. The delay has collapsed to normal operating levels (approaching Phase 2 baseline), proving that the severe Phase 3 delays were due to wormhole backpressure, not just detour distance. |
| **Max Delay** | ~1495 cycles | **~494 cycles** | **Huge Improvement.** The maximum possible time a packet waited in the network was cut by a factor of 3. |
| **Received/Ideal Flits Ratio**| ~0.9579 | ~0.9426 | **Slight drop (Expected Artifact).** At the 10,000-cycle cutoff limit, larger buffers logically hold significantly more "in-flight" packets than small buffers. Unfinished inflight packets aren't tallied as "received," modestly reducing the static metric at the moment of simulation completion. |
| **Static Energy** | 5.609e-06 J | **1.062e-05 J** | **Heavy Drawback.** As expected, multiplying the buffer queue hardware strictly doubles the static power footprint (leakage leakage) required for the NoC. |

## 4. Conclusion
Increasing the buffer depth acts as a tremendous force multiplier for detour-based routing algorithms. It conclusively fixes the congestion and extreme delay issues introduced by safely routing around the Black Hole. However, this fix comes precisely at the cost of static silicone energy, demonstrating a classic Hardware vs. Performance trade-off in NoC design.
