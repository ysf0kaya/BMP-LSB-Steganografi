#include "bmp.h"
#include <stdlib.h>

bmpHeader readBMPHeader(FILE *fp) {
    bmpHeader header = {0};
    fseek(fp, 10, SEEK_SET);
    fread(&header.offset, sizeof(header.offset), 1, fp);
    fread(&header.headersize, sizeof(header.headersize), 1, fp);
    fread(&header.width, sizeof(header.width), 1, fp);
    fread(&header.height, sizeof(header.height), 1, fp);
    fseek(fp, 28, SEEK_SET);
    fread(&header.bitCount, sizeof(header.bitCount), 1, fp);
    return header;
}

Pixel* readPixelData(FILE *fp, bmpHeader header) {
    fseek(fp, header.offset, SEEK_SET);
    uint32_t pixel_count = header.width * header.height;
    Pixel *pixels = malloc(sizeof(Pixel) * pixel_count);
    if (!pixels) return NULL;
    
    if (fread(pixels, sizeof(Pixel), pixel_count, fp) != pixel_count) {
        free(pixels);
        return NULL;
    }
    return pixels;
}

void writeBMPFile(const char* filename, uint8_t* header_data, size_t header_size, Pixel* pixels, size_t pixel_count) {
    FILE *fout = fopen(filename, "wb");
    if (!fout) return;
    
    fwrite(header_data, 1, header_size, fout);
    fwrite(pixels, sizeof(Pixel), pixel_count, fout);
    fclose(fout);
}
