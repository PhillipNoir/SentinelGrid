/**
 * @file SimulationEngine.hpp
 * @brief Class for the simulation engine
 * @author Sergio "Phillip Noir" Gonzalez
 * @date 07-05-2026
 */

#pragma once

#include "Grid.hpp"
#include "IncidentManager.hpp"
#include <array>
#include <chrono>
#include <cstdint>
#include <optional>
#include "Drone.hpp"

namespace SentinelGrid {

// Forward declaration to break circular dependencies. 
// We will define the Drone class next.
//class Drone;

/**
 * @brief Defines the operational strategy assigned to the drone fleet.
 */
enum class PatrolStrategy : uint8_t {
    Random,     ///< Baseline: Drones move to a random adjacent sector.
    Greedy,     ///< Prim/Kruskal inspired: Prioritizes nearest unvisited sectors.
    Cyclic      ///< TSP/Christofides inspired: Follows a predefined Hamiltonian-like path.
};

/**
 * @brief Aggregates the exact performance metrics required for benchmarking.
 */
struct SimulationMetrics {
    float coverage_percentage{0.0f};       ///< % of sectors observed.
    float total_energy_consumed{0.0f};     ///< Total battery drained across the fleet.
    uint32_t iterations_to_detect{0};      ///< Ticks elapsed until an incident is found.
    uint32_t incidents_detected{0};        ///< Total incidents successfully intercepted.
    float total_distance_traveled{0.0f};   ///< Accumulated path cost.
    std::chrono::microseconds exec_time{0};///< Pure CPU time spent running the algorithm.
};

/**
 * @brief The core orchestrator for the UAV surveillance simulation.
 * * Manages the discrete time steps (ticks), coordinates the Grid and IncidentManager,
 * executes the selected drone strategy, and calculates final metrics.
 */
class SimulationEngine {
public:
    /// @brief Total number of drones in the fleet.
    static constexpr int8_t kNumDrones = 4;
    
    /// @brief Starting coordinate for all drones (Sector F corresponds to X=1, Y=1).
    static constexpr Coordinate kStartLocation = {1, 1};

    /**
     * @brief Constructs a new simulation scenario.
     * * @param strategy The algorithmic approach the drones will use.
     * @param seed Optional seed for 100% deterministic, reproducible benchmarks.
     */
    explicit SimulationEngine(PatrolStrategy strategy, std::optional<uint32_t> seed = std::nullopt);

    /**
     * @brief Executes the simulation loop until all drones deplete their battery.
     * * @return SimulationMetrics The aggregated statistical results of the run.
     */
    [[nodiscard]] SimulationMetrics run();

private:
    Grid grid_;
    IncidentManager incident_mgr_;
    PatrolStrategy current_strategy_;
    
    // The fleet will be stored in contiguous stack memory.
    std::array<Drone, kNumDrones> fleet_;

    SimulationMetrics metrics_;
    uint32_t current_tick_{0};

    /**
     * @brief Advances the simulation state by one discrete step.
     * @return true if the simulation should continue, false if all batteries are dead.
     */
    [[nodiscard]] bool tick();

    /**
     * @brief Evaluates if the active incident has fallen within the visual range of any drone.
     * @return true if detected, false otherwise.
     */
    [[nodiscard]] bool checkDetections();

    /**
     * @brief Executes Dijkstra's algorithm to find the optimal path from the 
     * closest drone to the incident, moving the drone and deducting energy.
     */
    void dispatchClosestDrone();
};

}