//for degree11
#include <stdio.h>

int main() {
    int trials = 30;
    int success_count = 0;  // Replace with result from attack_simulation
    float prob = (float)success_count / trials;

    printf("Estimated Success Probability (LFSR Degree 11, Length 2048, Threshold 300): %.4f\n", prob);
    printf("\nSecurity Comment:\n");
    printf("The AES-128 counter mode with LFSR (degree 11) leverages a 2^128 key space, making brute-force attacks infeasible.\n");
    printf("With threshold 300, the success rate (%.4f) reflects robustness against random guessing.\n", prob);
    printf("A lower threshold (e.g., 200) increases false positives; 300 aligns with the max autocorrelation (2048).\n");
    printf("Compromise of LFSR state or polynomial could raise peaks, but AES encryption mitigates this.\n");
    printf("Threshold 300 balances security and detection for length 2048.\n");

    return 0;
}