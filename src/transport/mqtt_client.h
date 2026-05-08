#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include "queue.h"
#include "mem_pool.h"
#include "ring_buffer.h"
#include "config.h"

typedef struct {
    queue_t *outbound_queue;
    ring_buffer_t *spool;
    mem_pool_t *pool;
    gateway_config_t *cfg;
    volatile bool *running;
    volatile bool *connected;
} mqtt_worker_args_t;

void *mqtt_worker_thread(void *arg);

#endif // MQTT_CLIENT_H
