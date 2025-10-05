# AES-128 Preamble Scrambling Analysis

## Overview

This project evaluates the security of AES-128 used as a pseudorandom generator for preamble sequence scrambling. Two counter mechanisms are analyzed:

1. **Standard Incremental Counter (Case 1)**
2. **LFSR-based Counter (Case 2)**

We assess autocorrelation properties, simulate attack attempts, and estimate the probability of successfully forging sequences.

## Requirements

- GCC compiler
- OpenSSL library (e.g., `/opt/homebrew/Cellar/openssl@3/3.4.1`)
- Python 3
- Pandas
- Matplotlib

## Compilation & Execution

Compile the C programs using OpenSSL:

```bash
gcc -o parta parta.c -lcrypto -I/opt/homebrew/Cellar/openssl@3/3.4.1/include -L/opt/homebrew/Cellar/openssl@3/3.4.1/lib
```

Run the executable:

```bash
./parta
```

## Analysis Workflow

For each LFSR degree (11, 12, 13), follow these steps:

1. **Generate LFSR Sequence**

```bash
generate_lfsr11.c  # Generates legitimate preamble sequence `s` for degree 11
```

2. **Attack Simulation**

```bash
attack_simulation11.c  # Simulates forged sequences and computes cross-correlation with `s`
```

3. **Autocorrelation Calculation**

```bash
autocorr11.c  # Computes autocorrelation over all shifts
```

4. **Export to CSV**

```bash
convertcsv11.c  # Saves autocorrelation values and frequencies to `autocorr_lfsr_2048.csv`
```

5. **Visualization**

```bash
python drawgraph11.py  # Generates bar plot from CSV
```

6. **Probability Analysis**

```bash
probability11.c  # Calculates success probability of attack
```

## Notes

- Adjust filenames and lengths for degrees 12 and 13.
- Autocorrelation maps bits to ±1 and treats sequences as periodic.
- Attack simulations iterate 30 times, with thresholds set to \~15% of the maximum autocorrelation.
- Probability analysis provides insights on AES-128 robustness and LFSR vulnerabilities.

## Directory Structure

```
project_root/
│
├── parta.c
├── degree11/
│   ├── generate_lfsr11.c
│   ├── attack_simulation11.c
│   ├── autocorr11.c
│   ├── convertcsv11.c
│   ├── drawgraph11.py
│   └── probability11.c
├── degree12/ ...
├── degree13/ ...
└── README.md
```

## Author

Rajveer Jadav

## Fun Fact

Even AES can't escape autocorrelation analysis!

