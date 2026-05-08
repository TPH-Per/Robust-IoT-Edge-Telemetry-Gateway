#include "http_client.h"
#include "types.h"
#include "logger.h"
#include <curl/curl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

void *http_worker_thread(void *arg) {
    http_worker_args_t *args = (http_worker_args_t *)arg;
    CURL *curl;
    CURLcode res;

    LOG_INFO("HTTP", "HTTP worker thread started");

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (!curl) {
        LOG_FATAL("HTTP", "Failed to initialize curl");
        return NULL;
    }

    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    while (*args->running) {
        telemetry_record_t *rec = NULL;
        // Pop events with timeout
        if (queue_pop(args->event_queue, (void **)&rec, 5000) == GATEWAY_OK) {
            LOG_INFO("HTTP", "Posting event %lu to %s", rec->seq_num, args->cfg->http_event_url);

            curl_easy_setopt(curl, CURLOPT_URL, args->cfg->http_event_url);
            curl_easy_setopt(curl, CURLOPT_POSTFIELDS, (char *)rec->payload);

            res = curl_easy_perform(curl);

            if (res != CURLE_OK) {
                LOG_WARN("HTTP", "Failed to post event %lu: %s. Spooling.", 
                    rec->seq_num, curl_easy_strerror(res));
                
                if (ring_buffer_push(args->spool, rec, true) != GATEWAY_OK) {
                    LOG_ERROR("HTTP", "Spool full, dropping event %lu", rec->seq_num);
                    mem_pool_release(args->pool, rec->payload);
                    free(rec);
                }
            } else {
                long response_code;
                curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
                LOG_INFO("HTTP", "Event %lu posted, response %ld", rec->seq_num, response_code);
                mem_pool_release(args->pool, rec->payload);
                free(rec);
            }
        }

        // Periodic config sync
        static time_t last_sync = 0;
        time_t now = time(NULL);
        if (now - last_sync > 60) { // Every 60 seconds
            LOG_INFO("HTTP", "Fetching remote config from %s", args->cfg->http_config_url);
            curl_easy_setopt(curl, CURLOPT_URL, args->cfg->http_config_url);
            curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
            // In a real app, we'd use a write callback to capture the body
            // For now, we just perform the request to show it works
            res = curl_easy_perform(curl);
            if (res == CURLE_OK) {
                LOG_INFO("HTTP", "Remote config fetched successfully");
                last_sync = now;
            } else {
                LOG_WARN("HTTP", "Failed to fetch remote config: %s", curl_easy_strerror(res));
            }
        }
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();

    LOG_INFO("HTTP", "HTTP worker thread exiting");
    return NULL;
}
