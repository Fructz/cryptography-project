#include <stdio.h>
#include <stdlib.h>
#include <time.h>

unsigned char r(unsigned char w){
    unsigned char low_nibble = w << 4;
    unsigned char high_nibble = w >> 4;
    return high_nibble | low_nibble;
}

void generate_sbox(unsigned char S[], int size, const char *filename) {
    for(int i = 0; i < size; i++) {
        S[i] = i;
    }

    for(int i = 0; i < size; i++) {
        int j = rand() % size;
        unsigned char temp = S[i];
        S[i] = S[j];
        S[j] = temp;
    }

    FILE *file = fopen(filename, "w");
    if (file != NULL) {
        for (int i = 0; i < size; i++) {
            fprintf(file, "S[%X] = %02X\n", i, S[i]);
        }
        fclose(file);
        printf(">>> It has been saved successfully in '%s' <<<\n", filename);
    } else {
        printf(">>> Error creating file '%s' <<<\n", filename);
    }
}

void key_expansion(unsigned short int K, unsigned char S[], unsigned char w[]){
    w[0] = K >> 8;
    w[1] = K & 0xFF;

    w[2] = w[0] ^ 0x80 ^ S[r(w[1])];
    w[3] = w[2] ^ w[1];

    w[4] = w[2] ^ 0x30 ^ S[r(w[3])];
    w[5] = w[4] ^ w[3];
    printf(">>> w0: %#x w1: %#x w2: %#x w3: %#x w4: %#x w5: %#x <<< \n",w[0], w[1], w[2], w[3],w[4], w[5]);
}

unsigned short int generatekey(const char *filename){
    unsigned short int K = rand() & 0xFFFF;
    FILE *file = fopen(filename, "w");
    if (file != NULL) {
        fprintf(file, "%04X\n", K);
        fclose(file);
        printf(">>> Key saved in '%s' <<<\n", filename);
    } else {
        printf(">>> Error creating file '%s' <<<\n", filename);
    }

    return K;
}