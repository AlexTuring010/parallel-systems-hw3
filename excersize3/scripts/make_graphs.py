import os
import pandas as pd
import matplotlib.pyplot as plt

# Directory settings
SCRIPT_DIR = os.path.dirname(os.path.realpath(__file__))
PROJECT_DIR = os.path.abspath(os.path.join(SCRIPT_DIR, ".."))
DATA_DIR = os.path.join(PROJECT_DIR, "data")
GRAPHS_DIR = os.path.join(DATA_DIR, "graphs")

# Create the graphs directory if it doesn't exist
os.makedirs(GRAPHS_DIR, exist_ok=True)

# Find CSV data files
data_files = [f for f in os.listdir(DATA_DIR) if f.startswith("collected_data_for_") and f.endswith(".csv")]

# Generate graphs
for file in data_files:
    file_path = os.path.join(DATA_DIR, file)
    df = pd.read_csv(file_path)

    # Extract the dimension from the filename
    dimension = file.split("_for_")[1].split("_")[0]

    # Create a plot comparing execution times of both programs
    plt.figure(figsize=(10, 6))
    plt.plot(df['processes'], df['time_program_1'], marker='o', label="Program 1")
    plt.plot(df['processes'], df['time_program_2'], marker='o', label="Program 2", linestyle='--')

    plt.title(f"Comparison of Execution Times for n = {dimension}", fontsize=16)
    plt.xlabel("Number of Processes", fontsize=14)
    plt.ylabel("Time (seconds)", fontsize=14)
    plt.grid(True, linestyle='--', alpha=0.7)
    plt.legend(fontsize=12)

    # Save the graph
    graph_filename = f"comparison_graph_for_{dimension}_grid.png"
    graph_path = os.path.join(GRAPHS_DIR, graph_filename)
    plt.savefig(graph_path, bbox_inches='tight')
    plt.close()

    print(f"Graph saved: {graph_path}")

print("All comparison graphs have been generated and saved in ./data/graphs/")
