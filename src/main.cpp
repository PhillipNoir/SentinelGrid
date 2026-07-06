#include "SimulationEngine.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace SentinelGrid;

std::string strategyToString(PatrolStrategy s) {
    switch(s) {
        case PatrolStrategy::Random: return "Random";
        case PatrolStrategy::Greedy: return "Greedy";
        case PatrolStrategy::Cyclic: return "Cyclic";
        default: return "Unknown";
    }
}

int main() {
    const int kNumExperiments = 30;
    std::vector<PatrolStrategy> strategies = {
        PatrolStrategy::Random,
        PatrolStrategy::Greedy,
        PatrolStrategy::Cyclic
    };

    std::ofstream csv_file("simulation_results.csv");
    if (!csv_file.is_open()) {
        std::cerr << "Critical Error: Failed to create CSV file." << '\n';
        return 1;
    }

    // CSV Header
    csv_file << "Strategy,Iteration,Coverage_Pct,Energy_Consumed,Iterations_To_Detect,Incidents_Detected,Distance_Traveled,Exec_Time_us\n";

    std::cout << "Starting performance benchmark battery...\n";

    for (const auto& strategy : strategies) {
        for (int i = 1; i <= kNumExperiments; ++i) {
            // Pass 'i' as seed to ensure each strategy faces 
            // exactly the same random scenarios in its respective iteration.
            SimulationEngine engine(strategy, i);
            SimulationMetrics result = engine.run();

            csv_file << strategyToString(strategy) << ","
                     << i << ","
                     << result.coverage_percentage << ","
                     << result.total_energy_consumed << ","
                     << result.iterations_to_detect << ","
                     << result.incidents_detected << ","
                     << result.total_distance_traveled << ","
                     << result.exec_time.count() << "\n";
        }
    }

    csv_file.close();
    std::cout << "Experiments finished. Data exported to 'simulation_results.csv'\n";
    return 0;
}