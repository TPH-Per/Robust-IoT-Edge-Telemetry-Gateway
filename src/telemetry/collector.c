#include "collector.h"
#include "sensor_sim.h"
#include "proc_stats.h"
#include "types.h"
#include "logger.h"
#include <unistd.h>
#include <stdio.h>
#include <string.h>

void *collector_thread(void *arg) {
    collector_args_t *args = (collector_args_t *)arg;
    uint64_t seq = 0;

    LOG_INFO("TELEMETRY", "Collector thread started");

    while (atomic_load(args->running)) {
        proc_stats_t stats;
        proc_stats_collect(&stats);
        double temp = sensor_sim_get_temp();

        void *block = NULL;
        if (mem_pool_acquire(args->pool, &block) == GATEWAY_OK) {
            telemetry_record_t *rec = (telemetry_record_t *)malloc(sizeof(telemetry_record_t));
            if (rec) {
                rec->seq_num = ++seq;
                rec->timestamp = time(NULL);
                rec->type = MSG_TYPE_TELEMETRY;
                rec->severity = SEVERITY_INFO;
                strncpy(rec->source, "collector", sizeof(rec->source));
                
                // Serialize to JSON in the pool block
                snprintf((char *)block, args->pool->block_size,
                    "{\"device_id\":\"%s\",\"seq\":%lu,\"ts\":%ld,\"temp\":%.2f,\"cpu\":%.2f,\"mem_free\":%lu,\"rss\":%lu}",
                    args->cfg->mqtt_client_id, rec->seq_num, rec->timestamp, temp, 
                    stats.cpu_usage_pct, stats.mem_free_kb, stats.proc_rss_kb);
                
                rec->payload = block;
                rec->payload_len = strlen((char *)block);
                rec->retry_count = 0;
                rec->flags = 0;

                if (queue_push(args->outbound_queue, rec, 1000) != GATEWAY_OK) {
                    LOG_WARN("TELEMETRY", "Outbound queue full, dropping record %lu", rec->seq_num);
                    mem_pool_release(args->pool, block);
                    free(rec);
                }
            } else {
                mem_pool_release(args->pool, block);
            }
        } else {
            LOG_WARN("TELEMETRY", "Memory pool exhausted, skipping sample");
        }

        sleep(args->cfg->telemetry_interval_s);
    }

    LOG_INFO("TELEMETRY", "Collector thread exiting");
    return NULL;
}
