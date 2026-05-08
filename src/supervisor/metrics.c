#include "metrics.h"
#include "logger.h"
#include "proc_stats.h"
#include <unistd.h>

void *supervisor_thread(void *arg) {
    gateway_context_t *ctx = (gateway_context_t *)arg;

    LOG_INFO("SUPERVISOR", "Supervisor thread started");

    while (ctx->running) {
        proc_stats_t stats;
        proc_stats_collect(&stats);

        LOG_INFO("METRICS", "RSS: %lu KB, Threads: %d, CPU: %.2f%%, Outbound Queue: %d, Spool: %d, Pool: %d/%d",
            stats.proc_rss_kb, stats.thread_count, stats.cpu_usage_pct,
            queue_size(&ctx->outbound_queue),
            ring_buffer_size(&ctx->spool),
            mem_pool_used(&ctx->pool), ctx->cfg.pool_num_blocks);

        sleep(30);
    }

    LOG_INFO("SUPERVISOR", "Supervisor thread exiting");
    return NULL;
}
