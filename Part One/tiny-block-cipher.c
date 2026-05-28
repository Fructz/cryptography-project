#include <stdio.h>
#include <stdlib.h>
#include "tiny-block-cipher.h"
#include "key_expansion.h"

unsigned short int tinyEncrypt(unsigned short int M, unsigned short int K) {
    unsigned char P[8] = {0, 3, 7, 1, 4, 2, 6, 5};

    unsigned char S[SBOX_SIZE];
    FILE *file = fopen("RIRF_sbox.txt", "r");
    if (file == NULL) {
        printf(">>> Error: No se encontro el archivo 'RIRF_sbox.txt' <<<\n");
        return M;
    }
    int idx; unsigned int value;
    while (fscanf(file, " S[%x] = %x", &idx, &value) == 2) {
        S[idx] = (unsigned char)value;
    }
    fclose(file);

    unsigned char w[6];
    key_expansion(K, S, w);

    unsigned short int K0 = (w[0] << 8) | w[1];
    unsigned short int K1 = (w[2] << 8) | w[3];
    unsigned short int K2 = (w[4] << 8) | w[5];

    for(int i = 0; i < 3; i++) {
        unsigned short int K_i;

        if(i == 0) K_i = K0;
        else if(i == 1) K_i = K1;
        else K_i = K2;

        M = M ^ K_i;

        unsigned char left = (M >> 8) & 0xFF;
        unsigned char right = M & 0xFF;
        left = S[left];
        right = S[right];
        M = ((unsigned short)left << 8) | right;

        left = (M >> 8) & 0xFF;
        right = M & 0xFF;
        left = permutation(left, P);
        right = permutation(right, P);
        M = ((unsigned short)left << 8) | right;
    }
    return M;
}

unsigned short int tinyDecrypt(unsigned short int C, unsigned short int K, unsigned char S[SBOX_SIZE], unsigned char P_inv[8]) {
    unsigned char w[6];
    key_expansion(K, S, w);

    unsigned short int K0 = (w[0] << 8) | w[1];
    unsigned short int K1 = (w[2] << 8) | w[3];
    unsigned short int K2 = (w[4] << 8) | w[5];

    unsigned char S_inv[SBOX_SIZE];
    for(int j = 0; j < SBOX_SIZE; j++) {
        S_inv[S[j]] = (unsigned char)j;
    }

    unsigned short int M = C;

    for(int i = 2; i >= 0; i--) {
        unsigned char left = (M >> 8) & 0xFF;
        unsigned char right = M & 0xFF;
        left = permutation(left, P_inv);
        right = permutation(right, P_inv);
        M = ((unsigned short)left << 8) | right;

        left = (M >> 8) & 0xFF;
        right = M & 0xFF;
        left = S_inv[left];
        right = S_inv[right];
        M = ((unsigned short)left << 8) | right;

        unsigned short int K_i;
        if(i == 0) K_i = K0;
        else if(i == 1) K_i = K1;
        else K_i = K2;

        M = M ^ K_i;
    }
    return M;
}

unsigned char permutation(unsigned char s, unsigned char P[8]){
  unsigned char result = 0;
  for (int i = 0; i < 8; i++) {
    unsigned char bit = (s >> P[i]) & 1;
    result |= (bit << i);
  }
  return result;
}

void inversePermutation(unsigned char P[8], unsigned char P_inv[8]){
    for(int i = 0; i < 8; i++){
        P_inv[P[i]] = i;
    }
}

void randomPermutation(unsigned char P[8]){
  for (int i = 8 - 1; i > 0; i--) {
    int num = randomNumber(0, i);
    unsigned char temp = P[i];
    P[i] = P[num];
    P[num] = temp;
  }
}

int randomNumber(int min, int max){
    return (rand() % (max - min + 1)) + min;
}