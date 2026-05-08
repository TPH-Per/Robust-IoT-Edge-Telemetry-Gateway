#include "tcp_heartbeat.h"
#include "logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>

static int set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void *heartbeat_thread(void *arg) {
    heartbeat_args_t *args = (heartbeat_args_t *)arg;
    int sockfd = -1;
    struct sockaddr_in serv_addr;
    char ping[] = "PING";
    char pong[8];

    LOG_INFO("HEARTBEAT", "Heartbeat thread started");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(9000); // Default port for demo
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    while (*args->running) {
        if (*args->state == CONN_STATE_DISCONNECTED) {
            LOG_INFO("HEARTBEAT", "Connecting to heartbeat server...");
            sockfd = socket(AF_INET, SOCK_STREAM, 0);
            if (sockfd < 0) {
                sleep(5);
                continue;
            }
            set_nonblocking(sockfd);

            int res = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
            if (res < 0 && errno != EINPROGRESS) {
                close(sockfd);
                sockfd = -1;
                sleep(5);
                continue;
            }
            *args->state = CONN_STATE_CONNECTING;
        }

        if (*args->state == CONN_STATE_CONNECTING) {
            fd_set writefds;
            FD_ZERO(&writefds);
            FD_SET(sockfd, &writefds);
            struct timeval tv = {5, 0};
            int res = select(sockfd + 1, NULL, &writefds, NULL, &tv);
            if (res > 0) {
                int optval;
                socklen_t optlen = sizeof(optval);
                getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &optval, &optlen);
                if (optval == 0) {
                    LOG_INFO("HEARTBEAT", "Connected to heartbeat server");
                    *args->state = CONN_STATE_ONLINE;
                } else {
                    LOG_ERROR("HEARTBEAT", "Connection failed: %s", strerror(optval));
                    close(sockfd);
                    sockfd = -1;
                    *args->state = CONN_STATE_DISCONNECTED;
                    sleep(5);
                    continue;
                }
            } else {
                LOG_WARN("HEARTBEAT", "Connection timeout");
                close(sockfd);
                sockfd = -1;
                *args->state = CONN_STATE_DISCONNECTED;
                sleep(5);
                continue;
            }
        }

        if (*args->state == CONN_STATE_ONLINE) {
            // Send PING
            if (send(sockfd, ping, strlen(ping), 0) < 0) {
                LOG_WARN("HEARTBEAT", "Failed to send PING");
                close(sockfd);
                sockfd = -1;
                *args->state = CONN_STATE_DISCONNECTED;
                continue;
            }

            // Wait for PONG
            fd_set readfds;
            FD_ZERO(&readfds);
            FD_SET(sockfd, &readfds);
            struct timeval tv = {args->cfg->heartbeat_timeout_s, 0};
            int res = select(sockfd + 1, &readfds, NULL, NULL, &tv);
            if (res > 0) {
                int n = recv(sockfd, pong, sizeof(pong) - 1, 0);
                if (n > 0) {
                    pong[n] = '\0';
                    if (strncmp(pong, "PONG", 4) == 0) {
                        LOG_DEBUG("HEARTBEAT", "Received PONG");
                    }
                } else {
                    LOG_WARN("HEARTBEAT", "Server closed connection");
                    close(sockfd);
                    sockfd = -1;
                    *args->state = CONN_STATE_DISCONNECTED;
                }
            } else {
                LOG_WARN("HEARTBEAT", "PONG timeout");
                *args->state = CONN_STATE_SUSPECT;
            }
        }

        sleep(args->cfg->heartbeat_interval_s);
    }

    if (sockfd >= 0) close(sockfd);
    LOG_INFO("HEARTBEAT", "Heartbeat thread exiting");
    return NULL;
}
