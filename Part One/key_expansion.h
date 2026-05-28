#ifndef KEY_EXPANSION
#define KEY_EXPANSION

unsigned char r(unsigned char w);
void generate_sbox(unsigned char S[], int size, const char *filename);
void key_expansion(unsigned short int K, unsigned char S[], unsigned char w[]);
unsigned short int generatekey(const char *filename);

#endif