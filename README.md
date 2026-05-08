# Robust IoT Edge Telemetry Gateway

A robust, reliable, and efficient IoT Edge Telemetry Gateway written in C. This gateway is designed to survive temporary network outages, maintain bounded memory usage, and provide deep self-observability on Linux systems.

## Key Features
- **Reliable Transport:** Publishes telemetry via MQTT (Paho C) and critical events via HTTP (libcurl).
- **Store-and-Forward:** Uses a bounded ring buffer to spool records during network outages.
- **Memory Discipline:** Employs a fixed-block memory pool to eliminate heap churn in the hot path.
- **TCP Heartbeat:** Maintains a custom TCP liveness channel to monitor connectivity.
- **Self-Observability:** Monitors its own resource usage (CPU, RSS, threads) using Linux `/proc`.
- **Thread Coordination:** Explicit worker model for Telemetry, MQTT, HTTP, and Heartbeat.

## Architecture
The system consists of four primary worker threads coordinated through thread-safe bounded queues:
1. **Telemetry Thread:** Samples system stats and simulated sensors.
2. **MQTT Worker:** Handles real-time telemetry publishing and spooling.
3. **HTTP Worker:** Manages event reporting and periodic configuration sync.
4. **TCP Heartbeat:** Tracks connection quality with a central server.

## Getting Started

### Dependencies
- Linux (Raspberry Pi, Ubuntu, WSL)
- CMake 3.10+
- `libmosquitto-dev` & `libpaho-mqtt-dev`
- `libcurl4-openssl-dev`
- `pthread`

### Building
```bash
mkdir build
cd build
cmake ..
make
```

### Running
```bash
./iot-gateway ../configs/gateway.ini
```

## Self-Monitoring
The gateway logs its health metrics every 30 seconds:
```text
[METRICS] RSS: 18520 KB, Threads: 6, CPU: 2.10%, Outbound Queue: 0, Spool: 0, Pool: 2/50
```

## Debugging & Profiling Journey
Detailed engineering case studies are documented in [docs/debugging-profiling-journey.md](docs/debugging-profiling-journey.md).
- **Case 1:** Resolving TCP heartbeat blocking issues.
- **Case 2:** Finding and fixing a 1MB/hour memory leak with Valgrind.
- **Case 3:** Optimizing CPU spikes during MQTT reconnection loops.

## License
MIT
