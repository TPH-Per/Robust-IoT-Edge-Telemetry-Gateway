#ifndef ERROR_CODES_H
#define ERROR_CODES_H

typedef enum {
    GW_OK                  = 0,
    GW_ERR_GENERIC         = -1,
    GW_ERR_NULL_ARG        = -2,
    GW_ERR_INVALID_ARG     = -3,
    GW_ERR_TIMEOUT         = -4,
    GW_ERR_QUEUE_FULL      = -5,
    GW_ERR_QUEUE_EMPTY     = -6,
    GW_ERR_POOL_EXHAUSTED  = -7,
    GW_ERR_SPOOL_FULL      = -8,
    GW_ERR_MQTT_CONNECT    = -9,
    GW_ERR_MQTT_PUBLISH    = -10,
    GW_ERR_HTTP_CONNECT    = -11,
    GW_ERR_HTTP_REQUEST    = -12,
    GW_ERR_TCP_CONNECT     = -13,
    GW_ERR_TCP_SEND        = -14,
    GW_ERR_TCP_RECV        = -15,
    GW_ERR_CONFIG_INVALID  = -16,
    GW_ERR_CONFIG_PARSE    = -17,
    GW_ERR_PROC_READ       = -18,
    GW_ERR_THREAD_CREATE   = -19,
    GW_ERR_SHUTDOWN        = -20,
} gw_error_t;

// Compatibility typedef
typedef gw_error_t gateway_error_t;

#endif // ERROR_CODES_H
