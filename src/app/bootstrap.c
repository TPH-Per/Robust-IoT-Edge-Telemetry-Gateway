#include "bootstrap.h"
#include "metrics.h"
#include "logger.h"
#include <curl/curl.h>
#include <stdlib.h>

gateway_error_t gateway_bootstrap(gateway_context_t *ctx, const char *config_path) {
    if (config_load(&ctx->cfg, config_path) != GATEWAY_OK) {
        LOG_WARN("BOOT", "Failed to load config, using defaults");
    }

    if (queue_init(&ctx->outbound_queue, 100) != GATEWAY_OK) return GATEWAY_ERROR;
    if (queue_init(&ctx->event_queue, 50) != GATEWAY_OK) return GATEWAY_ERROR;
    if (mem_pool_init(&ctx->pool, ctx->cfg.pool_num_blocks, ctx->cfg.pool_block_size) != GATEWAY_OK) return GATEWAY_ERROR;
    if (ring_buffer_init(&ctx->spool, ctx->cfg.spool_capacity) != GATEWAY_OK) return GATEWAY_ERROR;

    atomic_store(&ctx->running, true);
    atomic_store(&ctx->mqtt_connected, false);
    atomic_store(&ctx->conn_state, CONN_STATE_DISCONNECTED);
    memset(&ctx->metrics, 0, sizeof(runtime_metrics_t));
    ctx->metrics.start_ts_mono_ms = time(NULL);

    curl_global_init(CURL_GLOBAL_DEFAULT);

    // Setup args
    ctx->collector_args.outbound_queue = &ctx->outbound_queue;
    ctx->collector_args.pool = &ctx->pool;
    ctx->collector_args.cfg = &ctx->cfg;
    ctx->collector_args.running = &ctx->running;

    ctx->mqtt_args.outbound_queue = &ctx->outbound_queue;
    ctx->mqtt_args.spool = &ctx->spool;
    ctx->mqtt_args.pool = &ctx->pool;
    ctx->mqtt_args.cfg = &ctx->cfg;
    ctx->mqtt_args.running = &ctx->running;
    ctx->mqtt_args.connected = &ctx->mqtt_connected;

    ctx->http_args.event_queue = &ctx->event_queue;
    ctx->http_args.spool = &ctx->spool;
    ctx->http_args.pool = &ctx->pool;
    ctx->http_args.cfg = &ctx->cfg;
    ctx->http_args.running = &ctx->running;

    ctx->heartbeat_args.cfg = &ctx->cfg;
    ctx->heartbeat_args.running = &ctx->running;
    ctx->heartbeat_args.state = (atomic_int *)&ctx->conn_state;

    // Launch threads
    pthread_create(&ctx->collector_tid, NULL, collector_thread, &ctx->collector_args);
    pthread_create(&ctx->mqtt_tid, NULL, mqtt_worker_thread, &ctx->mqtt_args);
    pthread_create(&ctx->http_tid, NULL, http_worker_thread, &ctx->http_args);
    pthread_create(&ctx->heartbeat_tid, NULL, heartbeat_thread, &ctx->heartbeat_args);
    pthread_create(&ctx->supervisor_tid, NULL, supervisor_thread, ctx);

    return GATEWAY_OK;
}

void gateway_shutdown(gateway_context_t *ctx) {
    LOG_INFO("BOOT", "Shutting down gateway...");
    ctx->running = false;
    
    queue_shutdown(&ctx->outbound_queue);
    queue_shutdown(&ctx->event_queue);

    pthread_join(ctx->collector_tid, NULL);
    pthread_join(ctx->mqtt_tid, NULL);
    pthread_join(ctx->http_tid, NULL);
    pthread_join(ctx->heartbeat_tid, NULL);
    pthread_join(ctx->supervisor_tid, NULL);

    curl_global_cleanup();

    queue_destroy(&ctx->outbound_queue);
    queue_destroy(&ctx->event_queue);
    mem_pool_destroy(&ctx->pool);
    ring_buffer_destroy(&ctx->spool);
    LOG_INFO("BOOT", "Gateway shutdown complete");
}
