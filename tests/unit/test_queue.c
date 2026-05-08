#include "queue.h"
#include <stdio.h>
#include <assert.h>
#include <pthread.h>
#include <unistd.h>

void *producer(void *arg) {
    queue_t *q = (queue_t *)arg;
    for (int i = 0; i < 10; i++) {
        int *val = malloc(sizeof(int));
        *val = i;
        assert(queue_push(q, val, 1000) == GATEWAY_OK);
        printf("Pushed %d\n", i);
    }
    return NULL;
}

void *consumer(void *arg) {
    queue_t *q = (queue_t *)arg;
    for (int i = 0; i < 10; i++) {
        int *val;
        assert(queue_pop(q, (void **)&val, 1000) == GATEWAY_OK);
        printf("Popped %d\n", *val);
        free(val);
    }
    return NULL;
}

int main() {
    queue_t q;
    assert(queue_init(&q, 5) == GATEWAY_OK);

    pthread_t pt, ct;
    pthread_create(&pt, NULL, producer, &q);
    pthread_create(&ct, NULL, consumer, &q);

    pthread_join(pt, NULL);
    pthread_join(ct, NULL);

    queue_destroy(&q);
    printf("Queue test passed\n");
    return 0;
}
