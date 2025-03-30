1) requirements: openssl

2) command to run codes with codes using openssl :
   
   -> gcc -o parta parta.c -lcrypto -I/opt/homebrew/Cellar/openssl@3/3.4.1/include -L/opt/homebrew/Cellar/openssl@3/3.4.1/lib
   
   -> ./parta.c

3) Steps to analyze:
 -run parta.c to check autocorrelation of 2 counter methods: lfsr and incremental
 -go to each degree folder and run in following order:
   
    3.1) generate_lfsr11.c -> generates a preamble-lfsr sequence for degree 11 (s)
    3.2) attack_simulation.c -> simulates an attack forging the sequence generated in above code (s`)
                             -> computes crosscorrelation between s and s`
   
    3.3) autocorr.c -> calculates the autocorrelation over all N shifts, aggregates them into autocorrelation values and their frequencies
    3.4) convert_csv.c -> export the results to CSV format
    3.5) drawgraph.py -> reads CSV data, creates a bar plot where autocorrelation values are plotted on x-axis & frequencies on y-axis
    3.6) probability.c -> calculates success probability as ratio of successes to trials
