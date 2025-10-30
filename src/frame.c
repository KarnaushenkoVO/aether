#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

#include "frame.h"
#include "crc.h"

void chunkify(Frame_t *frames, size_t msgSize, uint8_t total_frames, char *msg) {
    char buffer[PAYLOAD_SIZE];
    size_t offset = 0;
    size_t bytesToCopy;
    for (int i = 0; i < total_frames; i++) {
        bytesToCopy = msgSize - offset < PAYLOAD_SIZE ? (msgSize - offset) : PAYLOAD_SIZE;
        memcpy(buffer, msg + offset, bytesToCopy);
        for (size_t j = bytesToCopy; j < PAYLOAD_SIZE; j++) {
            *(buffer + offset + j) = '\0';
        }
        init_frame((frames+i), buffer, total_frames, i, bytesToCopy);
        offset += bytesToCopy;
        if (bytesToCopy != PAYLOAD_SIZE) {
            break;
        };
    }
}


void init_frame(Frame_t *frame, char *msg, uint8_t total_packets,  uint8_t current_packet, size_t payload_size) {
    frame->current_packet = current_packet;
    frame->total_packets = total_packets;
    frame->length = payload_size;
    frame->crc = 0;  // Empty field, will be added as the last step of serialization
    memcpy(frame->payload, msg, payload_size);
}

void serialize_frame(Frame_t *frame, uint8_t *buffer_ptr) {
    uint8_t *original_ptr = buffer_ptr;
    *buffer_ptr++ = (uint8_t)frame->total_packets;
    *buffer_ptr++ = (uint8_t)frame->current_packet;
    *buffer_ptr++ = (uint8_t)frame->length;
    for (size_t i = 0; i < PAYLOAD_SIZE; i++) {
        *buffer_ptr++ = (uint8_t)frame->payload[i];
    }
    *buffer_ptr = crc8(original_ptr, MAX_BINARY_FRAME_SIZE - CRC_BYTES);
}


void deserialize_frame(Frame_t *frame, uint8_t *buffer_ptr) {
    frame->total_packets = buffer_ptr[0];
    frame->current_packet = buffer_ptr[1];
    frame->length = buffer_ptr[2];
    for (int i = 0; i < frame->length; i++) {
        frame->payload[i] = (char)buffer_ptr[i+3];
    }
    frame->crc = buffer_ptr[3 + frame->length];
}
