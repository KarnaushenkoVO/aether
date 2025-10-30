#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdio.h>
#include <time.h>

#include "client.h"

static struct timespec ts = {0, 10000000}; // 0.05 sec


uint8_t WaitForAck(struct _AetherContext *ctx) {
    FILE *fptr;
    while ((fptr = fopen(ctx->ack_filename, "rb")) == NULL) {
        nanosleep(&ts, NULL);
    }

    uint8_t buffer[1] = {0};
    size_t readbytes = 0;
    while (!readbytes) {
        fseek(fptr, 0, SEEK_SET);
        readbytes = fread(buffer, 1, 1, fptr);
        nanosleep(&ts, NULL);
    }
    fclose(fptr);
    fptr = fopen(ctx->ack_filename, "wb");
    fclose(fptr);
    return buffer[0];
}

void Ack(struct _AetherContext *ctx, uint8_t nAck) {
    FILE *fptr = fopen(ctx->ack_filename, "wb");
    if (fptr == NULL) {
        printf("Failed to open file %s for ACK\n", ctx->ack_filename);
        exit(1);
    }

    uint8_t message[1] = {!nAck};
    fwrite(message, 1, 1, fptr);
    fclose(fptr);
}

size_t filewriter(AetherContext *ctx, uint8_t *msg, size_t msg_size) {
    FILE *fptr;
    fptr = fopen(ctx->filename, "wb");
    if (fptr == NULL) {
        printf("Failed to open file %s for message\n", ctx->filename);
        exit(1);
    }
    size_t written = fwrite(msg, 1, msg_size, fptr);
    if (written != msg_size) {
        printf("Written only %zu bytes out of %lu\n", written, msg_size);
        exit(2);
    }
    fclose(fptr);
    return written;
}


size_t filereader(AetherContext *ctx, uint8_t *buffer, size_t maxSize) {
    FILE *fptr;
    size_t readbytes = 0;
    while (((fptr = fopen(ctx->filename, "rb"))) == NULL || (readbytes = fread(buffer, 1, maxSize, fptr)) == 0) {
        nanosleep(&ts, NULL);
    }
    fclose(fptr);
    fclose(fopen(ctx->filename, "wb"));
    return readbytes;
}
