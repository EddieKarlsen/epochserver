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

void conn_table_init(struct connection_table *table){
    memset(table, 0, sizeof(*table));
    for ( size_t i = 0; i < sizeof(table->clients) / sizeof(table->clients[0]); i++)
    {
       table->clients[i].fd = FD_NONE;
    }
    
}



struct client *conn_alloc(struct connection_table *table, int fd
){
    for ( size_t i = 0; i < sizeof(table->clients) / sizeof(table->clients[0]); i++){
        if(table->clients[i].state == CONN_FREE){
            memset(&table->clients[i], 0, sizeof(table->clients[i]));
            table->clients[i].fd = fd;
            table->clients[i].state = CONN_ACCEPTED;
            return (&table->clients[i]);
        }
    }
    //todo deadline
    return NULL;
    
}

void conn_free(struct connection_table *table, struct client **client){
    if()
    return *client = NULL;
}
