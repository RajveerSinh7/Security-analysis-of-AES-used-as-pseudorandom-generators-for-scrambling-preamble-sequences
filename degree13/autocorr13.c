#include <stdio.h>
#include <stdlib.h>

void compute_autocorrelation(const char *filename, int N) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) { perror("Failed to open file"); exit(1); }
    unsigned char *s = malloc(N / 8);
    fread(s, 1, N / 8, fp);
    fclose(fp);

    int *corr = malloc(N * sizeof(int));
    for (int tau = 0; tau < N; tau++) {
        int sum = 0;
        for (int j = 0; j < N; j++) {
            int s_j = (s[j >> 3] >> (7 - (j & 7))) & 1 ? -1 : 1;
            int s_shift = (s[((j + tau) % N) >> 3] >> (7 - ((j + tau) % N & 7))) & 1 ? -1 : 1;
            sum += s_j * s_shift;
        }
        corr[tau] = sum;
    }

    int *values = malloc(N * sizeof(int));
    int *freq = malloc(N * sizeof(int));
    int count = 0;
    for (int i = 0; i < N; i++) {
        int found = 0;
        for (int j = 0; j < count; j++) {
            if (values[j] == corr[i]) {
                freq[j]++;
                found = 1;
                break;
            }
        }
        if (!found) {
            values[count] = corr[i];
            freq[count] = 1;
            count++;
        }
    }

    printf("Autocorrelation of %s (Length %d):\n", filename, N);
    for (int i = 0; i < count; i++) {
        printf("Value: %d, Frequency: %d\n", values[i], freq[i]);
    }

    free(s);
    free(corr);
    free(values);
    free(freq);
}

int main() {
    compute_autocorrelation("lfsr_legit_8192.bin", 2048);  // Adjust for each degree
    return 0;
}