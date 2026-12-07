#ifndef DEVICE_REGISTRY_H
#define DEVICE_REGISTRY_H

#include <stddef.h>
#include <stdint.h>
#include <time.h>
#include <sodium.h>

#define MAX_DEVICES     32
#define SHADOW_BUF_SIZE 256
#define DEVICE_NAME_LEN 32
#define DEVICE_MAC_LEN  6
#define DEVICE_PUB_LEN  crypto_box_PUBLICKEYBYTES

// Framåtdeklaration: struct client definieras i connectionTabbel.h.
// Här räcker det att veta att den finns, eftersom vi bara har en pekare.
struct client;

struct device_shadow
{
    uint8_t  reported[SHADOW_BUF_SIZE]; // senaste tillstånd enheten rapporterat
    size_t   reported_len;
    uint8_t  desired[SHADOW_BUF_SIZE];  // tillstånd servern/användaren vill ha
    size_t   desired_len;
    uint32_t version;                   // ökas vid varje ändring
    time_t   updated_at;
};

struct device
{
    uint8_t  pub[DEVICE_PUB_LEN];   // identiteten, det enda som är säkerhet
    char     name[DEVICE_NAME_LEN]; // "sensor-kok", bara för loggar
    uint8_t  mac[DEVICE_MAC_LEN];   // bara information
    uint64_t last_timestamp;        // replay-skydd för msg1, överlever anslutningen
    struct client *conn;            // NULL = offline
    struct device_shadow shadow;
};

struct device_registry
{
    // Statisk array: pekare in i den flyttas aldrig, så client->dev och
    // device->conn kan peka på varandra. Byt aldrig till realloc.
    struct device devices[MAX_DEVICES];
    size_t count;
};

void registry_init(struct device_registry *reg);

// Läser registerfilen. Formatet är en enhet per rad:
//   <pub, 64 hex-tecken>  <namn>  <mac aa:bb:cc:dd:ee:ff>
// Tomma rader och allt efter '#' ignoreras.
// Allt eller inget: vid fel är registret tomt och -1 returneras.
int registry_load(struct device_registry *reg, const char *path);

// Returnerar NULL om nyckeln är okänd.
struct device *registry_find(struct device_registry *reg,
                             const uint8_t pub[DEVICE_PUB_LEN]);

#endif
