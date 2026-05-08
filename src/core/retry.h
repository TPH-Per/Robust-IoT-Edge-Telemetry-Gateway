#ifndef RETRY_H
#define RETRY_H

#include <stdint.h>

typedef struct {
    uint32_t attempts;
    uint32_t base_delay_ms;
    uint32_t max_delay_ms;
} retry_state_t;

void retry_init(retry_state_t *state, uint32_t base_ms, uint32_t max_ms);
uint32_t retry_next_delay_ms(retry_state_t *state);
void retry_reset(retry_state_t *state);

#endif // RETRY_H
