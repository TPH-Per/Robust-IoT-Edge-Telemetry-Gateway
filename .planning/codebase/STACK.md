# Technology Stack

**Analysis Date:** 2024-10-27

## Languages

**Primary:**
- C (C17) - `CMAKE_C_STANDARD 17` in `CMakeLists.txt`. Used for entire gateway implementation.

## Runtime

**Environment:**
- Linux (based on use of `/proc` stats, POSIX threads, and sockets).

**Package Manager:**
- CMake 3.10+ (Build system)
- `apt` (Implicitly for dependencies like `libpaho-mqtt-dev`, `libcurl4-openssl-dev`)

## Frameworks

**Core:**
- POSIX Threads (pthreads) - Multithreading
- libcurl - HTTP client for event posting and config sync
- Paho MQTT C (libpaho-mqtt3c) - MQTT client for telemetry

**Testing:**
- Custom C-based unit tests integrated with CTest.

**Build/Dev:**
- CMake - Primary build orchestration

## Key Dependencies

**Critical:**
- `paho-mqtt3c` - Handles MQTT connectivity and protocol logic.
- `libcurl` - Handles HTTP/HTTPS communication.
- `pthreads` - Foundation for concurrent execution of gateway components.

## Configuration

**Environment:**
- Configured via `.ini` file (`configs/gateway.ini`) and command-line arguments.
- Runtime state tracked in `gateway_context_t` in `src/app/bootstrap.h`.

**Build:**
- `CMakeLists.txt` - Defines source groups, include paths, and linked libraries.

## Platform Requirements

**Development:**
- GCC or Clang with C17 support.
- CMake, Paho MQTT C, and libcurl development headers.

**Production:**
- Linux-based IoT Edge device.
- Network access for MQTT and HTTP.

---

*Stack analysis: 2024-10-27*
