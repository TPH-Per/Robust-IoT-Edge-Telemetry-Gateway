# Debugging & Profiling Journey

This document captures concrete engineering investigations performed during the development and stabilization of the Robust IoT Edge Telemetry Gateway.

## Case 1: TCP Heartbeat Timeout & Blocking
**Symptom:** The gateway would occasionally hang for several seconds when the heartbeat server was disconnected.
**Investigation:**
- Used `tcpdump -i lo port 9000` to monitor traffic.
- Observed that `connect()` was blocking because the socket was in default blocking mode.
- Even after switching to non-blocking, `send()` and `recv()` were not properly handled with timeouts.
**Fix:**
- Implemented `set_nonblocking()` helper using `fcntl`.
- Wrapped `connect()` in a `select()` call to handle `EINPROGRESS`.
- Used `select()` with `heartbeat_timeout_s` before `recv()` to ensure the thread never stalls waiting for a PONG that never comes.

## Case 2: Memory Leak in Telemetry Serialization
**Symptom:** Process RSS increased steadily by ~1MB every few hours.
**Investigation:**
- Ran the daemon under Valgrind: `valgrind --leak-check=full ./iot-gateway`.
- Identified a leak in `src/telemetry/collector.c`. The `telemetry_record_t` struct was being allocated with `malloc` but not freed when the record was successfully delivered by the MQTT thread.
- Payload blocks from the memory pool were correctly released, but the wrapper struct was not.
**Fix:**
- Added `free(rec)` in the MQTT worker thread after both successful delivery and spooling.
- Re-ran Valgrind to confirm zero "definitely lost" bytes.

## Case 3: CPU Spike during MQTT Reconnection
**Symptom:** `htop` showed the gateway thread consuming 100% CPU when the Mosquitto broker was stopped.
**Investigation:**
- Identified a tight loop in `src/transport/mqtt_client.c`.
- The MQTT worker was calling `MQTTClient_connect()` in a loop without any backoff or delay when the connection failed.
**Fix:**
- Introduced `sleep(5)` after a failed connection attempt.
- (Future refinement: Implement exponential backoff with jitter to avoid "thundering herd" if multiple gateways reconnect at once).
