#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "key_expansion.h"
#include "tiny-block-cipher.h"
#include "ctr-operation.h"

#define FILE_SIZE 100
#define TEXT_BUFFER 256

unsigned short int readKey(const char *);
void readSbox(unsigned char S[], const char *);

int main() {
    srand(time(NULL));
    int opt;
    unsigned char S[SBOX_SIZE], P[8];
    unsigned short int K;
    char keyFile[FILE_SIZE], sboxFile[FILE_SIZE], dataFile[FILE_SIZE];
    char textInput[TEXT_BUFFER];

    do {
        printf("\n==== TINY BLOCK CIPHER (CTR MODE) ====\n");
        printf("[1]: Generate Key & S-Box\n");
        printf("[2]: Encrypt Message (CTR)\n");
        printf("[3]: Decrypt Message (CTR)\n");
        printf("[0]: Exit\n");
        printf("Choose an option: ");
        scanf("%d", &opt);
        getchar();

        switch (opt) {
            case 1:
                printf("Enter key filename: "); fgets(keyFile, sizeof(keyFile), stdin);
                printf("Enter S-Box filename: "); fgets(sboxFile, sizeof(sboxFile), stdin);
                keyFile[strcspn(keyFile, "\n")] = '\0';
                sboxFile[strcspn(sboxFile, "\n")] = '\0';

                K = generatekey(keyFile);
                generate_sbox(S, SBOX_SIZE, sboxFile);
                printf(">>> Files generated successfully! <<<\n");
                break;

            case 2:
                printf("\n---- [2] Encrypt CTR ----\n");
                printf("Key file: "); scanf("%s", keyFile);
                printf("S-Box file: "); scanf("%s", sboxFile);
                K = readKey(keyFile); readSbox(S, sboxFile);
                getchar();

                printf("Enter message to encrypt: ");
                fgets(textInput, sizeof(textInput), stdin); textInput[strcspn(textInput, "\n")] = '\0';

                printf("Enter output filename: ");
                fgets(dataFile, sizeof(dataFile), stdin); dataFile[strcspn(dataFile, "\n")] = '\0';
                FILE *outFile = fopen(dataFile, "w");

                for (int i = 0; i < 8; i++) P[i] = i; randomPermutation(P);
                unsigned char m_len = (unsigned char)strlen(textInput);

                FILE *outFile = fopen(dataFile, "w");
                if (outFile == NULL) {
                    printf(">>> Error creating file. <<<\n");
                    break;
                }

                ctrEncrypt((unsigned char*)textInput, outFile, K, m_len);

                fclose(outFile);
                break;

            case 3:
                printf("\n---- [3] Decrypt CTR ----\n");
                printf("Enter key filename: "); scanf("%s", keyFile);
                printf("Enter S-Box filename: "); scanf("%s", sboxFile);
                keyFile[strcspn(keyFile, "\n")] = '\0'; sboxFile[strcspn(sboxFile, "\n")] = '\0';

                K = readKey(keyFile);
                readSbox(S, sboxFile);

                printf("Enter the file with encrypted data: ");
                scanf("%s", dataFile);
                FILE *inFile = fopen(dataFile, "r");

                if(inFile != NULL) {
                    unsigned int temp_y0;
                    char hexString[TEXT_BUFFER * 2];

                    fscanf(inFile, "%02X", &temp_y0);
                    fscanf(inFile, "%s", hexString);

                    for(int i = 0; i < 8; i++) {
                        int p_val;
                        fscanf(inFile, "%d", &p_val);
                        P[i] = (unsigned char)p_val;
                    }
                    fclose(inFile);

                    int hex_len = strlen(hexString);
                    int m_len = hex_len / 2;
                    unsigned char *cBytes = (unsigned char*)malloc(m_len);

                    for (int i = 0; i < m_len; i++) {
                        unsigned int bVal;
                        sscanf(&hexString[i * 2], "%02X", &bVal);
                        cBytes[i] = (unsigned char)bVal;
                    }

                    ctrDecrypt(cBytes, K, (unsigned char)m_len, (unsigned char)temp_y0);
                    free(cBytes);
                } else {
                    printf(">>> Error: Could not open file '%s' <<<\n", dataFile);
                }
                break;
        }
    } while (opt != 0);

    return 0;
}

unsigned short int readKey(const char *filename) {
    FILE *file = fopen(filename, "r");
    unsigned short int K = 0;
    if (file != NULL) {
        fscanf(file, "%hx", &K);
        fclose(file);
    }
    return K;
}

void readSbox(unsigned char S[], const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) return;
    int i; unsigned int value;
    while (fscanf(file, " S[%x] = %x", &i, &value) == 2) {
        S[i] = (unsigned char)value;
    }
    fclose(file);
}