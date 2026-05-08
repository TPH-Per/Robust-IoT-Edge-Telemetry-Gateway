#include "http_client.h"
#include "types.h"
#include "logger.h"
#include "retry.h"
#include <curl/curl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

void *http_worker_thread(void *arg) {
    http_worker_args_t *args = (http_worker_args_t *)arg;
    CURL *curl;
    CURLcode res;
    retry_state_t retry_state;

    LOG_INFO("HTTP", "HTTP worker thread started");

    retry_init(&retry_state, 2000, 30000); // 2s base, 30s max backoff

    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();

    if (!curl) {
        LOG_FATAL("HTTP", "Failed to initialize curl");
        return NULL;
    }

    curl_easy_setopt(curl, CURLOPT_NOSIGNAL, 1L);
    curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT_MS, (long)args->cfg->http_connect_timeout_ms);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT_MS, (long)args->cfg->http_total_timeout_ms);

    while (atomic_load(args->running)) {
        telemetry_record_t *rec = NULL;
        if (queue_pop(args->event_queue, (void **)&rec, 5000) == GATEWAY_OK) {
            LOG_INFO("HTTP", "Posting event %lu to %s", rec->seq, args->cfg->http_event_url);

            curl_easy_setopt(curl, CURLOPT_URL, args->cfg->http_event_url);
            curl_easy_setopt(curl, CURLOPT_POSTFIELDS, (char *)rec->payload);

            bool success = false;
            uint32_t retries = 0;

            while (retries < args->cfg->http_max_retries && atomic_load(args->running)) {
                res = curl_easy_perform(curl);

                if (res == CURLE_OK) {
                    long response_code;
                    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &response_code);
                    if (response_code >= 200 && response_code < 300) {
                        LOG_INFO("HTTP", "Event %lu posted, response %ld", rec->seq, response_code);
                        success = true;
                        break;
                    } else if (response_code >= 500) {
                        LOG_WARN("HTTP", "Server error %ld, retrying...", response_code);
                    } else {
                        LOG_ERROR("HTTP", "Permanent failure %ld, discarding.", response_code);
                        break;
                    }
                } else {
                    LOG_WARN("HTTP", "Network error: %s, retrying...", curl_easy_strerror(res));
                }

                retries++;
                uint32_t delay = retry_next_delay_ms(&retry_state);
                usleep(delay * 1000);
            }

            if (!success) {
                LOG_WARN("HTTP", "Failed to post event %lu after %u retries. Spooling.", rec->seq, retries);
                if (ring_buffer_push(args->spool, rec, true) != GW_OK) {
                    LOG_ERROR("HTTP", "Spool full, dropping event %lu", rec->seq);
                }
            }
            
            retry_reset(&retry_state);
            mem_pool_release(args->pool, rec->payload);
            free(rec);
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
