#include "queue.h"
#include <stdlib.h>
#include <time.h>
#include <errno.h>

gateway_error_t queue_init(queue_t *q, int capacity) {
    q->buffer = malloc(sizeof(void *) * capacity);
    if (!q->buffer) return GATEWAY_ERR_MALLOC;

    q->capacity = capacity;
    q->head = 0;
    q->tail = 0;
    q->size = 0;
    q->shutdown = false;

    pthread_mutex_init(&q->mutex, NULL);
    pthread_cond_init(&q->cond_not_empty, NULL);
    pthread_cond_init(&q->cond_not_full, NULL);

    return GATEWAY_OK;
}

gateway_error_t queue_push(queue_t *q, void *item, int timeout_ms) {
    pthread_mutex_lock(&q->mutex);

    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += timeout_ms / 1000;
    ts.tv_nsec += (timeout_ms % 1000) * 1000000;
    if (ts.tv_nsec >= 1000000000) {
        ts.tv_sec++;
        ts.tv_nsec -= 1000000000;
    }

    while (q->size == q->capacity && !q->shutdown) {
        if (timeout_ms < 0) {
            pthread_cond_wait(&q->cond_not_full, &q->mutex);
        } else {
            int res = pthread_cond_timedwait(&q->cond_not_full, &q->mutex, &ts);
            if (res == ETIMEDOUT) {
                pthread_mutex_unlock(&q->mutex);
                return GATEWAY_ERR_TIMEOUT;
            }
        }
    }

    if (q->shutdown) {
        pthread_mutex_unlock(&q->mutex);
        return GATEWAY_ERR_SHUTDOWN;
    }

    q->buffer[q->tail] = item;
    q->tail = (q->tail + 1) % q->capacity;
    q->size++;

    pthread_cond_signal(&q->cond_not_empty);
    pthread_mutex_unlock(&q->mutex);

    return GATEWAY_OK;
}

gateway_error_t queue_pop(queue_t *q, void **item, int timeout_ms) {
    pthread_mutex_lock(&q->mutex);

    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += timeout_ms / 1000;
    ts.tv_nsec += (timeout_ms % 1000) * 1000000;
    if (ts.tv_nsec >= 1000000000) {
        ts.tv_sec++;
        ts.tv_nsec -= 1000000000;
    }

    while (q->size == 0 && !q->shutdown) {
        if (timeout_ms < 0) {
            pthread_cond_wait(&q->cond_not_empty, &q->mutex);
        } else {
            int res = pthread_cond_timedwait(&q->cond_not_empty, &q->mutex, &ts);
            if (res == ETIMEDOUT) {
                pthread_mutex_unlock(&q->mutex);
                return GATEWAY_ERR_TIMEOUT;
            }
        }
    }

    if (q->size == 0 && q->shutdown) {
        pthread_mutex_unlock(&q->mutex);
        return GATEWAY_ERR_SHUTDOWN;
    }

    *item = q->buffer[q->head];
    q->head = (q->head + 1) % q->capacity;
    q->size--;

    pthread_cond_signal(&q->cond_not_full);
    pthread_mutex_unlock(&q->mutex);

    return GATEWAY_OK;
}

void queue_shutdown(queue_t *q) {
    pthread_mutex_lock(&q->mutex);
    q->shutdown = true;
    pthread_cond_broadcast(&q->cond_not_empty);
    pthread_cond_broadcast(&q->cond_not_full);
    pthread_mutex_unlock(&q->mutex);
}

void queue_destroy(queue_t *q) {
    if (q->buffer) {
        free(q->buffer);
        q->buffer = NULL;
    }
    pthread_mutex_destroy(&q->mutex);
    pthread_cond_destroy(&q->cond_not_empty);
    pthread_cond_destroy(&q->cond_not_full);
}

int queue_size(queue_t *q) {
    pthread_mutex_lock(&q->mutex);
    int size = q->size;
    pthread_mutex_unlock(&q->mutex);
    return size;
}
