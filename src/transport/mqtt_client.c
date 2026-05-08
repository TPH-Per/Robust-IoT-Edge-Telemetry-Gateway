#include "mqtt_client.h"
#include "types.h"
#include "logger.h"
#include <MQTTClient.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

void *mqtt_worker_thread(void *arg) {
    mqtt_worker_args_t *args = (mqtt_worker_args_t *)arg;
    MQTTClient client;
    MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
    int rc;

    LOG_INFO("MQTT", "MQTT worker thread started");

    char server_uri[300];
    snprintf(server_uri, sizeof(server_uri), "tcp://%s:%d", args->cfg->mqtt_host, args->cfg->mqtt_port);

    MQTTClient_create(&client, server_uri, args->cfg->mqtt_client_id,
        MQTTCLIENT_PERSISTENCE_NONE, NULL);

    conn_opts.keepAliveInterval = 20;
    conn_opts.cleansession = 1;

    while (*args->running) {
        if (!*args->connected) {
            LOG_INFO("MQTT", "Connecting to broker at %s...", server_uri);
            if ((rc = MQTTClient_connect(client, &conn_opts)) != MQTTCLIENT_SUCCESS) {
                LOG_ERROR("MQTT", "Failed to connect, return code %d", rc);
                sleep(5); // Wait before retry
                continue;
            }
            LOG_INFO("MQTT", "Connected to broker");
            *args->connected = true;
        }

        telemetry_record_t *rec = NULL;
        if (queue_pop(args->outbound_queue, (void **)&rec, 1000) == GATEWAY_OK) {
            LOG_DEBUG("MQTT", "Publishing record %lu", rec->seq_num);

            MQTTClient_message pubmsg = MQTTClient_message_initializer;
            pubmsg.payload = rec->payload;
            pubmsg.payloadlen = (int)rec->payload_len;
            pubmsg.qos = args->cfg->mqtt_qos;
            pubmsg.retained = 0;
            MQTTClient_deliveryToken token;

            rc = MQTTClient_publishMessage(client, args->cfg->mqtt_topic, &pubmsg, &token);
            
            if (rc == MQTTCLIENT_SUCCESS) {
                // Wait for delivery if QoS > 0
                if (args->cfg->mqtt_qos > 0) {
                    rc = MQTTClient_waitForCompletion(client, token, 5000);
                }
            }

            if (rc != MQTTCLIENT_SUCCESS) {
                LOG_WARN("MQTT", "Failed to publish record %lu, error %d. Spooling.", rec->seq_num, rc);
                *args->connected = false; // Assume connection issue
                
                // Push to spool
                if (ring_buffer_push(args->spool, rec, true) != GATEWAY_OK) {
                    LOG_ERROR("MQTT", "Spool full, dropping record %lu", rec->seq_num);
                    mem_pool_release(args->pool, rec->payload);
                    free(rec);
                }
            } else {
                LOG_DEBUG("MQTT", "Record %lu delivered", rec->seq_num);
                mem_pool_release(args->pool, rec->payload);
                free(rec);
            }
        }

        // Replay from spool if connected
        if (*args->connected && ring_buffer_size(args->spool) > 0) {
            telemetry_record_t *srec = NULL;
            if (ring_buffer_peek(args->spool, (void **)&srec) == GATEWAY_OK) {
                LOG_INFO("MQTT", "Replaying record %lu from spool", srec->seq_num);
                
                MQTTClient_message pubmsg = MQTTClient_message_initializer;
                pubmsg.payload = srec->payload;
                pubmsg.payloadlen = (int)srec->payload_len;
                pubmsg.qos = args->cfg->mqtt_qos;
                pubmsg.retained = 0;
                MQTTClient_deliveryToken token;

                rc = MQTTClient_publishMessage(client, args->cfg->mqtt_topic, &pubmsg, &token);
                if (rc == MQTTCLIENT_SUCCESS) {
                    if (args->cfg->mqtt_qos > 0) {
                        rc = MQTTClient_waitForCompletion(client, token, 5000);
                    }
                }

                if (rc == MQTTCLIENT_SUCCESS) {
                    LOG_INFO("MQTT", "Spooled record %lu delivered", srec->seq_num);
                    ring_buffer_pop(args->spool, (void **)&srec);
                    mem_pool_release(args->pool, srec->payload);
                    free(srec);
                } else {
                    LOG_WARN("MQTT", "Failed to replay record %lu, stopping replay", srec->seq_num);
                    *args->connected = false;
                }
            }
        }
    }

    if (*args->connected) {
        MQTTClient_disconnect(client, 10000);
    }
    MQTTClient_destroy(&client);

    LOG_INFO("MQTT", "MQTT worker thread exiting");
    return NULL;
}
