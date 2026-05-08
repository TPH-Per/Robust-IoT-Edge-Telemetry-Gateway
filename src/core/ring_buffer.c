#include "ring_buffer.h"
#include <stdlib.h>

gateway_error_t ring_buffer_init(ring_buffer_t *rb, int capacity) {
    rb->buffer = malloc(sizeof(void *) * capacity);
    if (!rb->buffer) return GATEWAY_ERR_MALLOC;

    rb->capacity = capacity;
    rb->head = 0;
    rb->tail = 0;
    rb->size = 0;

    pthread_mutex_init(&rb->mutex, NULL);

    return GATEWAY_OK;
}

gateway_error_t ring_buffer_push(ring_buffer_t *rb, void *item, bool overwrite) {
    pthread_mutex_lock(&rb->mutex);

    if (rb->size == rb->capacity) {
        if (!overwrite) {
            pthread_mutex_unlock(&rb->mutex);
            return GATEWAY_ERR_QUEUE_FULL;
        }
        // Overwrite oldest (at head)
        rb->head = (rb->head + 1) % rb->capacity;
        rb->size--;
    }

    rb->buffer[rb->tail] = item;
    rb->tail = (rb->tail + 1) % rb->capacity;
    rb->size++;

    pthread_mutex_unlock(&rb->mutex);
    return GATEWAY_OK;
}

gateway_error_t ring_buffer_pop(ring_buffer_t *rb, void **item) {
    pthread_mutex_lock(&rb->mutex);

    if (rb->size == 0) {
        pthread_mutex_unlock(&rb->mutex);
        return GATEWAY_ERR_QUEUE_EMPTY;
    }

    *item = rb->buffer[rb->head];
    rb->head = (rb->head + 1) % rb->capacity;
    rb->size--;

    pthread_mutex_unlock(&rb->mutex);
    return GATEWAY_OK;
}

gateway_error_t ring_buffer_peek(ring_buffer_t *rb, void **item) {
    pthread_mutex_lock(&rb->mutex);

    if (rb->size == 0) {
        pthread_mutex_unlock(&rb->mutex);
        return GATEWAY_ERR_QUEUE_EMPTY;
    }

    *item = rb->buffer[rb->head];

    pthread_mutex_unlock(&rb->mutex);
    return GATEWAY_OK;
}

void ring_buffer_destroy(ring_buffer_t *rb) {
    if (rb->buffer) {
        free(rb->buffer);
        rb->buffer = NULL;
    }
    pthread_mutex_destroy(&rb->mutex);
}

int ring_buffer_size(ring_buffer_t *rb) {
    pthread_mutex_lock(&rb->mutex);
    int size = rb->size;
    pthread_mutex_unlock(&rb->mutex);
    return size;
}
