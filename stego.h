#ifndef STEGO_H
#define STEGO_H

#include "bmp.h"

#define CHANNELS_PER_PIXEL 4 // B G R A

int encode_message(Pixel *pixels, bmpHeader *header, const uint8_t *msg);
int decode_message(const Pixel *pixels, bmpHeader *header, uint8_t *out, uint32_t *out_len);
size_t calculate_capacity(bmpHeader *header);

#endif
