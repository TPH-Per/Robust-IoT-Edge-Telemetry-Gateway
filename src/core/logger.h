#ifndef LOGGER_H
#define LOGGER_H

#include <stdio.h>
#include <time.h>
#include <stdarg.h>
#include <pthread.h>
#include "error_codes.h"

typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_FATAL
} log_level_t;

gateway_error_t logger_init(const char *file_path, log_level_t level);
void logger_log(log_level_t level, const char *module, const char *fmt, ...);
void logger_destroy(void);

#define LOG_DEBUG(mod, ...) logger_log(LOG_LEVEL_DEBUG, mod, __VA_ARGS__)
#define LOG_INFO(mod, ...) logger_log(LOG_LEVEL_INFO, mod, __VA_ARGS__)
#define LOG_WARN(mod, ...) logger_log(LOG_LEVEL_WARN, mod, __VA_ARGS__)
#define LOG_ERROR(mod, ...) logger_log(LOG_LEVEL_ERROR, mod, __VA_ARGS__)
#define LOG_FATAL(mod, ...) logger_log(LOG_LEVEL_FATAL, mod, __VA_ARGS__)

#endif // LOGGER_H
