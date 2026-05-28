#include <stdio.h>
#include <stdlib.h>
#include "ctr-operation.h"

int main() {
    char cipherFile[100], keyFile[100], recoveredFile[100];
    unsigned int nonce_input;

    printf("\n==== CTR DECRYPTOR (RECEIVER) ====\n");
    printf("Enter ciphertext filename (e.g. cipher.txt): ");
    scanf("%s", cipherFile);
    printf("Enter key filename (e.g. key.txt): ");
    scanf("%s", keyFile);
    printf("Enter filename to save recovered plaintext (e.g. recovered.txt): ");
    scanf("%s", recoveredFile);
    printf("Enter the Nonce (y0) in Hexadecimal (e.g. A4): ");
    scanf("%x", &nonce_input);

    ctrDecrypt(cipherFile, keyFile, (unsigned char)nonce_input, recoveredFile);

    printf("\n");
    return 0;
}