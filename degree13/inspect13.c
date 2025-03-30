#include <stdio.h>
#include <stdlib.h>

void print_bits(const char *filename, int N) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) { perror("Failed to open file"); exit(1); }

    unsigned char *s = malloc(N / 8);
    fread(s, 1, N / 8, fp);
    fclose(fp);

    printf("First 64 bits of %s (as {1, -1}):\n", filename);
    for (int i = 0; i < 64; i++) {
        int bit = (s[i >> 3] >> (7 - (i & 7))) & 1;
        printf("%d ", bit ? -1 : 1);  // Map 0->1, 1->-1 as in autocorrelation
        if ((i + 1) % 8 == 0) printf(" ");
    }
    printf("\n");
    free(s);
}

int main() {
    // Adjust N and filename based on degree
    print_bits("lfsr_legit_8192.bin", 2048);  // Degree 11
    // print_bits("lfsr_legit_4096.bin", 4096);  // Degree 12
    // print_bits("lfsr_legit_8192.bin", 8192);  // Degree 13
    return 0;
}