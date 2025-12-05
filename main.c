#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bmp.h"
#include "stego.h"

void print_usage(const char *program_name) {
    printf("Kullanım: %s <işlem> [gerekli parametreler]\n", program_name);
    printf("İşlemler:\n");
    printf("  encode <giriş.bmp> <çıkış.bmp> <mesaj>   - Mesajı resme gizle\n");
    printf("  decode <giriş.bmp>                       - Resimden mesajı çıkar\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "encode") == 0) {
        // Encode işlemi
        if (argc != 5) {
            printf("Encode için eksik parametreler!\n");
            print_usage(argv[0]);
            return 1;
        }

        const char *input_file = argv[2];
        const char *output_file = argv[3];
        const char *message = argv[4];

        // Giriş dosyasını aç
        FILE *infile = fopen(input_file, "rb");
        if (!infile) {
            perror("Giriş dosyası açılamadı");
            return 1;
        }

        // Header ve piksel verilerini oku
        bmpHeader header = readBMPHeader(infile);
        uint8_t *header_data = malloc(header.offset);
        fseek(infile, 0, SEEK_SET);
        fread(header_data, 1, header.offset, infile);
        
        Pixel *pixels = readPixelData(infile, header);
        fclose(infile);
        
        if (!pixels) {
            fprintf(stderr, "Piksel verileri okunamadı\n");
            free(header_data);
            return 1;
        }

        // Mesajı şifrele
        if (encode_message(pixels, &header, (const uint8_t*)message) != 0) {
            fprintf(stderr, "Mesaj şifreleme başarısız: Alan yetersiz\n");
            free(header_data);
            free(pixels);
            return 1;
        }

        // Çıkış dosyasına yaz
        writeBMPFile(output_file, header_data, header.offset, pixels, header.width * header.height);
        printf("Mesaj başarıyla şifrelendi ve '%s' dosyasına kaydedildi.\n", output_file);

        free(header_data);
        free(pixels);
    }
    else if (strcmp(argv[1], "decode") == 0) {
        // Decode işlemi
        if (argc != 3) {
            printf("Decode için eksik parametreler!\n");
            print_usage(argv[0]);
            return 1;
        }

        const char *input_file = argv[2];

        // Giriş dosyasını aç
        FILE *infile = fopen(input_file, "rb");
        if (!infile) {
            perror("Giriş dosyası açılamadı");
            return 1;
        }

        // Header ve piksel verilerini oku
        bmpHeader header = readBMPHeader(infile);
        uint8_t *header_data = malloc(header.offset);
        fseek(infile, 0, SEEK_SET);
        fread(header_data, 1, header.offset, infile);
        
        Pixel *pixels = readPixelData(infile, header);
        fclose(infile);
        
        if (!pixels) {
            fprintf(stderr, "Piksel verileri okunamadı\n");
            free(header_data);
            return 1;
        }

        // Mesajı çöz
        uint32_t msg_len;
        size_t max_capacity = calculate_capacity(&header) / 8;
        uint8_t *decoded_msg = malloc(max_capacity);
        
        if (decode_message(pixels, &header, decoded_msg, &msg_len) == 0) {
            printf("Çözülen mesaj (%u karakter): %s\n", msg_len, decoded_msg);
        } else {
            printf("Mesaj çözülemedi.\n");
        }

        free(decoded_msg);
        free(header_data);
        free(pixels);
    }
    else {
        printf("Geçersiz işlem: %s\n", argv[1]);
        print_usage(argv[0]);
        return 1;
    }

    return 0;
}
