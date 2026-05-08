#ifndef BOOTSTRAP_H
#define BOOTSTRAP_H

#include "config.h"
#include "queue.h"
#include "mem_pool.h"
#include "ring_buffer.h"
#include "tcp_heartbeat.h"
#include "collector.h"
#include "mqtt_client.h"
#include "http_client.h"
#include <stdbool.h>
#include <stdatomic.h>

typedef struct {
    gateway_config_t cfg;
    queue_t outbound_queue;
    queue_t event_queue;
    mem_pool_t pool;
    ring_buffer_t spool;
    atomic_bool running;
    atomic_bool mqtt_connected;
    atomic_int conn_state; // maps to conn_state_t
    runtime_metrics_t metrics;
    
    pthread_t collector_tid;
    pthread_t mqtt_tid;
    pthread_t http_tid;
    pthread_t heartbeat_tid;
    pthread_t supervisor_tid;

    collector_args_t collector_args;
    mqtt_worker_args_t mqtt_args;
    http_worker_args_t http_args;
    heartbeat_args_t heartbeat_args;
} gateway_context_t;

gateway_error_t gateway_bootstrap(gateway_context_t *ctx, const char *config_path);
void gateway_shutdown(gateway_context_t *ctx);

#endif // BOOTSTRAP_H
