#ifndef CTR_MODE_H
#define CTR_MODE_H

#include "tiny-block-cipher.h"

void ctrEncrypt(const char* plainText, const char* outFile, const char* keyFile);
void ctrDecrypt(const char* cipherFile, const char* keyFile, unsigned char y_0, const char* outFile);

#endif