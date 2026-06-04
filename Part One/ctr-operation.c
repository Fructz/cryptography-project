#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tiny-block-cipher.h"
#include "base64.h"
#include "ctr-operation.h"

void ctrEncrypt(const char* plainText, const char* outFile, const char* keyFile) {
    unsigned short int K = readKeyBase64(keyFile); if (K == 0) return;
    FILE *inFile = fopen(plainText, "r");
    if (inFile == NULL) {
        printf(">>> Error: Plaintext file '%s' cannot be opened <<<\n", plainText);
        return;
    }

    fseek(inFile, 0, SEEK_END);
    long m_len = ftell(inFile);
    fseek(inFile, 0, SEEK_SET);

    unsigned char *M = (unsigned char *)malloc(m_len);
    fread(M, 1, m_len, inFile);
    fclose(inFile);

    unsigned short int E_i;
    unsigned char y_0 = (unsigned char)randomNumber(0, 256); unsigned short int counter = (y_0 << 8) | 0x00;
    unsigned char *C = (unsigned char *)malloc(m_len);

    printf("[CTR-ENC] Ciphertext: ");

    for (int i = 0; i < m_len; i += 2) {
        E_i = tinyEncrypt(counter, K);

        if ((i + 1) < m_len) {
            unsigned short int C_block = ((M[i] << 8) | M[i + 1]) ^ E_i;
            C[i] = (unsigned char)((C_block >> 8) & 0xFF);
            C[i+1] = (unsigned char)(C_block & 0xFF);
        } else {
            C[i] = (unsigned char)((E_i >> 8) ^ M[i]);
        }
        counter++;
    }

    FILE *outF = fopen(outFile, "w");
    if (outF != NULL) {
        fprintf(outF, "%c%c==\n", b64_table[(y_0 >> 2) & 0x3F], b64_table[(y_0 << 4) & 0x3F]);
        encodeAndWriteBase64(outF, C, m_len);
        fclose(outF);
        printf(">>> Base64 encoding completed successfully. Saved to '%s' <<<\n", outFile);
    }

    printf("\n[CTR-ENC] Nonce (y0): %02X\n", y_0);

    free(M); free(C);
}

void ctrDecrypt(const char* cipherFile, const char* keyFile, unsigned char y_0, const char* outFile) {
    unsigned short int K = readKeyBase64(keyFile); if (K == 0) return;
    FILE *inFile = fopen(cipherFile, "r");
    if (inFile == NULL) {
        printf(">>> Error: Plaintext file '%s' cannot be opened <<<\n", cipherFile);
        return;
    }

    char trash_counter[5];
    fscanf(inFile, "%4s", trash_counter);

    long current_pos = ftell(inFile);
    fseek(inFile, 0, SEEK_END);
    long remaining = ftell(inFile) - current_pos;
    fseek(inFile, current_pos, SEEK_SET);

    char *cipherB64 = (char *)malloc(remaining + 1);
    fscanf(inFile, "%s", cipherB64);
    fclose(inFile);

    int b64_len = strlen(cipherB64);
    int m_len = (b64_len * 3) / 4;
    if (cipherB64[b64_len - 1] == '=') m_len--;
    if (cipherB64[b64_len - 2] == '=') m_len--;

    unsigned char *C = (unsigned char *)malloc(m_len);
    int c_idx = 0;
    for (int i = 0; i < b64_len; i += 4) {
        int v[4] = {0, 0, 0, 0};
        for(int j=0; j<4; j++) {
            if(cipherB64[i+j] != '=') v[j] = (int)(strchr(b64_table, cipherB64[i+j]) - b64_table);
        }
        C[c_idx++] = (v[0] << 2) | (v[1] >> 4);
        if (cipherB64[i+2] != '=') C[c_idx++] = (v[1] << 4) | (v[2] >> 2);
        if (cipherB64[i+3] != '=') C[c_idx++] = (v[2] << 6) | v[3];
    }

    FILE *outF = fopen(outFile, "w");
    if (outF == NULL) {
        printf(">>> Error: Could not create output file '%s' <<<\n", outFile);
        free(C);
        free(cipherB64);
        return;
    }

    unsigned short int counter = (y_0 << 8) | 0x00, E_i;

    printf("\n[CTR-DEC] Using Random (y0): %02X\n", y_0);
    printf("[CTR-DEC] Plaintext (hex): ");

    for (int i = 0; i < m_len; i += 2) {
        E_i = tinyEncrypt(counter, K);

        if ((i + 1) < m_len) {
            unsigned short int M_block = ((C[i] << 8) | C[i + 1]) ^ E_i;
            printf("%c%c", (unsigned char)(M_block >> 8), (unsigned char)(M_block & 0xFF)); fprintf(outF, "%c%c", (unsigned char)(M_block >> 8), (unsigned char)(M_block & 0xFF));
        } else {
            unsigned char M_byte = (E_i >> 8) ^ C[i];
            printf("%c", M_byte); fprintf(outF, "%c", M_byte);
        }
        counter++;
    }
    printf("\n\n");
    fclose(outF);
    printf(">>> Decryption completed successfully. <<<\n\n");

    free(C);
    free(cipherB64);
}