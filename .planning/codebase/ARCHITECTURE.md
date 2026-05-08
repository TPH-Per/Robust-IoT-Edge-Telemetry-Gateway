# Architecture

**Analysis Date:** 2024-10-27

## Pattern Overview

**Overall:** Multithreaded Edge Gateway with Shared Memory Pool and Message Queuing.

**Key Characteristics:**
- **Producer-Consumer Model:** Telemetry collectors produce records; transport workers (MQTT, HTTP) consume them.
- **Resource Pooling:** Pre-allocated memory pool for message payloads to avoid heap fragmentation.
- **Resilient Transport:** In-memory spooling (Ring Buffer) for handling intermittent connectivity.

## Layers

**Application Layer:**
- Purpose: Orchestrates startup, configuration, and graceful shutdown.
- Location: `src/app/`
- Contains: `main.c`, `bootstrap.c`
- Depends on: `Core`, `Telemetry`, `Transport`, `Supervisor`

**Telemetry Layer:**
- Purpose: Collects system metrics and simulated sensor data.
- Location: `src/telemetry/`
- Contains: `collector.c`, `proc_stats.c`, `sensor_sim.c`
- Depends on: `Core`, `Common`

**Transport Layer:**
- Purpose: Handles outbound communication via various protocols.
- Location: `src/transport/`
- Contains: `mqtt_client.c`, `http_client.c`, `tcp_heartbeat.c`
- Depends on: `Core`, `Common`, `External Libraries (CURL, Paho)`

**Core Layer:**
- Purpose: Provides foundational utilities like queuing, memory management, and logging.
- Location: `src/core/`
- Contains: `mem_pool.c`, `queue.c`, `ring_buffer.c`, `logger.c`, `config.c`
- Depends on: `Common`

## Data Flow

**Telemetry Collection Flow:**

1. `collector_thread` (`src/telemetry/collector.c`) wakes up periodically.
2. Acquires a memory block from `mem_pool` (`src/core/mem_pool.c`).
3. Samples metrics from `proc_stats` and `sensor_sim`.
4. Serializes data into the acquired block.
5. Pushes a `telemetry_record_t` to the `outbound_queue`.

**MQTT Transport Flow:**

1. `mqtt_worker_thread` (`src/transport/mqtt_client.c`) pops a record from `outbound_queue`.
2. Attempts to publish via MQTT.
3. If successful, releases the memory block back to `mem_pool`.
4. If failure occurs, record is moved to the `spool` (`ring_buffer.c`).

## Key Abstractions

**Memory Pool (`mem_pool_t`):**
- Purpose: Fixed-size blocks for message payloads to ensure bounded memory usage.
- Examples: `src/core/mem_pool.c`
- Pattern: Object Pool.

**Thread-Safe Queue (`queue_t`):**
- Purpose: Blocking queue for inter-thread communication.
- Examples: `src/core/queue.c`
- Pattern: Monitor Object.

## Entry Points

**Main Entry:**
- Location: `src/app/main.c`
- Triggers: Program execution.
- Responsibilities: Init logger, handle signals, bootstrap system, enter monitor loop.

**Bootstrap:**
- Location: `src/app/bootstrap.c`
- Triggers: `main()`
- Responsibilities: Init all components (queues, pools), launch worker threads.

## Error Handling

**Strategy:** Error codes and logging.

**Patterns:**
- `gateway_error_t` enum for return values (`src/common/error_codes.h`).
- Centralized logging macro `LOG_ERROR` (`src/core/logger.h`).

## Cross-Cutting Concerns

**Logging:** Console logger with levels and component tags (`src/core/logger.c`).
**Validation:** Basic bounds checking in queues and pools.
**Authentication:** Not yet implemented (placeholders in transport).

---

*Architecture analysis: 2024-10-27*
