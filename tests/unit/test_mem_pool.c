#include "mem_pool.h"
#include <stdio.h>
#include <assert.h>

int main() {
    mem_pool_t p;
    assert(mem_pool_init(&p, 3, 128) == GW_OK);

    void *b1, *b2, *b3, *b4;
    assert(mem_pool_acquire(&p, &b1) == GW_OK);
    assert(mem_pool_acquire(&p, &b2) == GW_OK);
    assert(mem_pool_acquire(&p, &b3) == GW_OK);
    assert(mem_pool_acquire(&p, &b4) == GW_ERR_POOL_EXHAUSTED);

    assert(mem_pool_used(&p) == 3);

    assert(mem_pool_release(&p, b2) == GW_OK);
    assert(mem_pool_used(&p) == 2);

    assert(mem_pool_acquire(&p, &b4) == GW_OK);
    assert(b4 == b2); // Reused the same block

    mem_pool_destroy(&p);
    printf("Memory pool test passed\n");
    return 0;
}
