/**
 * @file IncidentManager.hpp
 * @brief Class for the incident manager
 * @author Sergio "Phillip Noir" Gonzalez
 * @date 07-05-2026
 */

#pragma once

#include "Grid.hpp"
#include <random>
#include <optional>

namespace SentinelGrid {

/**
 * @brief Manages the lifecycle and randomized spawning of incidents within the grid.
 * * Utilizes the Mersenne Twister engine for high-quality, performant pseudo-random
 * number generation, allowing seed injection for deterministic benchmarking and testing.
 */
class IncidentManager {
public:
    /// @brief The exact number of iterations an incident remains active before moving[cite: 709].
    static constexpr int8_t kIncidentLifespan = 10;

    /**
     * @brief Constructs the manager with an optional seed for deterministic runs.
     * * @param seed Optional seed value. If not provided, std::random_device is used.
     */
    explicit IncidentManager(std::optional<uint32_t> seed = std::nullopt);

    /**
     * @brief Advances the simulation state for the active incident.
     * * If the incident's lifespan expires (10 iterations without detection), 
     * it vanishes and spawns in a new random location[cite: 710].
     * * @return The current coordinate of the incident.
     */
    Coordinate update();

    /**
     * @brief Retrieves the current location of the active incident.
     * * @return The 2D coordinate of the incident.
     */
    [[nodiscard]] Coordinate getCurrentLocation() const noexcept {
        return current_location_;
    }

    /**
     * @brief Marks the current incident as resolved, triggering a respawn on the next update.
     */
    void resolveIncident() noexcept;

private:
    /**
     * @brief Spawns a new incident at a random valid coordinate in the grid.
     */
    void spawnNewIncident();

    /// @brief Mersenne Twister pseudo-random number generator.
    std::mt19937 rng_;
    
    /// @brief Uniform distributions for X and Y grid coordinates.
    std::uniform_int_distribution<int8_t> x_dist_;
    std::uniform_int_distribution<int8_t> y_dist_;

    Coordinate current_location_;
    int8_t remaining_iterations_{0};
};

}