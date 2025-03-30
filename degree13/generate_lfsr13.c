#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>

typedef struct {
    int degree;
    unsigned int state;
    unsigned int mask;
} LFSR;

void init_lfsr(LFSR *lfsr, int degree) {
    lfsr->degree = degree;
    lfsr->state = 1 << (degree - 1);
    lfsr->mask = (1 << 13) | (1 << 4) | (1 << 3) | (1 << 1) | 1;
}

int lfsr_next(LFSR *lfsr) {
    int feedback = 0;
    for (int i = 0; i < lfsr->degree; i++) {
        if (lfsr->mask & (1 << i)) feedback ^= (lfsr->state >> i) & 1;
    }
    int output = lfsr->state & 1;
    lfsr->state = (lfsr->state >> 1) | (feedback << (lfsr->degree - 1));
    return output;
}

void generate_lfsr_preamble(unsigned char *key, int l, int N, const char *filename) {
    AES_KEY aes_key;
    AES_set_encrypt_key(key, 128, &aes_key);
    LFSR lfsr;
    init_lfsr(&lfsr, 13);
    unsigned char t_i[16];
    unsigned char s_i[16];
    unsigned char *s = malloc(N / 8);
    int s_idx = 0;

    for (int i = 0; i < l; i++) {
        for (int j = 0; j < 16; j++) {
            unsigned char byte = 0;
            for (int k = 0; k < 8; k++) {
                byte |= lfsr_next(&lfsr) << (7 - k);
            }
            t_i[j] = byte;
        }
        AES_encrypt(t_i, s_i, &aes_key);
        memcpy(s + s_idx, s_i, 16);
        s_idx += 16;
    }

    FILE *fp = fopen(filename, "wb");
    if (!fp) { perror("Failed to open file"); exit(1); }
    fwrite(s, 1, N / 8, fp);
    fclose(fp);
    free(s);
}

int main() {
    unsigned char key[16] = {0xE0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int N = 8192;
    int l = 64;
    printf("Generating LFSR preamble (degree 13) for length 8192...\n");
    generate_lfsr_preamble(key, l, N, "lfsr_legit_8192.bin");
    return 0;
}