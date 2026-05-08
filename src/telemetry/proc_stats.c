#include "proc_stats.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

static void get_proc_self_status(uint64_t *rss, uint64_t *vmsize, int *threads) {
    FILE *f = fopen("/proc/self/status", "r");
    if (!f) return;

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "VmRSS:", 5) == 0) sscanf(line, "VmRSS: %lu", rss);
        else if (strncmp(line, "VmSize:", 6) == 0) sscanf(line, "VmSize: %lu", vmsize);
        else if (strncmp(line, "Threads:", 8) == 0) sscanf(line, "Threads: %d", threads);
    }
    fclose(f);
}

static void get_meminfo(uint64_t *total, uint64_t *free) {
    FILE *f = fopen("/proc/meminfo", "r");
    if (!f) return;

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (strncmp(line, "MemTotal:", 8) == 0) sscanf(line, "MemTotal: %lu", total);
        else if (strncmp(line, "MemFree:", 7) == 0) sscanf(line, "MemFree: %lu", free);
    }
    fclose(f);
}

static double get_cpu_usage() {
    static uint64_t last_user, last_nice, last_system, last_idle;
    uint64_t user, nice, system, idle, iowait, irq, softirq, steal, guest, guest_nice;

    FILE *f = fopen("/proc/stat", "r");
    if (!f) return 0.0;

    if (fscanf(f, "cpu %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu",
               &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal, &guest, &guest_nice) != 10) {
        fclose(f);
        return 0.0;
    }
    fclose(f);

    uint64_t prev_idle = last_idle;
    uint64_t prev_non_idle = last_user + last_nice + last_system;
    uint64_t prev_total = prev_idle + prev_non_idle;

    uint64_t curr_idle = idle + iowait;
    uint64_t curr_non_idle = user + nice + system + irq + softirq + steal;
    uint64_t curr_total = curr_idle + curr_non_idle;

    uint64_t total_d = curr_total - prev_total;
    uint64_t idle_d = curr_idle - prev_idle;

    last_user = user; last_nice = nice; last_system = system; last_idle = idle;

    if (total_d == 0) return 0.0;
    return (double)(total_d - idle_d) / (double)total_d * 100.0;
}

void proc_stats_collect(proc_stats_t *stats) {
    get_proc_self_status(&stats->proc_rss_kb, &stats->proc_vmsize_kb, &stats->thread_count);
    get_meminfo(&stats->mem_total_kb, &stats->mem_free_kb);
    stats->cpu_usage_pct = get_cpu_usage();
}
