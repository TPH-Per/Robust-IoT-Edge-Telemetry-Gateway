#ifndef QUEUE_H
#define QUEUE_H

#include <pthread.h>
#include <stdbool.h>
#include "error_codes.h"

typedef struct {
    void **buffer;
    int capacity;
    int head;
    int tail;
    int size;
    bool shutdown;
    pthread_mutex_t mutex;
    pthread_cond_t cond_not_empty;
    pthread_cond_t cond_not_full;
} queue_t;

gateway_error_t queue_init(queue_t *q, int capacity);
gateway_error_t queue_push(queue_t *q, void *item, int timeout_ms);
gateway_error_t queue_pop(queue_t *q, void **item, int timeout_ms);
void queue_shutdown(queue_t *q);
void queue_destroy(queue_t *q);
int queue_size(queue_t *q);

#endif // QUEUE_H
