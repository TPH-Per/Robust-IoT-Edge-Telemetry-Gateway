#include "retry.h"
#include <stdlib.h>
#include <math.h>

void retry_init(retry_state_t *state, uint32_t base_ms, uint32_t max_ms) {
    state->attempts = 0;
    state->base_delay_ms = base_ms;
    state->max_delay_ms = max_ms;
}

uint32_t retry_next_delay_ms(retry_state_t *state) {
    uint32_t delay = state->base_delay_ms * (uint32_t)pow(2, state->attempts);
    if (delay > state->max_delay_ms) {
        delay = state->max_delay_ms;
    } else {
        state->attempts++;
    }

    // Jitter: +/- 20%
    int32_t jitter = (int32_t)(delay * 0.2);
    if (jitter > 0) {
        delay = delay + (uint32_t)((rand() % (jitter * 2)) - jitter);
    }

    return delay;
}

void retry_reset(retry_state_t *state) {
    state->attempts = 0;
}
