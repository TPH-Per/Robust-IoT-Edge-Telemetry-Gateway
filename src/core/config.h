#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>
#include "error_codes.h"

typedef struct {
    int telemetry_interval_s;
    int heartbeat_interval_s;
    int heartbeat_timeout_s;
    char mqtt_host[256];
    int mqtt_port;
    char mqtt_client_id[64];
    char mqtt_topic[256];
    int mqtt_qos;
    char http_event_url[256];
    char http_config_url[256];
    int spool_capacity;
    int pool_num_blocks;
    int pool_block_size;
    int log_level;
} gateway_config_t;

gateway_error_t config_load(gateway_config_t *cfg, const char *file_path);
void config_set_defaults(gateway_config_t *cfg);

#endif // CONFIG_H
