#include "metrics.h"
#include "logger.h"
#include "proc_stats.h"
#include <unistd.h>
#include <string.h>

void *supervisor_thread(void *arg) {
    gateway_context_t *ctx = (gateway_context_t *)arg;

    LOG_INFO("SUPERVISOR", "Supervisor thread started");

    while (atomic_load(&ctx->running)) {
        proc_stats_t stats;
        proc_stats_collect(&stats);

        // Update context metrics
        ctx->metrics.proc_rss_kb = stats.proc_rss_kb;
        ctx->metrics.proc_vmsize_kb = stats.proc_vmsize_kb;
        ctx->metrics.proc_thread_count = (uint32_t)stats.thread_count;
        ctx->metrics.proc_cpu_pct = (float)stats.cpu_usage_pct;
        
        ctx->metrics.queue_current_depth = (uint32_t)queue_size(&ctx->outbound_queue);
        ctx->metrics.spool_current_depth = (uint32_t)ring_buffer_size(&ctx->spool);
        ctx->metrics.pool_in_use = (uint32_t)mem_pool_used(&ctx->pool);

        LOG_INFO("METRICS", "RSS: %lu KB, Threads: %u, CPU: %.2f%%, Outbound Queue: %u, Spool: %u, Pool: %u/%u",
            ctx->metrics.proc_rss_kb, ctx->metrics.proc_thread_count, ctx->metrics.proc_cpu_pct,
            ctx->metrics.queue_current_depth,
            ctx->metrics.spool_current_depth,
            ctx->metrics.pool_in_use, ctx->cfg.pool_num_blocks);

        sleep(30);
    }

    LOG_INFO("SUPERVISOR", "Supervisor thread exiting");
    return NULL;
}
