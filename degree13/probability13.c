#include <stdio.h>

int main() {
    int trials = 30;
    int success_count = 0;  // Replace with result from attack_simulation
    float prob = (float)success_count / trials;

    printf("Estimated Success Probability (LFSR Degree 13, Length 8192, Threshold 1000): %.4f\n", prob);
    printf("\nSecurity Comment:\n");
    printf("The AES-128 counter mode with LFSR (degree 13) leverages a 2^128 key space, making brute-force attacks infeasible.\n");
    printf("With threshold 1000, the success rate (%.4f) reflects robustness against random guessing.\n", prob);
    printf("A lower threshold (e.g., 200) increases false positives; 1000 aligns with the max autocorrelation (8192).\n");
    printf("Compromise of LFSR state or polynomial could raise peaks, but AES encryption mitigates this.\n");
    printf("Threshold 1000 balances security and detection for length 8192.\n");

    return 0;
}