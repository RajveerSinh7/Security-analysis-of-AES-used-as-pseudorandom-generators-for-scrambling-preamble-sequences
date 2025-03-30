//Compute Autocorrelation for Two Different Counters and Three Lengths

/*Objective:
Compute the autocorrelation of sequence s for standard counter and LFSR counter at lengths 2048, 4096, and 8192 bits, listing values and frequencies.
*/
//command to run:
//gcc -o parta parta.c -lcrypto -I/opt/homebrew/Cellar/openssl@3/3.4.1/include -L/opt/homebrew/Cellar/openssl@3/3.4.1/lib


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/aes.h>

// LFSR structure
typedef struct {
    int degree;
    unsigned int state;
    unsigned int mask;  // Feedback polynomial mask
    int period;
} LFSR;

// Initialize LFSR
void init_lfsr(LFSR *lfsr, int degree) {
    lfsr->degree = degree;
    lfsr->state = 1 << (degree - 1);  // Initial state: (1, 0, ..., 0)
    lfsr->period = (1 << degree) - 1;
    switch (degree) {
        case 11: lfsr->mask = (1 << 11) | (1 << 2) | 1; break;  // x^11 + x^2 + 1
        case 12: lfsr->mask = (1 << 12) | (1 << 6) | (1 << 4) | (1 << 1) | 1; break;  // x^12 + x^6 + x^4 + x + 1
        case 13: lfsr->mask = (1 << 13) | (1 << 4) | (1 << 3) | (1 << 1) | 1; break;  // x^13 + x^4 + x^3 + x + 1
        default: exit(1);
    }
}

// Generate next LFSR bit
int lfsr_next(LFSR *lfsr) {
    int feedback = 0;
    for (int i = 0; i < lfsr->degree; i++) {
        if (lfsr->mask & (1 << i)) feedback ^= (lfsr->state >> i) & 1;
    }
    int output = lfsr->state & 1;
    lfsr->state = (lfsr->state >> 1) | (feedback << (lfsr->degree - 1));
    return output;
}

// Generate AES sequence
void generate_sequence(unsigned char *key, int l, int counter_mode, LFSR *lfsr, unsigned char *s, int N) {
    AES_KEY aes_key;
    AES_set_encrypt_key(key, 128, &aes_key);
    unsigned char t_i[16];
    unsigned char s_i[16];
    int s_idx = 0;

    for (int i = 0; i < l; i++) {
        if (counter_mode == 1) {  // Standard counter
            unsigned int counter = 1 + i;
            memset(t_i, 0, 16);
            t_i[12] = (counter >> 24) & 0xFF;
            t_i[13] = (counter >> 16) & 0xFF;
            t_i[14] = (counter >> 8) & 0xFF;
            t_i[15] = counter & 0xFF;
        } else {  // LFSR counter
            for (int j = 0; j < 16; j++) {
                unsigned char byte = 0;
                for (int k = 0; k < 8; k++) {
                    byte |= lfsr_next(lfsr) << (7 - k);
                }
                t_i[j] = byte;
            }
        }
        AES_encrypt(t_i, s_i, &aes_key);
        memcpy(s + s_idx, s_i, 16);
        s_idx += 16;
    }
}

// Compute autocorrelation
void compute_autocorrelation(unsigned char *s, int N, int *values, int *frequencies, int *num_values) {
    int corr[N];
    for (int tau = 0; tau < N; tau++) {
        int sum = 0;
        for (int j = 0; j < N; j++) {
            int s_j = (s[j >> 3] >> (7 - (j & 7))) & 1 ? -1 : 1;  // Map 0->1, 1->-1
            int s_shift = (s[((j + tau) % N) >> 3] >> (7 - ((j + tau) % N & 7))) & 1 ? -1 : 1;
            sum += s_j * s_shift;
        }
        corr[tau] = sum;
    }

    int temp_values[N];
    int temp_freq[N];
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
    *num_values = count;
    memcpy(values, temp_values, count * sizeof(int));
    memcpy(frequencies, temp_freq, count * sizeof(int));
}

int main() {
    unsigned char key[16] = {0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};  // 1110^126
    int lengths[] = {2048, 4096, 8192};
    int l_values[] = {16, 32, 64};
    int degrees[] = {11, 12, 13};  // LFSR degrees for each length

    for (int idx = 0; idx < 3; idx++) {
        int N = lengths[idx];
        int l = l_values[idx];
        unsigned char s[N / 8];
        int values[N];
        int frequencies[N];
        int num_values;

        // Standard Counter
        generate_sequence(key, l, 1, NULL, s, N);
        compute_autocorrelation(s, N, values, frequencies, &num_values);
        printf("Autocorrelation (Standard Counter, Length %d):\n", N);
        for (int i = 0; i < num_values; i++) {
            printf("Value: %d, Frequency: %d\n", values[i], frequencies[i]);
        }
        printf("\n");

        // LFSR Counter
        LFSR lfsr;
        init_lfsr(&lfsr, degrees[idx]);
        generate_sequence(key, l, 0, &lfsr, s, N);
        compute_autocorrelation(s, N, values, frequencies, &num_values);
        printf("Autocorrelation (LFSR Degree %d, Length %d):\n", degrees[idx], N);
        for (int i = 0; i < num_values; i++) {
            printf("Value: %d, Frequency: %d\n", values[i], frequencies[i]);
        }
        printf("\n");
    }

    return 0;
}