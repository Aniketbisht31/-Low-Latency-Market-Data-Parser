import pandas as pd
import matplotlib.pyplot as plt
import os

def plot():
    csv = "benchmarks/results.csv"
    if not os.path.exists(csv):
        print("No results found. Run parser first.")
        return

    df = pd.read_csv(csv)
    plt.figure(figsize=(10, 5))
    
    plt.subplot(1, 2, 1)
    plt.hist(df['latency_ns'], bins=100, color='blue', alpha=0.7)
    plt.title("Latency Distribution (ns)")
    plt.xlabel("Nanoseconds")
    
    plt.subplot(1, 2, 2)
    plt.boxplot(df['latency_ns'])
    plt.title("Latency Quantiles")
    
    plt.savefig("benchmarks/latency_plot.png")
    print("Graph saved to benchmarks/latency_plot.png")

if __name__ == "__main__":
    plot()
