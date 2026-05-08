#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <time.h>
#include <stdbool.h>

typedef enum {
    TELEMETRY_TYPE_STATS = 0x01,
    TELEMETRY_TYPE_SENSOR = 0x02,
    TELEMETRY_TYPE_EVENT = 0x03,
    TELEMETRY_TYPE_CONFIG_SYNC = 0x04
} message_type_t;

typedef enum {
    PRIORITY_NORMAL = 0,
    PRIORITY_HIGH = 1
} priority_t;

typedef enum {
    SEVERITY_DEBUG,
    SEVERITY_INFO,
    SEVERITY_WARN,
    SEVERITY_ERROR,
    SEVERITY_CRITICAL
} severity_t;

typedef struct {
    uint64_t  seq;               /* monotonically increasing sequence number */
    int64_t   ts_mono_ms;        /* monotonic timestamp, milliseconds */
    int64_t   ts_wall_ms;        /* wall-clock timestamp, milliseconds */
    uint8_t   type;              /* message_type_t */
    uint8_t   priority;          /* priority_t */
    uint8_t   retry_count;       /* number of delivery attempts so far */
    uint8_t   flags;             /* bitmask: RECORD_FLAG_SPOOLED, etc. */
    char      source[32];        /* source module short name */
    char      correlation_id[32];
    uint8_t  *payload;           /* pointer into memory pool block */
    uint16_t  payload_len;
} telemetry_record_t;

typedef struct {
    /* MQTT */
    uint64_t mqtt_published;
    uint64_t mqtt_failed;
    uint64_t mqtt_replayed;
    uint64_t mqtt_reconnects;

    /* HTTP */
    uint64_t http_posted;
    uint64_t http_failed;
    uint64_t http_config_reloads;

    /* Spool */
    uint64_t spool_written;
    uint64_t spool_replayed;
    uint64_t spool_dropped;
    uint32_t spool_current_depth;

    /* Queue */
    uint32_t queue_current_depth;
    uint32_t queue_peak_depth;

    /* Memory pool */
    uint32_t pool_in_use;
    uint32_t pool_peak;
    uint32_t pool_exhaustion_events;

    /* Heartbeat */
    uint64_t hb_success;
    uint64_t hb_failed;
    uint64_t hb_reconnects;

    /* Process (from /proc) */
    uint64_t proc_rss_kb;
    uint64_t proc_vmsize_kb;
    uint32_t proc_thread_count;
    float    proc_cpu_pct;

    /* Uptime */
    int64_t  start_ts_mono_ms;
} runtime_metrics_t;

#endif // TYPES_H
