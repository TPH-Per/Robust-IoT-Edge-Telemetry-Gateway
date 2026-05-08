#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include "types.h"
#include "constants.h"
#include <pthread.h>
#include <stdbool.h>
#include "error_codes.h"

typedef struct {
    telemetry_record_t record;
    uint8_t payload_copy[GW_MAX_PAYLOAD_BYTES];
} spool_entry_t;

typedef struct {
    spool_entry_t *entries;
    int capacity;
    int head;
    int tail;
    int size;
    pthread_mutex_t mutex;
} ring_buffer_t;

gateway_error_t ring_buffer_init(ring_buffer_t *rb, int capacity);
gateway_error_t ring_buffer_push(ring_buffer_t *rb, telemetry_record_t *rec, bool overwrite);
gateway_error_t ring_buffer_pop(ring_buffer_t *rb, telemetry_record_t *rec_out);
gateway_error_t ring_buffer_peek(ring_buffer_t *rb, telemetry_record_t *rec_out);
void ring_buffer_destroy(ring_buffer_t *rb);
int ring_buffer_size(ring_buffer_t *rb);

#endif // RING_BUFFER_H
