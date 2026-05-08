#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>
#include <time.h>

typedef enum {
    MSG_TYPE_TELEMETRY,
    MSG_TYPE_EVENT,
    MSG_TYPE_CONFIG_SYNC
} message_type_t;

typedef enum {
    SEVERITY_DEBUG,
    SEVERITY_INFO,
    SEVERITY_WARN,
    SEVERITY_ERROR,
    SEVERITY_CRITICAL
} severity_t;

typedef struct {
    uint64_t seq_num;
    time_t timestamp;
    message_type_t type;
    severity_t severity;
    char source[32];
    void *payload;
    size_t payload_len;
    int retry_count;
    uint32_t flags;
} telemetry_record_t;

#endif // TYPES_H
