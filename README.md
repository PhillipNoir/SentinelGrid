# SentinelGrid

![C++](https://img.shields.io/badge/C++-23-blue.svg)
![CMake](https://img.shields.io/badge/CMake-3.10+-green.svg)
![Linux](https://img.shields.io/badge/OS-Linux-orange.svg)
![Google Test](https://img.shields.io/badge/Google_Test-1.12.1-orange.svg)
![Google Benchmark](https://img.shields.io/badge/Google_Benchmark-v1.8.3-red.svg)
![License](https://img.shields.io/badge/License-MIT-green.svg)

C++ simulator for autonomous drone routing (Dijkstra, Kruskal, Christofides) in surveillance grids.

## Overview

SentinelGrid is a high-performance C++23 simulation engine designed to evaluate routing and coordination algorithms for autonomous drone fleets. The project models a 4x4 campus grid where 4 UAVs must maximize spatial coverage, minimize energy consumption, and intercept dynamically spawning incidents in real-time.

Built with a strict focus on low-level optimization and CPU cache locality, the engine avoids heap allocations during the active game loop by utilizing flat 1D `std::array` memory layouts. It is engineered for native execution on Linux environments, providing deterministic, reproducible benchmarking for theoretical graph algorithms applied to autonomous robotics.

## Theoretical Framework & Algorithm Complexity

[cite_start]This simulation bridges theoretical graph concepts with practical runtime execution, comparing three distinct operational strategies against dynamically changing incident states[cite: 718]:

### 1. Cyclic Patrol (TSP / Christofides)

* **Concept:** Solves the routing challenge by treating the campus as a Travelling Salesman Problem (TSP) where every node must be visited exactly once.
* **Complexity:** While the raw TSP is an NP-hard problem with a factorial complexity of $O(n!)$, theoretical approximations like Christofides guarantee a solution within $1.5 \times Cost(MST)$ in $O(V^{3})$ time.
* **Implementation:** SentinelGrid bypasses runtime calculation overhead by injecting a precalculated Hamiltonian cycle directly into the stack. This drops the execution complexity to an absolute $O(1)$, establishing a radar-like 100% sweep with zero branch-prediction penalties.

### 2. Greedy Coverage (Prim / Kruskal Inspired)

* **Concept:** Uses a greedy heuristic to dynamically expand coverage, heavily inspired by Minimum Spanning Tree (MST) algorithms. The drones constantly evaluate their surroundings to prioritize the nearest unvisited sectors.
* **Complexity:** Standard Prim's algorithm runs in $O(E \log V)$ and Kruskal in $O(E \log E)$. 
* **Implementation:** The drones perform localized lookups at each tick. While "intelligent" in theory, this strategy demonstrates the pitfalls of real-time heuristic decision-making, often falling into local minima and resulting in higher CPU execution times due to continuous memory polling.

### 3. Random Walk (Baseline)

* **Concept:** Drones select a valid adjacent sector using pseudo-random generation.
* **Implementation:** Serves as the statistical baseline to validate the efficiency of the optimized routing algorithms. 

### Incident Dispatch (Optimized Dijkstra)

* **Concept:** When an incident is detected, the system must dispatch the nearest active drone. 

* **Complexity:** A standard Dijkstra implementation requires $O((V+E)\log V)$ using priority queues.

* **Implementation:** Because the 4x4 grid lacks obstacles and utilizes fixed movement costs (1.0 orthogonal, 1.5 diagonal), SentinelGrid replaces the graph search with a closed-form Octile Distance mathematical formula. This drops the pathfinding complexity from $O((V+E)\log V)$ to $O(1)$, saving critical CPU cycles during the incident response phase.

## Architecture & Technologies

SentinelGrid is engineered with a strict adherence to modern C++ paradigms, focusing on deterministic execution and zero-cost abstractions. The system is divided into a purely mathematical core engine and an isolated data visualization pipeline.

* **Language:** C++23
* **Memory Architecture (Data Locality):** To prevent cache misses and heap fragmentation, the simulation eschews dynamic data structures like `std::vector<std::vector<T>>` in favor of flattened, 1D `std::array` configurations allocated entirely on the stack.
* **Build System:** CMake (3.24+) utilizing `FetchContent` for seamless, self-contained dependency management without polluting the host system.
* **Testing & Benchmarking:** Integrated with **GoogleTest (GTest)** for rigorous mathematical validation and **Google Benchmark** to profile execution times at the microsecond level.
* **Documentation:** Configured for automated **Doxygen** HTML/LaTeX generation to maintain academic standard code references.
* **Data Visualization:** A decoupled Python pipeline leveraging `pandas` and `seaborn` to process the CSV output from the simulation and render statistical variance graphs.

## Build & Run Instructions

The project is optimized for a native Linux terminal workflow. The build process will automatically fetch and compile the required C++ testing frameworks.

### Prerequisites
* A C++23 compatible compiler (e.g., GCC 13+ or Clang 16+)
* CMake (Version 3.24 or higher)
* Python 3.x (for data visualization)

### 1. Compiling the Simulation Core
Open your terminal at the root of the repository and execute the following commands to configure and build the highly optimized release binaries:

```bash
# Create the build directory
mkdir -p build && cd build

# Configure CMake for Release (enables -O3 and -march=native optimizations)
cmake -DCMAKE_BUILD_TYPE=Release ..

# Compile using all available CPU cores
make -j$(nproc)
```

### 2. Running the Validation Tests
Before running the simulation, verify the integrity of the mathematical models and the 1D flat-grid mapping:

```bash
./SentinelGrid_Tests
```
If all GTests pass, the engine is ready

### 3. Executing the Simulation Benchmark
Run the simulation with the desired parameters. The results will be exported to `simulation_results.csv`.

```bash
./SentinelGrid_Sim
```


### 4. Generating Performance Graphs
To visualize the algorithm complexity and behavioral data, use the decoupled Python script. It is highly recommended to use a virtual environment.

```bash
# Navigate to the scripts directory
cd ../scripts

# Set up and activate the Python virtual environment
python3 -m venv venv
source venv/bin/activate

# Install the required data science libraries
pip install pandas matplotlib seaborn

# Run the visualization script
python3 plot_metrics.py
```

The script will read the CSV and output performance_metrics.png into your current directory, illustrating the operational differences betweem the routing algorithms.

## Author

Sergio "Phillip Noir" Gonzalez Cruz -- Computer Engineering Student and video game enthusiast. This project was completed as a requirement for the Analysis and Design of Algorithms course at Universidad Autonoma Metropolitana (UAM Azcapotzalco). If it has helped you, please consider giving it a star! or buying me a coffee:

https://coff.ee/phillipnoir