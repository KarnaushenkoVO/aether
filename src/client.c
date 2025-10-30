#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "frame.c"
#include "client.h"
#include "crc.h"


struct timespec ts = {0, 10000000}; // 0.01 sec

size_t send(AetherContext *ctx, char *msg) {
    // Encrypt

    // Chunkify
    size_t messageLength = 0;
    while (*(msg+messageLength) != '\0') {
        messageLength++;
    }
    messageLength++;
    int numbers_of_frames = (int)(messageLength / PAYLOAD_SIZE) + 1;
    Frame_t frames[numbers_of_frames];
    chunkify(frames, messageLength, numbers_of_frames, msg);

    size_t written = 0;
    uint8_t i = 0;

    while (i < numbers_of_frames) {
        // Serialize and send
        uint8_t buffer[MAX_BINARY_FRAME_SIZE];
        serialize_frame(&frames[i], buffer);
        written += ctx->writer(ctx, buffer, MAX_BINARY_FRAME_SIZE);
        printf("FRAME %d HAS BEEN WRITTEN\n", i);
        if (ctx->waitForAck(ctx)) {
            i++;
        }
    }

    if (written < messageLength) {
        printf("Something wasn't send. Number of bytes written (%zu) is smaller than the original message (%zu)\n", written, messageLength);
    } else {
        printf("Successfully written %zu bytes\n", written);
    }
    return written;
}

size_t get(AetherContext *ctx, char *msg, size_t maxSize) {
    // Dechunkify
    int framesCnt = (int)(maxSize / PAYLOAD_SIZE + 1);  // ToDo: It's better to make it dynamic, using realloc
    Frame_t frames[framesCnt];
    uint8_t buffer[MAX_BINARY_FRAME_SIZE];
    size_t msgOffset = 0;
    int i = 0;
    while (i < framesCnt) {
        printf("STARTING AGAIN\n");
        size_t readBytes = ctx->reader(ctx, buffer, MAX_BINARY_FRAME_SIZE);
        if (readBytes == 0) {
            printf("WATING TO READ SMTH\n");
            nanosleep(&ts, NULL);
            continue;
        }

        // CRC Check
        if (!crc8_check(buffer, MAX_BINARY_FRAME_SIZE)) {
            printf("CRC8 check failed, NACK\n");
            ctx->Ack(ctx, 1);
            continue;
        }

        deserialize_frame(&frames[i], buffer);
        if (frames[i].current_packet != i) { // Make sure we're reading consecutive frames starting from 0
            continue;
        }


        ctx->Ack(ctx, 0);
        printf("FRAME %d HAS BEEN ACKNOLEDGED!\n", i);

        // Concat to single messages
        memcpy(msg + msgOffset, frames[i].payload, frames[i].length);
        msgOffset += frames[i].length;

        // Finish reading or proceed to the next frame
        if (frames[i].current_packet + 1 == frames[i].total_packets) {
            break;
        }
        else {
            i++;
        }
    }
    // Decrypt
    return msgOffset;
}
