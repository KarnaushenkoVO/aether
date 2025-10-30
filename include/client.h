#pragma once

#include <stdint.h>
#include <stdlib.h>

#define MAX_FILENAME_LEN 20
#define MAX_ACK_FILENAME_LEN 20


typedef struct _AetherContext {
    union
    {
        char filename[MAX_FILENAME_LEN];
    };

    union {
        char ack_filename[MAX_ACK_FILENAME_LEN];
    };
    

    uint8_t (*waitForAck)(struct _AetherContext *ctx);
    void (*Ack)(struct _AetherContext *ctx, int nAck);
    size_t (*writer)(struct _AetherContext *ctx, uint8_t *msg, size_t msg_size);
    size_t (*reader)(struct _AetherContext *ctx, uint8_t *buffer, size_t maxSize);
} AetherContext;


size_t send(AetherContext *ctx, char *msg);
size_t get(AetherContext *ctx, char *msg, size_t maxSize);
