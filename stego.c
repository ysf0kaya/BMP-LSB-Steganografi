#include "stego.h"
#include <string.h>
#include <stdlib.h>

size_t calculate_capacity(bmpHeader *header) {
    return header->width * header->height * CHANNELS_PER_PIXEL;
}

int encode_message(Pixel *pixels, bmpHeader *header, const uint8_t *msg) {
    uint32_t msg_len = strlen((const char*)msg) + 1;
    size_t total_bits = calculate_capacity(header);
    size_t needed_bits = 32 + msg_len * 8;

    if (needed_bits > total_bits) return -1;

    uint32_t bit_idx = 0;

    // LSB ile mesaj uzunluğunu 32bitlik bir alana gömüyoruz
    for (int i = 0; i < 32; i++) {
        uint32_t pixel_idx = bit_idx / CHANNELS_PER_PIXEL;
        uint8_t channel = bit_idx % CHANNELS_PER_PIXEL;
        uint8_t bit = (msg_len >> i) & 1;
        uint8_t *p = (uint8_t*)&pixels[pixel_idx];
        p[channel] = (p[channel] & 0xFE) | bit;
        bit_idx++;
    }

    // Mesaj bitlerini gömme işlemi 
    for (uint32_t i = 0; i < msg_len; i++) {
        for (int b = 0; b < 8; b++) {
            uint32_t pixel_idx = bit_idx / CHANNELS_PER_PIXEL;
            uint8_t channel = bit_idx % CHANNELS_PER_PIXEL;
            uint8_t bit = (msg[i] >> b) & 1;
            uint8_t *p = (uint8_t*)&pixels[pixel_idx];
            p[channel] = (p[channel] & 0xFE) | bit;
            bit_idx++;
        }
    }
    return 0;
}

int decode_message(const Pixel *pixels, bmpHeader *header, uint8_t *out, uint32_t *out_len) {
    uint32_t bit_idx = 0;
    uint32_t msg_len = 0;

    // mesaj uzunluğunu bulma
    for (int i = 0; i < 32; i++) {
        uint32_t pixel_idx = bit_idx / CHANNELS_PER_PIXEL;
        uint8_t channel = bit_idx % CHANNELS_PER_PIXEL;
        const uint8_t *p = (const uint8_t*)&pixels[pixel_idx];
        uint8_t bit = p[channel] & 1;
        msg_len |= (bit << i);
        bit_idx++;
    }

    *out_len = msg_len;

    // mesaj karakterlerini bulma
    for (uint32_t i = 0; i < msg_len; i++) {
        out[i] = 0;
        for (int b = 0; b < 8; b++) {
            uint32_t pixel_idx = bit_idx / CHANNELS_PER_PIXEL;
            uint8_t channel = bit_idx % CHANNELS_PER_PIXEL;
            const uint8_t *p = (const uint8_t*)&pixels[pixel_idx];
            uint8_t bit = p[channel] & 1;
            out[i] |= (bit << b);
            bit_idx++;
        }
    }
    return 0;
}
