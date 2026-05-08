cmake_minimum_required(VERSION 3.10)
project(RobustIoTGateway C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Werror")

# Include directories
include_directories(src/common)
include_directories(src/core)
include_directories(src/telemetry)
include_directories(src/transport)
include_directories(src/storage)
include_directories(src/supervisor)

# Telemetry sources
set(TELEMETRY_SOURCES
    src/telemetry/sensor_sim.c
    src/telemetry/proc_stats.c
    src/telemetry/collector.c
)

# Transport sources
set(TRANSPORT_SOURCES
    src/transport/mqtt_client.c
    src/transport/http_client.c
    src/transport/tcp_heartbeat.c
)

# App sources
set(APP_SOURCES
    src/app/bootstrap.c
    src/supervisor/metrics.c
)

# Core sources
set(CORE_SOURCES
    src/core/logger.c
    src/core/queue.c
    src/core/mem_pool.c
    src/core/ring_buffer.c
    src/core/config.c
    ${TELEMETRY_SOURCES}
    ${TRANSPORT_SOURCES}
    ${APP_SOURCES}
)

# Main executable
add_executable(iot-gateway src/app/main.c ${CORE_SOURCES})

# Libraries
find_package(Threads REQUIRED)
find_package(CURL REQUIRED)
target_link_libraries(iot-gateway Threads::Threads paho-mqtt3c ${CURL_LIBRARIES})

# Add subdirectories for tests
enable_testing()
add_subdirectory(tests/unit)
