#include <stdio.h>

unsigned char permutation(unsigned char s, int P[8]);

int main(){
  unsigned char s = 'J';
  int P[8] = {7,6,5,4,3,2,1,0};
  unsigned char result = permutation(s, P);

  printf("Original: %X\n", s);
  printf("Resultado: %X\n", result);

  return 0;
}

unsigned char permutation(unsigned char s, int P[8]) {
    unsigned char result = 0;

    for (int i = 0; i < 8; i++) {
        unsigned char bit = (s >> P[i]) & 1;
        result |= (bit << i);
    }

    return result;
}