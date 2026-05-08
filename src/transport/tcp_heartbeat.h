#ifndef TCP_HEARTBEAT_H
#define TCP_HEARTBEAT_H

#include "config.h"
#include <stdbool.h>

typedef enum {
    CONN_STATE_DISCONNECTED,
    CONN_STATE_CONNECTING,
    CONN_STATE_ONLINE,
    CONN_STATE_SUSPECT,
    CONN_STATE_DEGRADED
} conn_state_t;

typedef struct {
    gateway_config_t *cfg;
    volatile bool *running;
    volatile conn_state_t *state;
} heartbeat_args_t;

void *heartbeat_thread(void *arg);

#endif // TCP_HEARTBEAT_H
