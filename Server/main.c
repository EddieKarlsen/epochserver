  #include <errno.h>
  #include <fcntl.h>
  #include <inttypes.h>
  #include <signal.h>
  #include <sodium.h>
  #include <stdint.h>
  #include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <sys/epoll.h>
  #include <sys/socket.h>
  #include <time.h>
  #include <unistd.h>

//globals
#define LISTEN_PORT 8080
#define PAYLOAD_BUF_SIZE 1024
#define MAX_CLIENTS 10
enum { MAX_EVENTS = 10 };

enum ClientState
{
    CLIENT_STATE_HELLO,
    CLIENT_STATE_WAITING_REQUEST,
    CLIENT_STATE_FLUSH_AND_CLOSE,
    CLIENT_ERROR_CODE
};  
struct client
{
    int fd;
    enum ClientState state;
    time_t deadline;
    uint8_t rx_buf[PAYLOAD_BUF_SIZE];
    size_t rx_buf_len;

    uint8_t tx_buf[PAYLOAD_BUF_SIZE];
    size_t tx_buf_len;
    size_t tx_sent;
    
    uint8_t rx_key[crypto_kx_SESSIONKEYBYTES];
    uint8_t tx_key[crypto_kx_SESSIONKEYBYTES];
    uint64_t rx_nonce;
    uint64_t tx_nonce;

    int error_code;
};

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

  static void run_event_loop(int epoll_fd, int listen_fd)
  {
      struct epoll_event events[MAX_EVENTS];

      while (running) {
          int n = epoll_wait(epoll_fd, events, MAX_EVENTS, 1000);
          if (n < 0) {
              if (errno == EINTR) {
                  continue;
              }
              perror("epoll_wait");
              return;
          }

          for (int i = 0; i < n; i++) {
              if (events[i].data.fd == listen_fd) {
                  int conn_fd = accept(listen_fd, NULL, NULL);
                    if (conn_fd >= MAX_CLIENTS) {
                      perror("Too many clients");
                      close(conn_fd);
                      continue;
                  }
                    if (conn_fd < 0) {
                      if (errno != EAGAIN) {
                          perror("accept");
                      }
                      continue;
                  }

                    if (conn_fd == CLIENT_STATE_FLUSH_AND_CLOSE) {
                      perror("Client terminated connection");
                      close(conn_fd);
                      continue;
                  close(conn_fd); /* tillfälligt */
              }
          }
      }
  }

int main(void){
    //sodium check/init
      if (sodium_init() < 0){
      fprintf(stderr, "sodium_init failed\n");
      return EXIT_FAILURE;
    }

    char buf[PAYLOAD_BUF_SIZE];
    size_t len = sizeof(buf);
    run_event_loop(-1, -1); // Placeholder for actual epoll_fd and listen_fd
    return 0;
}