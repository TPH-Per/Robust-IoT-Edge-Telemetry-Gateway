#include "sensor_sim.h"
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

double sensor_sim_get_temp(void) {
    static bool initialized = false;
    if (!initialized) {
        srand((unsigned int)time(NULL));
        initialized = true;
    }

    // Base temp 25C + some variation
    double base = 25.0;
    double var = (rand() % 100) / 10.0; // 0 to 10
    return base + var;
}
