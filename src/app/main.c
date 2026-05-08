#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include "bootstrap.h"
#include "logger.h"

static gateway_context_t g_ctx;

void signal_handler(int sig) {
    LOG_INFO("APP", "Received signal %d, shutting down...", sig);
    gateway_shutdown(&g_ctx);
    logger_destroy();
    exit(EXIT_SUCCESS);
}

int main(int argc, char *argv[]) {
    if (logger_init(NULL, LOG_LEVEL_DEBUG) != GATEWAY_OK) {
        fprintf(stderr, "Failed to initialize logger\n");
        return EXIT_FAILURE;
    }

    LOG_INFO("APP", "Robust IoT Edge Telemetry Gateway starting...");

    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    const char *config_path = (argc > 1) ? argv[1] : NULL;

    if (gateway_bootstrap(&g_ctx, config_path) != GATEWAY_OK) {
        LOG_FATAL("APP", "Failed to bootstrap gateway");
        return EXIT_FAILURE;
    }

    LOG_INFO("APP", "Gateway is running");

    while (true) {
        // Main monitor loop
        // LOG_DEBUG("APP", "System health check...");
        sleep(30);
    }

    return EXIT_SUCCESS;
}
