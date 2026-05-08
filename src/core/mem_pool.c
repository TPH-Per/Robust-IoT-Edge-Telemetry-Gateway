#include "mem_pool.h"
#include <stdlib.h>
#include <string.h>

gateway_error_t mem_pool_init(mem_pool_t *p, int num_blocks, int block_size) {
    p->buffer = calloc(num_blocks, block_size);
    if (!p->buffer) return GATEWAY_ERR_MALLOC;

    p->free_map = calloc(num_blocks, sizeof(uint8_t));
    if (!p->free_map) {
        free(p->buffer);
        return GATEWAY_ERR_MALLOC;
    }

    p->block_size = block_size;
    p->num_blocks = num_blocks;
    p->used_blocks = 0;

    pthread_mutex_init(&p->mutex, NULL);

    return GATEWAY_OK;
}

gateway_error_t mem_pool_acquire(mem_pool_t *p, void **block) {
    pthread_mutex_lock(&p->mutex);

    for (int i = 0; i < p->num_blocks; i++) {
        if (p->free_map[i] == 0) {
            p->free_map[i] = 1;
            p->used_blocks++;
            *block = (char *)p->buffer + (i * p->block_size);
            memset(*block, 0, p->block_size);
            pthread_mutex_unlock(&p->mutex);
            return GATEWAY_OK;
        }
    }

    pthread_mutex_unlock(&p->mutex);
    return GATEWAY_ERR_POOL_EXHAUSTED;
}

gateway_error_t mem_pool_release(mem_pool_t *p, void *block) {
    if (!block) return GATEWAY_ERR_INVALID_ARG;

    pthread_mutex_lock(&p->mutex);

    uintptr_t offset = (uintptr_t)block - (uintptr_t)p->buffer;
    int index = (int)(offset / p->block_size);

    if (index < 0 || index >= p->num_blocks) {
        pthread_mutex_unlock(&p->mutex);
        return GATEWAY_ERR_INVALID_ARG;
    }

    if (p->free_map[index] == 1) {
        p->free_map[index] = 0;
        p->used_blocks--;
    }

    pthread_mutex_unlock(&p->mutex);
    return GATEWAY_OK;
}

void mem_pool_destroy(mem_pool_t *p) {
    if (p->buffer) {
        free(p->buffer);
        p->buffer = NULL;
    }
    if (p->free_map) {
        free(p->free_map);
        p->free_map = NULL;
    }
    pthread_mutex_destroy(&p->mutex);
}

int mem_pool_used(mem_pool_t *p) {
    pthread_mutex_lock(&p->mutex);
    int used = p->used_blocks;
    pthread_mutex_unlock(&p->mutex);
    return used;
}
