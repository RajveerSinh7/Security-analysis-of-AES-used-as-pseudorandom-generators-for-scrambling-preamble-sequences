import matplotlib.pyplot as plt
import pandas as pd

# List of CSV files to plot
csv_files = [
    
    ("autocorr_lfsr_2048.csv", "LFSR Degree 11 (Length 2048)")
    # Add standard counter CSVs if generated
    # ("autocorr_std_2048.csv", "Standard Counter (Length 2048)"),
    # ("autocorr_std_4096.csv", "Standard Counter (Length 4096)"),
    # ("autocorr_std_8192.csv", "Standard Counter (Length 8192)")
]

def plot_autocorr_from_csv(csv_file, title):
    # Read CSV
    data = pd.read_csv(csv_file)
    values = data['Value']
    frequencies = data['Frequency']

    # Plot
    plt.figure(figsize=(12, 6))
    plt.bar(values, frequencies, color='skyblue', edgecolor='black')
    plt.title(f'Autocorrelation: {title}')
    plt.xlabel('Autocorrelation Value')
    plt.ylabel('Frequency')
    plt.grid(True, alpha=0.3)
    plt.tight_layout()

    # Save plot
    output_file = csv_file.replace('.csv', '.png')
    plt.savefig(output_file)
    plt.close()
    print(f"Saved plot: {output_file}")

# Generate plots
for csv_file, title in csv_files:
    plot_autocorr_from_csv(csv_file, title)