#ifndef MEM_POOL_H
#define MEM_POOL_H

#include <pthread.h>
#include <stdbool.h>
#include <stdint.h>
#include "error_codes.h"

typedef struct {
    void *buffer;
    uint8_t *free_map;
    int block_size;
    int num_blocks;
    int used_blocks;
    pthread_mutex_t mutex;
} mem_pool_t;

gateway_error_t mem_pool_init(mem_pool_t *p, int num_blocks, int block_size);
gateway_error_t mem_pool_acquire(mem_pool_t *p, void **block);
gateway_error_t mem_pool_release(mem_pool_t *p, void *block);
void mem_pool_destroy(mem_pool_t *p);
int mem_pool_used(mem_pool_t *p);

#endif // MEM_POOL_H
