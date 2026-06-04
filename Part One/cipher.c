#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ctr-operation.h"

int main() {
    srand(time(NULL));
    char plainFile[100], keyFile[100], cipherFile[100];

    printf("\n==== CTR ENCRYPTOR (SENDER) ====\n");
    printf("Enter plaintext filename (e.g. message.txt): ");
    scanf("%s", plainFile);

    printf("Enter key filename (e.g. key.txt): ");
    scanf("%s", keyFile);

    printf("Enter output ciphertext filename (e.g. cipher.txt): ");
    scanf("%s", cipherFile);
    ctrEncrypt(plainFile, cipherFile, keyFile);

    printf("\n");
    return 0;
}