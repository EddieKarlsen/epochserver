#include <stdio.h>
#include <stdlib.h>
#include <bits/fcntl-linux.h>
#include <sys/epoll.h>
#include <inttypes.h>
#include <signal.h>
#include <sys/socket.h>
#include <errno.h>

struct client
{
    int fd;
    char *buf;
    size_t buf_size;
    uint16_t key;
    int tries;
    int nonceCounter;
};

#define max_clients 10
enum ClientState
{
    CLIENT_STATE_HELLO,
    CLIENT_STATE_WAITING_REQUEST,
    CLIENT_RECIVING_PAYLOAD,
    CLIENT_STATE_SENDING_PAYLOAD,
    CLIENT_STATE_DONE
};  

#define LISTEN_PORT 8080

#define PAYLOAD_BUF_SIZE 1024
enum { MAX_EVENTS = 10 };
struct epoll_event events[MAX_EVENTS];
static volatile sig_atomic_t running = 1;

void makeNonBlocking(int fd)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags == -1) {
        perror("fcntl F_GETFL");
        exit(EXIT_FAILURE);
    }
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        perror("fcntl F_SETFL");
        exit(EXIT_FAILURE);
    }
}

void receivePayload(char *buf, size_t len)
{
    for (;;){
        int n = epoll_wait(epoll_fd, events, MAX_EVENTS, -1);
        for (int i = 0; i < n; i++){
            if (events[i].data.fd) == listen_fd)
            { 
                int conn_fd = accept(listen_fd,)
            }
        }
    }

    return;
}

int main(){
    char buf[PAYLOAD_BUF_SIZE];
    size_t len = sizeof(buf);
    receivePayload(buf, len);
    return 0;
}