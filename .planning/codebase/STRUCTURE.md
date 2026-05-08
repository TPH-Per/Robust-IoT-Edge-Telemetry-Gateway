# Codebase Structure

**Analysis Date:** 2024-10-27

## Directory Layout

```
lamlaicuocdoilan2/
├── configs/            # Configuration files (.ini)
├── docs/               # Documentation
├── scripts/            # Utility scripts (testing, setup)
├── src/                # Source code
│   ├── app/            # Application entry and bootstrap
│   ├── common/         # Shared types and error codes
│   ├── core/           # Low-level primitives (queue, pool, logger)
│   ├── supervisor/     # System health and metrics
│   ├── telemetry/      # Data collection logic
│   └── transport/      # Network clients (MQTT, HTTP, Heartbeat)
├── tests/              # Test suites
│   ├── unit/           # Component unit tests
│   └── integration/    # System-wide tests
└── CMakeLists.txt      # Build configuration
```

## Directory Purposes

**src/core:**
- Purpose: Infrastructure primitives used throughout the application.
- Contains: Thread-safe data structures and system utilities.
- Key files: `queue.c`, `mem_pool.c`, `ring_buffer.c`, `logger.c`.

**src/telemetry:**
- Purpose: Data acquisition from various sources.
- Contains: Logic for reading /proc and simulating sensors.
- Key files: `collector.c`, `proc_stats.c`.

**src/transport:**
- Purpose: Communication with external brokers and servers.
- Contains: MQTT and HTTP client implementations.
- Key files: `mqtt_client.c`, `http_client.c`, `tcp_heartbeat.c`.

## Key File Locations

**Entry Points:**
- `src/app/main.c`: Standard application entry point.
- `src/app/bootstrap.c`: Component lifecycle management.

**Configuration:**
- `configs/gateway.ini`: System configuration parameters.
- `src/core/config.c`: Configuration parser.

**Core Logic:**
- `src/telemetry/collector.c`: Main telemetry collection loop.
- `src/transport/mqtt_client.c`: Telemetry delivery worker.

**Testing:**
- `tests/unit/test_queue.c`: Example unit test for core primitives.

## Naming Conventions

**Files:**
- Lowercase with underscores: `mem_pool.c`, `http_client.h`.

**Directories:**
- Lowercase: `core`, `transport`.

## Where to Add New Code

**New Feature (e.g., Modbus Collector):**
- Primary code: `src/telemetry/modbus_collector.c`
- Tests: `tests/unit/test_modbus.c`

**New Transport (e.g., CoAP):**
- Implementation: `src/transport/coap_client.c`

**Utilities:**
- Shared helpers: `src/core/utils.c` (if created).

## Special Directories

**build/:**
- Purpose: CMake build artifacts.
- Generated: Yes
- Committed: No

---

*Structure analysis: 2024-10-27*
