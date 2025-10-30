#include <stdio.h>

#include <stdint.h>

uint8_t crc8(uint8_t *buffer_ptr, uint8_t len) {
    uint8_t crc = 0;
    uint8_t poly = 0x07; // x^8 + x^2 + x + 1
    uint8_t i;
    for (uint8_t j = 0; j < len; j++) {
        crc ^= *buffer_ptr++;
        for (i = 0; i < 8; i++) {
            if (crc & 0x80) {
                crc = (crc << 1) ^ poly;
            } else {
                crc <<= 1;
            }
        }
    }
    return crc;
}

uint8_t crc8_check(uint8_t *buffer, uint8_t len) {
    return crc8(buffer, len) == 0;
}
