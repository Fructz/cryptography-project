#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tiny-block-cipher.h"
#include "base64.h"
#include "key_expansion.h"

int main() {
    srand(time(NULL));
    char keyFile[100], sboxFile[100];

    printf("\n==== KEY AND S-BOX GENERATOR ====\n");
    printf("Enter key filename (e.g. key.txt): ");
    scanf("%s", keyFile);

    printf("Enter S-Box filename (MANDATORY: RIRF_sbox.txt): ");
    scanf("%s", sboxFile);

    generateKeyBase64(keyFile);
    unsigned char S[SBOX_SIZE];
    generate_sbox(S, SBOX_SIZE, sboxFile);

    printf(">>> Files generated successfully! <<<\n\n");
    return 0;
}