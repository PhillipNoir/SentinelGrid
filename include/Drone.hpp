/**
 * @file Drone.hpp
 * @brief Class for the drone
 * @author Sergio "Phillip Noir" Gonzalez
 * @date 07-05-2026
 */

#pragma once

#include "Grid.hpp"
#include <cstdint>
#include <vector>

namespace SentinelGrid {

/**
 * @brief Represents an autonomous UAV unit within the simulation.
 * * Manages spatial location, battery lifecycle, and calculates the 
 * dynamic Field of View (FOV) based on the grid constraints.
 */
class Drone {
public:
    /// @brief Maximum battery capacity at deployment.
    static constexpr float kMaxBattery = 100.0f;
    
    /// @brief Energy cost for moving North, South, East, or West.
    static constexpr float kOrthogonalCost = 1.0f;
    
    /// @brief Energy cost for moving diagonally.
    static constexpr float kDiagonalCost = 1.5f;

    /**
     * @brief Default constructor required for std::array initialization.
     */
    Drone() noexcept = default;

    /**
     * @brief Constructs a drone with a unique identifier and deployment coordinate.
     * * @param id Unique numeric identifier for the drone.
     * @param start_pos The initial deployment coordinate (Sector F).
     */
    explicit Drone(uint8_t id, Coordinate start_pos) noexcept;

    /**
     * @brief Executes a movement to a new coordinate, draining the corresponding battery.
     * * @param target The destination coordinate.
     * @param cost The energy cost of this specific movement.
     * @return true if the drone had enough battery and moved, false if it is dead.
     */
    bool move(Coordinate target, float cost) noexcept;

    /**
     * @brief Calculates the drone's current 360-degree Field of View.
     * * @param grid The simulation grid to calculate valid bounds against.
     * @return A vector of coordinates representing the up to 9 visible sectors.
     */
    [[nodiscard]] std::vector<Coordinate> getVisibleSectors(const Grid& grid) const;

    // --- Telemetry Getters --- //

    [[nodiscard]] uint8_t getId() const noexcept { return id_; }
    [[nodiscard]] Coordinate getLocation() const noexcept { return location_; }
    [[nodiscard]] float getBattery() const noexcept { return battery_; }
    
    /**
     * @brief Checks if the drone is still operational.
     * @return true if battery > 0, false otherwise.
     */
    [[nodiscard]] bool isActive() const noexcept { return battery_ > 0.0f; }

private:
    uint8_t id_{0};
    Coordinate location_{0, 0};
    float battery_{kMaxBattery};
};

}