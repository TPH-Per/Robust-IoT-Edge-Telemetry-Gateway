# Roadmap - Robust IoT Edge Telemetry Gateway

## Vision
Transform the C skeleton into a production-ready, C17-compliant IoT Edge Telemetry Gateway with robust error handling, binary heartbeat protocols, and verified stability.

## 18 Sections of Requirements
1.  **Project Overview:** Robust IoT Gateway in C.
2.  **Architecture:** Producer-Consumer with shared memory pool.
3.  **C17 Compliance:** Use of `stdatomic.h` and modern C standards.
4.  **Memory Management:** Fixed-block pool for message payloads.
5.  **Thread Coordination:** Thread-safe blocking queues.
6.  **Storage:** Ring buffer for store-and-forward spooling.
7.  **MQTT Transport:** Paho-based, with credentials and state machine.
8.  **HTTP Transport:** Libcurl-based, for events and config.
9.  **Heartbeat Protocol:** 8-byte binary frame with `0x47 0x57` magic.
10. **Retry Strategy:** Capped exponential backoff for all transports.
11. **Security:** MQTT username/password and HTTP API keys.
12. **Performance:** Optimized JSON serialization and Linux metrics collection.
13. **Observability:** Self-monitoring of CPU, RSS, and thread health.
14. **Error Handling:** Standardized `gateway_error_t` codes.
15. **Lifecycle:** Atomic shutdown and graceful bootstrap.
16. **Build System:** CMake and Docker-based environment.
17. **Testing:** Integration tests and Valgrind leak detection.
18. **Documentation:** Full README with engineering narrative.

## Phases

### Phase 1: Standards & Foundation
- **Goal:** C17 compliance and core type definitions.
- **Requirements:** [C17-01, CORE-01]
- **Plans:** 1 plan

### Phase 2: Resilient Core
- **Goal:** Robust Memory Pool, Queue, and Ring Buffer.
- **Requirements:** [CORE-02, CORE-03, CORE-04]
- **Plans:** 1 plan

### Phase 3: Resilient MQTT Transport
- **Goal:** MQTT with backoff, auth, and stable replay.
- **Requirements:** [TRANS-MQTT-01, TRANS-MQTT-02]
- **Plans:** 1 plan

### Phase 4: Resilient HTTP Transport
- **Goal:** HTTP with backoff and API keys.
- **Requirements:** [TRANS-HTTP-01, TRANS-HTTP-02]
- **Plans:** 1 plan

### Phase 5: Custom Binary Heartbeat
- **Goal:** Implement the binary heartbeat protocol.
- **Requirements:** [HB-01, HB-02]
- **Plans:** 1 plan

### Phase 6: Edge Observability
- **Goal:** Linux proc metrics and logging.
- **Requirements:** [OBS-01, OBS-02]
- **Plans:** 1 plan

### Phase 7: Robust Lifecycle
- **Goal:** Atomic shutdown and bootstrap coordination.
- **Requirements:** [LIFE-01, LIFE-02]
- **Plans:** 1 plan

### Phase 8: Stability & Performance
- **Goal:** Integration testing and Valgrind validation.
- **Requirements:** [TEST-01, TEST-02]
- **Plans:** 1 plan

### Phase 9: Documentation & Ship
- **Goal:** Final README and debugging narrative.
- **Requirements:** [DOCS-01, DOCS-02]
- **Plans:** 1 plan
