#include "config.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void config_set_defaults(gateway_config_t *cfg) {
    cfg->telemetry_interval_s = 5;
    cfg->heartbeat_interval_s = 10;
    cfg->heartbeat_timeout_s = 5;
    strncpy(cfg->mqtt_host, "localhost", sizeof(cfg->mqtt_host));
    cfg->mqtt_port = 1883;
    strncpy(cfg->mqtt_client_id, "gateway-001", sizeof(cfg->mqtt_client_id));
    strncpy(cfg->mqtt_topic, "gateway/telemetry", sizeof(cfg->mqtt_topic));
    cfg->mqtt_qos = 1;
    strncpy(cfg->http_event_url, "http://localhost:8080/event", sizeof(cfg->http_event_url));
    strncpy(cfg->http_config_url, "http://localhost:8080/config", sizeof(cfg->http_config_url));
    cfg->spool_capacity = 1000;
    cfg->pool_num_blocks = 50;
    cfg->pool_block_size = 1024;
    cfg->log_level = 1; // INFO
}

gateway_error_t config_load(gateway_config_t *cfg, const char *file_path) {
    config_set_defaults(cfg);
    if (!file_path) return GATEWAY_OK;

    FILE *f = fopen(file_path, "r");
    if (!f) return GATEWAY_ERR_IO;

    char line[512];
    while (fgets(line, sizeof(line), f)) {
        char key[256], val[256];
        if (sscanf(line, "%255[^=]=%255s", key, val) == 2) {
            if (strcmp(key, "telemetry_interval_s") == 0) cfg->telemetry_interval_s = atoi(val);
            else if (strcmp(key, "heartbeat_interval_s") == 0) cfg->heartbeat_interval_s = atoi(val);
            else if (strcmp(key, "heartbeat_timeout_s") == 0) cfg->heartbeat_timeout_s = atoi(val);
            else if (strcmp(key, "mqtt_host") == 0) strncpy(cfg->mqtt_host, val, sizeof(cfg->mqtt_host));
            else if (strcmp(key, "mqtt_port") == 0) cfg->mqtt_port = atoi(val);
            else if (strcmp(key, "mqtt_client_id") == 0) strncpy(cfg->mqtt_client_id, val, sizeof(cfg->mqtt_client_id));
            else if (strcmp(key, "mqtt_topic") == 0) strncpy(cfg->mqtt_topic, val, sizeof(cfg->mqtt_topic));
            else if (strcmp(key, "mqtt_qos") == 0) cfg->mqtt_qos = atoi(val);
            else if (strcmp(key, "http_event_url") == 0) strncpy(cfg->http_event_url, val, sizeof(cfg->http_event_url));
            else if (strcmp(key, "http_config_url") == 0) strncpy(cfg->http_config_url, val, sizeof(cfg->http_config_url));
            else if (strcmp(key, "spool_capacity") == 0) cfg->spool_capacity = atoi(val);
            else if (strcmp(key, "pool_num_blocks") == 0) cfg->pool_num_blocks = atoi(val);
            else if (strcmp(key, "pool_block_size") == 0) cfg->pool_block_size = atoi(val);
            else if (strcmp(key, "log_level") == 0) cfg->log_level = atoi(val);
        }
    }

    fclose(f);
    return GATEWAY_OK;
}
