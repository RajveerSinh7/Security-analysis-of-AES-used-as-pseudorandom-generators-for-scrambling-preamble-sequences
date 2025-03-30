#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compute_autocorrelation(const char *filename, int N, const char *csv_filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) { perror("Failed to open bin file"); exit(1); }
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

    FILE *csv_fp = fopen(csv_filename, "w");
    if (!csv_fp) { perror("Failed to open csv file"); exit(1); }
    fprintf(csv_fp, "Value,Frequency\n");
    for (int i = 0; i < count; i++) {
        fprintf(csv_fp, "%d,%d\n", values[i], freq[i]);
    }
    fclose(csv_fp);

    printf("Saved autocorrelation to %s\n", csv_filename);

    free(s);
    free(corr);
    free(values);
    free(freq);
}

int main() {
    // Assuming .bin files are in respective degree folders
    //compute_autocorrelation("degree11/lfsr_legit_2048.bin", 2048, "autocorr_lfsr_2048.csv");
    compute_autocorrelation("lfsr_legit_4096.bin", 4096, "autocorr_lfsr_4096.csv");
    //compute_autocorrelation("degree13/lfsr_legit_8192.bin", 8192, "autocorr_lfsr_8192.csv");

    // Add standard counter .bin files if you have them (e.g., from generate_standard.c)
    // compute_autocorrelation("degree11/standard_2048.bin", 2048, "autocorr_std_2048.csv");
    // compute_autocorrelation("degree12/standard_4096.bin", 4096, "autocorr_std_4096.csv");
    // compute_autocorrelation("degree13/standard_8192.bin", 8192, "autocorr_std_8192.csv");

    return 0;
}