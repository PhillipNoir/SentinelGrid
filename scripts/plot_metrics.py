import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns

# Configure plot aesthetics
sns.set_theme(style="whitegrid", palette="muted")

def generate_plots():
    try:
        # Load the simulation results
        df = pd.read_csv('../build/simulation_results.csv')
    except FileNotFoundError:
        print("Error: CSV file not found. Ensure the C++ simulation binary has been executed.")
        return

    # Create a figure with a 2x2 grid of subplots
    fig, axes = plt.subplots(2, 2, figsize=(14, 10))
    fig.suptitle('Performance Analysis: Autonomous Drones in 4x4 Grid', fontsize=16, fontweight='bold')

    # 1. Energy Consumed (Boxplot for distribution)
    sns.boxplot(ax=axes[0, 0], x='Strategy', y='Energy_Consumed', data=df)
    axes[0, 0].set_title('Total Energy Consumed')
    axes[0, 0].set_ylabel('Battery Units')
    axes[0, 0].set_xlabel('Strategy')

    # 2. Incidents Detected (Barplot with standard deviation)
    sns.barplot(ax=axes[0, 1], x='Strategy', y='Incidents_Detected', data=df, errorbar='sd')
    axes[0, 1].set_title('Incidents Detected (Average)')
    axes[0, 1].set_ylabel('Count')
    axes[0, 1].set_xlabel('Strategy')

    # 3. Grid Coverage (Violin plot to see density)
    sns.violinplot(ax=axes[1, 0], x='Strategy', y='Coverage_Pct', data=df, cut=0)
    axes[1, 0].set_title('Spatial Coverage Percentage')
    axes[1, 0].set_ylabel('Percentage (%)')
    axes[1, 0].set_xlabel('Strategy')

    # 4. CPU Execution Time (Log-scaled boxplot for algorithmic performance)
    sns.boxplot(ax=axes[1, 1], x='Strategy', y='Exec_Time_us', data=df)
    axes[1, 1].set_title('Algorithm Execution Time')
    axes[1, 1].set_ylabel('Microseconds (μs)')
    axes[1, 1].set_xlabel('Strategy')
    axes[1, 1].set_yscale('log') # Log scale is crucial for micro-times

    # Adjust layout to prevent overlapping text
    plt.tight_layout()
    
    # Save the output and display it
    plt.savefig('performance_metrics.png', dpi=300)
    print("Plots generated successfully: 'performance_metrics.png'")
    plt.show()

if __name__ == "__main__":
    generate_plots()