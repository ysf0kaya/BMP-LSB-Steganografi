#ifndef BMP_H
#define BMP_H

#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t offset;
    uint32_t headersize;
    uint32_t width;
    uint32_t height;
    uint16_t bitCount;
} bmpHeader;

typedef union {
    uint32_t value;
    struct {
        uint8_t B;
        uint8_t G;
        uint8_t R;
        uint8_t A;
    };
} Pixel;

bmpHeader readBMPHeader(FILE *fp);
Pixel* readPixelData(FILE *fp, bmpHeader header);
void writeBMPFile(const char* filename, uint8_t* header_data, size_t header_size, Pixel* pixels, size_t pixel_count);

#endif
