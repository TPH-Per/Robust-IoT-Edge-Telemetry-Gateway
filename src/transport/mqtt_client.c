#include "mqtt_client.h"
#include "types.h"
#include "logger.h"
#include "retry.h"
#include <MQTTClient.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

void *mqtt_worker_thread(void *arg) {
    mqtt_worker_args_t *args = (mqtt_worker_args_t *)arg;
    MQTTClient client;
    MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
    retry_state_t retry_state;
    int rc;

    LOG_INFO("MQTT", "MQTT worker thread started");

    retry_init(&retry_state, 1000, args->cfg->mqtt_reconnect_max_backoff_ms);

    char server_uri[300];
    snprintf(server_uri, sizeof(server_uri), "tcp://%s:%d", args->cfg->mqtt_host, args->cfg->mqtt_port);

    MQTTClient_create(&client, server_uri, args->cfg->mqtt_client_id,
        MQTTCLIENT_PERSISTENCE_NONE, NULL);

    conn_opts.keepAliveInterval = (int)args->cfg->mqtt_keepalive_s;
    conn_opts.cleansession = (args->cfg->mqtt_qos > 0) ? 0 : 1;

    while (atomic_load(args->running)) {
        if (!atomic_load(args->connected)) {
            LOG_INFO("MQTT", "Connecting to broker at %s...", server_uri);
            if ((rc = MQTTClient_connect(client, &conn_opts)) != MQTTCLIENT_SUCCESS) {
                uint32_t delay = retry_next_delay_ms(&retry_state);
                LOG_ERROR("MQTT", "Failed to connect, return code %d. Retrying in %u ms", rc, delay);
                usleep(delay * 1000);
                continue;
            }
            LOG_INFO("MQTT", "Connected to broker");
            atomic_store(args->connected, true);
            retry_reset(&retry_state);
        }

        telemetry_record_t *rec = NULL;
        if (queue_pop(args->outbound_queue, (void **)&rec, 1000) == GATEWAY_OK) {
            LOG_DEBUG("MQTT", "Publishing record %lu", rec->seq);

            MQTTClient_message pubmsg = MQTTClient_message_initializer;
            pubmsg.payload = rec->payload;
            pubmsg.payloadlen = (int)rec->payload_len;
            pubmsg.qos = args->cfg->mqtt_qos;
            pubmsg.retained = 0;
            MQTTClient_deliveryToken token;

            rc = MQTTClient_publishMessage(client, args->cfg->mqtt_topic_telemetry, &pubmsg, &token);
            
            if (rc == MQTTCLIENT_SUCCESS && args->cfg->mqtt_qos > 0) {
                rc = MQTTClient_waitForCompletion(client, token, 5000);
            }

            if (rc != MQTTCLIENT_SUCCESS) {
                LOG_WARN("MQTT", "Failed to publish record %lu, error %d. Spooling.", rec->seq, rc);
                atomic_store(args->connected, false);
                
                if (ring_buffer_push(args->spool, rec, true) != GW_OK) {
                    LOG_ERROR("MQTT", "Spool full, dropping record %lu", rec->seq);
                }
            } else {
                LOG_DEBUG("MQTT", "Record %lu delivered", rec->seq);
            }
            
            // Release memory pool block and free the record wrapper
            mem_pool_release(args->pool, rec->payload);
            free(rec);
        }

        // Replay from spool if connected
        if (atomic_load(args->connected) && ring_buffer_size(args->spool) > 0) {
            telemetry_record_t srec;
            if (ring_buffer_peek(args->spool, &srec) == GW_OK) {
                LOG_INFO("MQTT", "Replaying record %lu from spool", srec.seq);
                
                MQTTClient_message pubmsg = MQTTClient_message_initializer;
                pubmsg.payload = srec.payload;
                pubmsg.payloadlen = (int)srec.payload_len;
                pubmsg.qos = args->cfg->mqtt_qos;
                pubmsg.retained = 0;
                MQTTClient_deliveryToken token;

                rc = MQTTClient_publishMessage(client, args->cfg->mqtt_topic_telemetry, &pubmsg, &token);
                if (rc == MQTTCLIENT_SUCCESS && args->cfg->mqtt_qos > 0) {
                    rc = MQTTClient_waitForCompletion(client, token, 5000);
                }

                if (rc == MQTTCLIENT_SUCCESS) {
                    LOG_INFO("MQTT", "Spooled record %lu delivered", srec.seq);
                    ring_buffer_pop(args->spool, &srec);
                } else {
                    LOG_WARN("MQTT", "Failed to replay record %lu, error %d. Stopping replay.", srec.seq, rc);
                    atomic_store(args->connected, false);
                }
            }
        }
    }

    if (atomic_load(args->connected)) {
        MQTTClient_disconnect(client, 10000);
    }
    MQTTClient_destroy(&client);

    LOG_INFO("MQTT", "MQTT worker thread exiting");
    return NULL;
}
