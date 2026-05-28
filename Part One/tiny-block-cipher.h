#ifndef CIPHER_H
#define CIPHER_H
#define SBOX_SIZE 256

unsigned short int tinyEncrypt(unsigned short int M, unsigned short int K);
//unsigned short int tinyDecrypt(unsigned short int C, unsigned short int K, unsigned char S[SBOX_SIZE], unsigned char P_inv[8]);

unsigned char permutation(unsigned char s, unsigned char P[8]);
void inversePermutation(unsigned char P[8], unsigned char P_inv[8]);
void randomPermutation(unsigned char P[8]);
int randomNumber(int min, int max);

#endif