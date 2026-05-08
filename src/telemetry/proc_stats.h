#ifndef PROC_STATS_H
#define PROC_STATS_H

#include <stdint.h>

typedef struct {
    double cpu_usage_pct;
    uint64_t mem_total_kb;
    uint64_t mem_free_kb;
    uint64_t proc_rss_kb;
    uint64_t proc_vmsize_kb;
    int thread_count;
} proc_stats_t;

void proc_stats_collect(proc_stats_t *stats);

#endif // PROC_STATS_H
