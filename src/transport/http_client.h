#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H

#include "queue.h"
#include "mem_pool.h"
#include "ring_buffer.h"
#include "config.h"
#include <stdatomic.h>

typedef struct {
    queue_t *event_queue;
    ring_buffer_t *spool;
    mem_pool_t *pool;
    gateway_config_t *cfg;
    atomic_bool *running;
} http_worker_args_t;

void *http_worker_thread(void *arg);

#endif // HTTP_CLIENT_H
