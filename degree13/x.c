#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>
#include <time.h>

typedef struct {
    int degree;
    unsigned int state;
    unsigned int mask;
} LFSR;

void init_lfsr(LFSR *lfsr, int degree, unsigned int init_state) {
    lfsr->degree = degree;
    lfsr->state = init_state;
    lfsr->mask = (1 << 13) | (1 << 4) | (1 << 3) | (1 << 1) | 1;  // x^13 + x^4 + x^3 + x + 1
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

void generate_forged_preamble(unsigned char *key, int l, int N, unsigned int init_state, unsigned char *s) {
    AES_KEY aes_key;
    AES_set_encrypt_key(key, 128, &aes_key);
    LFSR lfsr;
    init_lfsr(&lfsr, 13, init_state);
    unsigned char t_i[16];
    unsigned char s_i[16];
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
}

void read_preamble(const char *filename, int N, unsigned char *s) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) { perror("Failed to open file"); exit(1); }
    fread(s, 1, N / 8, fp);
    fclose(fp);
}

void compute_crosscorrelation(unsigned char *s, unsigned char *s_prime, int N, int *values, int *frequencies, int *num_values) {
    int *corr = malloc(N * sizeof(int));
    if (!corr) { perror("Failed to allocate corr"); exit(1); }

    for (int tau = 0; tau < N; tau++) {
        int sum = 0;
        for (int j = 0; j < N; j++) {
            int s_j = (s[j >> 3] >> (7 - (j & 7))) & 1 ? -1 : 1;
            int s_prime_shift = (s_prime[((j + tau) % N) >> 3] >> (7 - ((j + tau) % N & 7))) & 1 ? -1 : 1;
            sum += s_j * s_prime_shift;
        }
        corr[tau] = sum;
    }

    int *temp_values = malloc(N * sizeof(int));
    int *temp_freq = malloc(N * sizeof(int));
    if (!temp_values || !temp_freq) { perror("Failed to allocate temp arrays"); exit(1); }

    int count = 0;
    for (int i = 0; i < N; i++) {
        int found = 0;
        for (int j = 0; j < count; j++) {
            if (temp_values[j] == corr[i]) {
                temp_freq[j]++;
                found = 1;
                break;
            }
        }
        if (!found) {
            temp_values[count] = corr[i];
            temp_freq[count] = 1;
            count++;
        }
    }

    memcpy(values, temp_values, count * sizeof(int));
    memcpy(frequencies, temp_freq, count * sizeof(int));
    *num_values = count;

    free(temp_values);
    free(temp_freq);
    free(corr);
}

int main() {
    srand(time(NULL));
    int N = 8192;
    int l = 64;
    int trials = 30;
    int threshold = 1000;  // ~12% of max autocorrelation 8192
    unsigned char s_legit[N / 8];
    read_preamble("lfsr_legit_8192.bin", N, s_legit);

    int all_values[10000];  // Increased size for all possible values
    int all_freq[10000];
    int total_values = 0;
    int success_count = 0;

    int *values = malloc(N * sizeof(int));
    int *frequencies = malloc(N * sizeof(int));
    if (!values || !frequencies) { perror("Failed to allocate memory"); exit(1); }

    for (int trial = 0; trial < trials; trial++) {
        unsigned char k_prime[16];
        for (int i = 0; i < 16; i++) k_prime[i] = rand() % 256;
        unsigned int init_state = rand() % (1 << 13);
        if (init_state == 0) init_state = 1;
        unsigned char s_prime[N / 8];
        generate_forged_preamble(k_prime, l, N, init_state, s_prime);

        int num_values;
        compute_crosscorrelation(s_legit, s_prime, N, values, frequencies, &num_values);

        // Store all values across trials
        for (int i = 0; i < num_values; i++) {
            int found = 0;
            for (int j = 0; j < total_values; j++) {
                if (all_values[j] == values[i]) {
                    all_freq[j] += frequencies[i];
                    found = 1;
                    break;
                }
            }
            if (!found) {
                all_values[total_values] = values[i];
                all_freq[total_values] = frequencies[i];
                total_values++;
            }
            if (values[i] >= threshold) success_count++;  // Count successes separately
        }
    }

    printf("Cross-correlation (LFSR Degree 13 Attack, Length %d, %d trials, Threshold %d):\n", 
           N, trials, threshold);
    for (int i = 0; i < total_values; i++) {
        printf("Value: %d, Frequency: %d\n", all_values[i], all_freq[i]);
    }
    printf("Successful attempts: %d out of %d\n", success_count, trials);

    free(values);
    free(frequencies);
    return 0;
}