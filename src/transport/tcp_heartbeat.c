#include "tcp_heartbeat.h"
#include "logger.h"
#include "retry.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/epoll.h>

#define HB_MAGIC_0 0x47
#define HB_MAGIC_1 0x57
#define HB_TYPE_PING 0x01
#define HB_TYPE_PONG 0x02

typedef struct __attribute__((packed)) {
    uint8_t magic[2];
    uint8_t type;
    uint32_t seq;
    uint8_t checksum;
} hb_frame_t;

static uint8_t calculate_checksum(hb_frame_t *frame) {
    uint8_t *bytes = (uint8_t *)frame;
    uint8_t checksum = 0;
    for (int i = 0; i < 7; i++) {
        checksum ^= bytes[i];
    }
    return checksum;
}

static int set_nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) return -1;
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void *heartbeat_thread(void *arg) {
    heartbeat_args_t *args = (heartbeat_args_t *)arg;
    int sockfd = -1;
    int epollfd = -1;
    struct sockaddr_in serv_addr;
    uint32_t seq = 0;
    retry_state_t retry_state;

    LOG_INFO("HEARTBEAT", "Heartbeat thread started (Binary protocol)");

    retry_init(&retry_state, 1000, 30000);

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(args->cfg->hb_port);
    inet_pton(AF_INET, args->cfg->hb_host, &serv_addr.sin_addr);

    epollfd = epoll_create1(0);
    if (epollfd < 0) {
        LOG_FATAL("HEARTBEAT", "Failed to create epoll instance");
        return NULL;
    }

    while (atomic_load(args->running)) {
        if (atomic_load(args->state) == CONN_STATE_DISCONNECTED) {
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
                uint32_t delay = retry_next_delay_ms(&retry_state);
                LOG_ERROR("HEARTBEAT", "Connection failed, retrying in %u ms", delay);
                usleep(delay * 1000);
                continue;
            }

            struct epoll_event ev;
            ev.events = EPOLLIN | EPOLLOUT | EPOLLERR | EPOLLHUP;
            ev.data.fd = sockfd;
            epoll_ctl(epollfd, EPOLL_CTL_ADD, sockfd, &ev);
            atomic_store(args->state, CONN_STATE_CONNECTING);
        }

        struct epoll_event events[1];
        int nfds = epoll_wait(epollfd, events, 1, 5000);

        if (nfds > 0) {
            if (events[0].events & (EPOLLERR | EPOLLHUP)) {
                LOG_ERROR("HEARTBEAT", "Socket error or hangup");
                goto disconnect;
            }

            if (atomic_load(args->state) == CONN_STATE_CONNECTING && (events[0].events & EPOLLOUT)) {
                int optval;
                socklen_t optlen = sizeof(optval);
                getsockopt(sockfd, SOL_SOCKET, SO_ERROR, &optval, &optlen);
                if (optval == 0) {
                    LOG_INFO("HEARTBEAT", "Connected to server");
                    atomic_store(args->state, CONN_STATE_ONLINE);
                    retry_reset(&retry_state);
                    // Remove EPOLLOUT, keep EPOLLIN
                    struct epoll_event ev;
                    ev.events = EPOLLIN | EPOLLERR | EPOLLHUP;
                    ev.data.fd = sockfd;
                    epoll_ctl(epollfd, EPOLL_CTL_MOD, sockfd, &ev);
                } else {
                    goto disconnect;
                }
            }

            if (events[0].events & EPOLLIN) {
                hb_frame_t frame;
                int n = (int)recv(sockfd, &frame, sizeof(frame), 0);
                if (n == sizeof(frame)) {
                    if (frame.magic[0] == HB_MAGIC_0 && frame.magic[1] == HB_MAGIC_1 &&
                        frame.type == HB_TYPE_PONG && frame.checksum == calculate_checksum(&frame)) {
                        LOG_DEBUG("HEARTBEAT", "Received PONG seq=%u", frame.seq);
                        atomic_store(args->state, CONN_STATE_ONLINE);
                    } else {
                        LOG_WARN("HEARTBEAT", "Invalid frame received");
                    }
                } else if (n == 0) {
                    LOG_WARN("HEARTBEAT", "Server closed connection");
                    goto disconnect;
                }
            }
        }

        if (atomic_load(args->state) == CONN_STATE_ONLINE) {
            hb_frame_t ping;
            ping.magic[0] = HB_MAGIC_0;
            ping.magic[1] = HB_MAGIC_1;
            ping.type = HB_TYPE_PING;
            ping.seq = ++seq;
            ping.checksum = calculate_checksum(&ping);

            if (send(sockfd, &ping, sizeof(ping), 0) < 0) {
                LOG_WARN("HEARTBEAT", "Failed to send PING");
                goto disconnect;
            }
        }

        usleep(args->cfg->heartbeat_interval_ms * 1000);
        continue;

    disconnect:
        if (sockfd >= 0) {
            epoll_ctl(epollfd, EPOLL_CTL_DEL, sockfd, NULL);
            close(sockfd);
            sockfd = -1;
        }
        atomic_store(args->state, CONN_STATE_DISCONNECTED);
        uint32_t delay = retry_next_delay_ms(&retry_state);
        LOG_INFO("HEARTBEAT", "Disconnected. Reconnecting in %u ms", delay);
        usleep(delay * 1000);
    }

    if (sockfd >= 0) close(sockfd);
    if (epollfd >= 0) close(epollfd);
    LOG_INFO("HEARTBEAT", "Heartbeat thread exiting");
    return NULL;
}
