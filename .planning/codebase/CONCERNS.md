# Codebase Concerns

**Analysis Date:** 2024-10-27

## Tech Debt

**Heartbeat Protocol Gap:**
- Issue: Current heartbeat uses "PING"/"PONG" strings instead of the specified 8-byte binary frame with `0x47 0x57` magic.
- Files: `src/transport/tcp_heartbeat.c`
- Impact: Non-compliance with the technical requirement for monitoring integration.
- Fix approach: Refactor `heartbeat_thread` to use a struct-based 8-byte frame.

**Retry Logic:**
- Issue: MQTT and HTTP clients use basic `sleep(5)` instead of the required "Capped exponential backoff".
- Files: `src/transport/mqtt_client.c`, `src/transport/http_client.c`
- Impact: Network storms during recovery; inefficient resource usage.
- Fix approach: Implement a shared utility for exponential backoff calculation.

**Shutdown Atomicity:**
- Issue: System uses `volatile bool running` instead of `atomic_bool` from `stdatomic.h` as suggested by the C17 plan.
- Files: `src/app/bootstrap.h`, `src/app/bootstrap.c`
- Impact: Potential race conditions during shutdown (though unlikely on x86, it violates the C17 standard preference).
- Fix approach: Switch to `atomic_bool` and `atomic_store/load`.

## Known Bugs

**MQTT Replay Logic:**
- Symptoms: Replay from spool is only attempted if `*args->connected` is true, but failure in replay immediately sets `*args->connected = false`, potentially stopping the loop prematurely or leaving records in limbo.
- Files: `src/transport/mqtt_client.c`
- Trigger: Network instability during spool replay.
- Workaround: None; requires robust state machine.

## Security Considerations

**Authentication Gaps:**
- Risk: No MQTT credentials or HTTP headers (Auth/API keys) are currently implemented.
- Files: `src/transport/mqtt_client.c`, `src/transport/http_client.c`
- Current mitigation: None.
- Recommendations: Add `mqtt_username`, `mqtt_password`, and `http_api_key` to `gateway_config_t`.

## Performance Bottlenecks

**JSON Serialization:**
- Problem: `snprintf` is used in the `collector_thread` to serialize metrics.
- Files: `src/telemetry/collector.c`
- Cause: string formatting in C can be slow at high sample rates.
- Improvement path: Consider a lightweight JSON library or manual buffer packing.

## Test Coverage Gaps

**Integration Testing:**
- What's not tested: End-to-end flow from collector to MQTT/HTTP.
- Files: `tests/integration/`
- Risk: Individual components work but the pipeline fails (e.g., memory leak between producer and consumer).
- Priority: High.

---

*Concerns audit: 2024-10-27*
