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
 
  #include "connectionTabbel.h"
  #include "deviceRegistry.h"

#define DEVICE_FILE "devices.txt"

static volatile sig_atomic_t running = 1;

// static i en fil = den här filens enda prototyp, inget -Wmissing-prototypes.
// unused-attributet kan tas bort när accept-loopen börjar använda funktionen.
__attribute__((unused))
static void makeNonBlocking(int fd)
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

    // static: registret är ~25 kB, för stort för att ligga på stacken
    static struct device_registry registry;
    if (registry_load(&registry, DEVICE_FILE) != 0) {
        fprintf(stderr, "kunde inte läsa %s, startar inte\n", DEVICE_FILE);
        return EXIT_FAILURE;
    }
    printf("%zu enheter inlästa från %s\n", registry.count, DEVICE_FILE);

    run_event_loop(-1, -1); // Placeholder for actual epoll_fd and listen_fd
    return 0;
}