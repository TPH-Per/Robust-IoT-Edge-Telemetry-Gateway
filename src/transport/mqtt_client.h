#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include "queue.h"
#include "mem_pool.h"
#include "ring_buffer.h"
#include "config.h"
#include <stdatomic.h>

typedef struct {
    queue_t *outbound_queue;
    ring_buffer_t *spool;
    mem_pool_t *pool;
    gateway_config_t *cfg;
    atomic_bool *running;
    atomic_bool *connected;
} mqtt_worker_args_t;

void *mqtt_worker_thread(void *arg);

#endif // MQTT_CLIENT_H
