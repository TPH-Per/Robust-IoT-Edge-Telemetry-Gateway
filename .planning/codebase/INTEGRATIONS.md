# External Integrations

**Analysis Date:** 2024-10-27

## APIs & External Services

**Telemetry (MQTT):**
- MQTT Broker - Receives telemetry data.
  - SDK/Client: `paho-mqtt3c`
  - Config: `mqtt_host`, `mqtt_port`, `mqtt_topic` in `configs/gateway.ini`.

**Events & Config (HTTP):**
- Event Sink - Receives event-type telemetry via POST.
  - SDK/Client: `libcurl`
  - Config: `http_event_url` in `configs/gateway.ini`.
- Config Server - Provides remote configuration updates.
  - SDK/Client: `libcurl`
  - Config: `http_config_url` in `configs/gateway.ini`.

## Data Storage

**Databases:**
- None (Transient spooling only).

**File Storage:**
- Local Filesystem: Used for reading configuration file (`configs/gateway.ini`).

**Caching:**
- Memory-based Ring Buffer: `src/core/ring_buffer.c` used for spooling telemetry/events during network outages.

## Authentication & Identity

**Auth Provider:**
- MQTT: Currently basic connection without credentials (placeholders in `mqtt_client.c`).
- HTTP: No authentication implemented in the current skeleton.

## Monitoring & Observability

**Error Tracking:**
- Local Logging: `src/core/logger.c` writes to console/stdout.

**Logs:**
- Console-based logging with severity levels (DEBUG to FATAL).

## CI/CD & Deployment

**Hosting:**
- Target: Linux Edge Gateway / Embedded Linux.

**CI Pipeline:**
- Not detected (CMake-based build ready for CI).

## Environment Configuration

**Required env vars:**
- None detected; configuration is file-based.

**Secrets location:**
- Not applicable in current skeleton.

## Webhooks & Callbacks

**Incoming:**
- None (Gateway is a client).

**Outgoing:**
- TCP Heartbeat: `src/transport/tcp_heartbeat.c` sends periodic "PING" to a monitoring server.

---

*Integration audit: 2024-10-27*
