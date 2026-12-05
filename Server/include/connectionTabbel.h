#ifndef connectionTabbel_H 
#define connectionTabbel_H

#include <stdint.h>
#include <stddef.h>
#include <time.h>
#include <sodium.h>
//globals
#define LISTEN_PORT 8080
#define PAYLOAD_BUF_SIZE 1024
#define MAX_CLIENTS 10
#define FD_NONE (-1)

enum { MAX_EVENTS = 10 };

enum ConnectionState
{
    CONN_FREE = 0,
    CONN_ACCEPTED,
    CONN_HANDSHAKE,
    CONN_ESTABLISHED,
    CONN_CLOSING,
    CONN_ERROR
};

struct device; // definieras i deviceRegistry.h

struct client
{
    int fd;
    struct device *dev; // NULL tills handskakningen lyckats
    enum ConnectionState state;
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

struct connection_table {
    struct client clients[MAX_CLIENTS];
};


void conn_table_init(struct connection_table *table);

struct client *conn_alloc(
    struct connection_table *table,
    int fd
);

void conn_free(
    struct connection_table *table,
    struct client *client
);

#endif
