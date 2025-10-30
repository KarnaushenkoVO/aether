#pragma once

#define MAX_PAYLOAD_SIZE 200

const uint8_t MAX_BINARY_FRAME_SIZE = 32;
const uint8_t CRC_BYTES = 1;
const uint8_t RESERVED_BYTES = 4;
const uint8_t PAYLOAD_SIZE =  MAX_BINARY_FRAME_SIZE - RESERVED_BYTES;


typedef struct _Frame {
    uint8_t total_packets;
    uint8_t current_packet;
    uint8_t length;
    char payload[MAX_PAYLOAD_SIZE];
    uint8_t crc;
} Frame_t;

void chunkify(Frame_t *frames, size_t msgSize, uint8_t total_frames, char *msg);

void init_frame(Frame_t *frame, char *msg, uint8_t total_packets,  uint8_t current_packet, size_t payload_size);

void serialize_frame(Frame_t *frame, uint8_t *buffer_ptr);

void deserialize_frame(Frame_t *frame, uint8_t *buffer_ptr);
