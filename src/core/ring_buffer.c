#include "ring_buffer.h"
#include <stdlib.h>
#include <string.h>

gateway_error_t ring_buffer_init(ring_buffer_t *rb, int capacity) {
    rb->entries = malloc(sizeof(spool_entry_t) * capacity);
    if (!rb->entries) return GW_ERR_MALLOC;

    rb->capacity = capacity;
    rb->head = 0;
    rb->tail = 0;
    rb->size = 0;

    pthread_mutex_init(&rb->mutex, NULL);

    return GW_OK;
}

gateway_error_t ring_buffer_push(ring_buffer_t *rb, telemetry_record_t *rec, bool overwrite) {
    pthread_mutex_lock(&rb->mutex);

    if (rb->size == rb->capacity) {
        if (!overwrite) {
            pthread_mutex_unlock(&rb->mutex);
            return GW_ERR_SPOOL_FULL;
        }
        // Overwrite oldest (at head)
        rb->head = (rb->head + 1) % rb->capacity;
        rb->size--;
    }

    spool_entry_t *entry = &rb->entries[rb->tail];
    memcpy(&entry->record, rec, sizeof(telemetry_record_t));
    
    // Copy payload
    size_t copy_len = (rec->payload_len < GW_MAX_PAYLOAD_BYTES) ? rec->payload_len : GW_MAX_PAYLOAD_BYTES;
    memcpy(entry->payload_copy, rec->payload, copy_len);
    entry->record.payload = entry->payload_copy; // Update pointer to point to internal buffer

    rb->tail = (rb->tail + 1) % rb->capacity;
    rb->size++;

    pthread_mutex_unlock(&rb->mutex);
    return GW_OK;
}

gateway_error_t ring_buffer_pop(ring_buffer_t *rb, telemetry_record_t *rec_out) {
    pthread_mutex_lock(&rb->mutex);

    if (rb->size == 0) {
        pthread_mutex_unlock(&rb->mutex);
        return GW_ERR_QUEUE_EMPTY;
    }

    spool_entry_t *entry = &rb->entries[rb->head];
    memcpy(rec_out, &entry->record, sizeof(telemetry_record_t));
    
    rb->head = (rb->head + 1) % rb->capacity;
    rb->size--;

    pthread_mutex_unlock(&rb->mutex);
    return GW_OK;
}

gateway_error_t ring_buffer_peek(ring_buffer_t *rb, telemetry_record_t *rec_out) {
    pthread_mutex_lock(&rb->mutex);

    if (rb->size == 0) {
        pthread_mutex_unlock(&rb->mutex);
        return GW_ERR_QUEUE_EMPTY;
    }

    spool_entry_t *entry = &rb->entries[rb->head];
    memcpy(rec_out, &entry->record, sizeof(telemetry_record_t));

    pthread_mutex_unlock(&rb->mutex);
    return GW_OK;
}

void ring_buffer_destroy(ring_buffer_t *rb) {
    if (rb->entries) {
        free(rb->entries);
        rb->entries = NULL;
    }
    pthread_mutex_destroy(&rb->mutex);
}

int ring_buffer_size(ring_buffer_t *rb) {
    pthread_mutex_lock(&rb->mutex);
    int size = rb->size;
    pthread_mutex_unlock(&rb->mutex);
    return size;
}
