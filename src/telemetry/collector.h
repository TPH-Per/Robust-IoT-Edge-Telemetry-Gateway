#ifndef COLLECTOR_H
#define COLLECTOR_H

#include "queue.h"
#include "mem_pool.h"
#include "config.h"
#include <stdatomic.h>

typedef struct {
    queue_t *outbound_queue;
    mem_pool_t *pool;
    gateway_config_t *cfg;
    atomic_bool *running;
} collector_args_t;

void *collector_thread(void *arg);

#endif // COLLECTOR_H
