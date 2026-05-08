#include "ring_buffer.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdlib.h>

int main() {
    ring_buffer_t rb;
    assert(ring_buffer_init(&rb, 5) == GW_OK);

    for (int i = 0; i < 7; i++) {
        telemetry_record_t rec;
        memset(&rec, 0, sizeof(rec));
        rec.seq = i;
        char payload[32];
        snprintf(payload, sizeof(payload), "Data %d", i);
        rec.payload = (uint8_t *)payload;
        rec.payload_len = strlen(payload);

        bool overwrite = (i >= 5);
        gateway_error_t res = ring_buffer_push(&rb, &rec, overwrite);
        if (i < 5) assert(res == GW_OK);
        else assert(res == GW_OK); // Plan says it should overwrite
    }

    assert(ring_buffer_size(&rb) == 5);

    telemetry_record_t out;
    assert(ring_buffer_peek(&rb, &out) == GW_OK);
    assert(out.seq == 2); // 0, 1 were overwritten

    assert(ring_buffer_pop(&rb, &out) == GW_OK);
    assert(out.seq == 2);
    assert(ring_buffer_size(&rb) == 4);

    ring_buffer_destroy(&rb);
    printf("Ring buffer test passed\n");
    return 0;
}
