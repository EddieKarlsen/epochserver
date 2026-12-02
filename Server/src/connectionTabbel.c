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

  #include "../include/connectionTabbel.h"

//att fixa nästa ggn som kodning sker
void conn_table_init(struct connection_table *table){
    (void)table; // tillfälligt, tysta -Wunused-parameter tills funktionen skrivs
}

struct client *conn_alloc(
    struct connection_table *table,
    int fd
);

void conn_free(
    struct connection_table *table,
    struct client *client
);