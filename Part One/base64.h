#ifndef BASE64_KEY_H
#define BASE64_KEY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char b64_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

void generateKeyBase64(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error al crear el archivo de llave.\n");
        return;
    }
    unsigned short int K = (unsigned short int)(rand() % 0xFFFF);

    unsigned char byte1 = (K >> 8) & 0xFF;
    unsigned char byte2 = K & 0xFF;

    unsigned int idx1 = (byte1 >> 2) & 0x3F;
    unsigned int idx2 = ((byte1 << 4) | (byte2 >> 4)) & 0x3F;
    unsigned int idx3 = (byte2 << 2) & 0x3F;

    fprintf(file, "%c%c%c=\n", b64_table[idx1], b64_table[idx2], b64_table[idx3]);
    fclose(file);
}

unsigned short int readKeyBase64(const char *filename) {
    FILE *file = fopen(filename, "r");
    unsigned short int K = 0;
    if (file == NULL) {
        printf("Error al abrir el archivo de llave.\n");
        return 0;
    }

    char b64[10];
    if (fscanf(file, "%5s", b64) != 1) {
        fclose(file);
        return 0;
    }
    fclose(file);

    int val[3] = {0};
    for (int i = 0; i < 3; i++) {
        const char *ptr = strchr((const char*)b64_table, (int)b64[i]);
        if (ptr) {
            val[i] = ptr - b64_table;
        }
    }

    unsigned char byte1 = (val[0] << 2) | (val[1] >> 4);
    unsigned char byte2 = (val[1] << 4) | (val[2] >> 2);

    K = (byte1 << 8) | byte2;
    return K;
}

void encodeAndWriteBase64(FILE *outFile, unsigned char *data, int len) {
    for (int i = 0; i < len; i += 3) {
        unsigned int val = 0;
        int bytes_left = len - i;

        val |= (data[i] << 16);
        if (bytes_left > 1) val |= (data[i + 1] << 8);
        if (bytes_left > 2) val |= data[i + 2];

        fprintf(outFile, "%c", b64_table[(val >> 18) & 0x3F]);
        fprintf(outFile, "%c", b64_table[(val >> 12) & 0x3F]);

        if (bytes_left > 1) fprintf(outFile, "%c", b64_table[(val >> 6) & 0x3F]);
        else fprintf(outFile, "=");

        if (bytes_left > 2) fprintf(outFile, "%c", b64_table[val & 0x3F]);
        else fprintf(outFile, "=");
    }
    fprintf(outFile, "\n");
}
#endif