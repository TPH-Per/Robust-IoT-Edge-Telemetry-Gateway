#include "logger.h"
#include <string.h>

static FILE *g_log_file = NULL;
static log_level_t g_log_level = LOG_LEVEL_INFO;
static pthread_mutex_t g_log_mutex = PTHREAD_MUTEX_INITIALIZER;

static const char *level_to_str(log_level_t level) {
    switch (level) {
        case LOG_LEVEL_DEBUG: return "DEBUG";
        case LOG_LEVEL_INFO:  return "INFO";
        case LOG_LEVEL_WARN:  return "WARN";
        case LOG_LEVEL_ERROR: return "ERROR";
        case LOG_LEVEL_FATAL: return "FATAL";
        default: return "UNKNOWN";
    }
}

gateway_error_t logger_init(const char *file_path, log_level_t level) {
    g_log_level = level;
    if (file_path) {
        g_log_file = fopen(file_path, "a");
        if (!g_log_file) {
            return GATEWAY_ERR_IO;
        }
    }
    return GATEWAY_OK;
}

void logger_log(log_level_t level, const char *module, const char *fmt, ...) {
    if (level < g_log_level) return;

    pthread_mutex_lock(&g_log_mutex);

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char time_str[64];
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", t);

    va_list args;
    
    // Log to console
    printf("[%s] [%s] [%s] ", time_str, level_to_str(level), module);
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");

    // Log to file
    if (g_log_file) {
        fprintf(g_log_file, "[%s] [%s] [%s] ", time_str, level_to_str(level), module);
        va_start(args, fmt);
        vfprintf(g_log_file, fmt, args);
        va_end(args);
        fprintf(g_log_file, "\n");
        fflush(g_log_file);
    }

    pthread_mutex_unlock(&g_log_mutex);
}

void logger_destroy(void) {
    pthread_mutex_lock(&g_log_mutex);
    if (g_log_file) {
        fclose(g_log_file);
        g_log_file = NULL;
    }
    pthread_mutex_unlock(&g_log_mutex);
}
