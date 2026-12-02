#include <stdio.h>
#include <string.h>

#include "../include/deviceRegistry.h"

#define LINE_MAX_LEN 256
#define PUB_HEX_LEN  (DEVICE_PUB_LEN * 2)
#define MAC_STR_LEN  17 // "aa:bb:cc:dd:ee:ff"

void registry_init(struct device_registry *reg)
{
    memset(reg, 0, sizeof(*reg));
}

struct device *registry_find(struct device_registry *reg,
                             const uint8_t pub[DEVICE_PUB_LEN])
{
    // Linjär sökning räcker för några tiotal enheter. Nyckeln är publik,
    // så jämförelsen behöver inte vara konstant i tid.
    for (size_t i = 0; i < reg->count; i++) {
        if (memcmp(reg->devices[i].pub, pub, DEVICE_PUB_LEN) == 0) {
            return &reg->devices[i];
        }
    }
    return NULL;
}

static int parse_pub(const char *hex, uint8_t out[DEVICE_PUB_LEN])
{
    size_t bin_len = 0;
    const char *end = NULL;

    if (strlen(hex) != PUB_HEX_LEN) {
        return -1;
    }
    if (sodium_hex2bin(out, DEVICE_PUB_LEN, hex, PUB_HEX_LEN,
                       NULL, &bin_len, &end) != 0) {
        return -1;
    }
    // end ska peka på strängens slut, annars fanns det ogiltiga tecken
    if (bin_len != DEVICE_PUB_LEN || *end != '\0') {
        return -1;
    }
    return 0;
}

static int parse_mac(const char *str, uint8_t out[DEVICE_MAC_LEN])
{
    size_t bin_len = 0;
    const char *end = NULL;

    if (strlen(str) != MAC_STR_LEN) {
        return -1;
    }
    // Kolonerna måste sitta exakt på rätt ställen
    for (size_t i = 2; i < MAC_STR_LEN; i += 3) {
        if (str[i] != ':') {
            return -1;
        }
    }
    // ":" som ignore-tecken låter sodium_hex2bin hoppa över kolonerna
    if (sodium_hex2bin(out, DEVICE_MAC_LEN, str, MAC_STR_LEN,
                       ":", &bin_len, &end) != 0) {
        return -1;
    }
    if (bin_len != DEVICE_MAC_LEN || *end != '\0') {
        return -1;
    }
    return 0;
}

// Returnerar 0 vid lyckad rad (även tom rad/kommentar), -1 vid fel.
static int parse_line(struct device_registry *reg, char *line,
                      const char *path, unsigned lineno)
{
    const char *delim = " \t\r\n";
    char *save = NULL;

    char *comment = strchr(line, '#');
    if (comment != NULL) {
        *comment = '\0';
    }

    char *pub_hex = strtok_r(line, delim, &save);
    if (pub_hex == NULL) {
        return 0; // tom rad eller bara kommentar
    }
    char *name  = strtok_r(NULL, delim, &save);
    char *mac   = strtok_r(NULL, delim, &save);
    char *extra = strtok_r(NULL, delim, &save);

    if (name == NULL || mac == NULL || extra != NULL) {
        fprintf(stderr, "%s:%u: förväntade exakt tre fält: pub namn mac\n",
                path, lineno);
        return -1;
    }
    if (reg->count >= MAX_DEVICES) {
        fprintf(stderr, "%s:%u: fler än %d enheter\n",
                path, lineno, MAX_DEVICES);
        return -1;
    }

    // Fyll i nästa lediga plats, men räkna inte upp count förrän allt är ok
    struct device *dev = &reg->devices[reg->count];
    memset(dev, 0, sizeof(*dev));

    if (parse_pub(pub_hex, dev->pub) != 0) {
        fprintf(stderr, "%s:%u: ogiltig nyckel, ska vara %d hex-tecken\n",
                path, lineno, PUB_HEX_LEN);
        return -1;
    }
    if (registry_find(reg, dev->pub) != NULL) {
        fprintf(stderr, "%s:%u: nyckeln finns redan\n", path, lineno);
        return -1;
    }
    if (strlen(name) >= DEVICE_NAME_LEN) {
        fprintf(stderr, "%s:%u: namnet är längre än %d tecken\n",
                path, lineno, DEVICE_NAME_LEN - 1);
        return -1;
    }
    memcpy(dev->name, name, strlen(name) + 1);

    if (parse_mac(mac, dev->mac) != 0) {
        fprintf(stderr, "%s:%u: ogiltig mac, ska vara aa:bb:cc:dd:ee:ff\n",
                path, lineno);
        return -1;
    }

    reg->count++;
    return 0;
}

int registry_load(struct device_registry *reg, const char *path)
{
    char line[LINE_MAX_LEN];
    unsigned lineno = 0;
    int rc = 0;

    registry_init(reg);

    FILE *f = fopen(path, "r");
    if (f == NULL) {
        perror(path);
        return -1;
    }

    while (fgets(line, sizeof(line), f) != NULL) {
        lineno++;
        // Saknas '\n' och vi inte är vid filslut fick raden inte plats
        if (strchr(line, '\n') == NULL && !feof(f)) {
            fprintf(stderr, "%s:%u: raden är för lång\n", path, lineno);
            rc = -1;
            break;
        }
        if (parse_line(reg, line, path, lineno) != 0) {
            rc = -1;
            break;
        }
    }
    if (rc == 0 && ferror(f)) {
        perror(path);
        rc = -1;
    }
    fclose(f);

    // Allt eller inget: hellre ett tomt register än ett halvt
    if (rc != 0) {
        registry_init(reg);
    }
    return rc;
}
