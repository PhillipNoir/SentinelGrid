/**
 * @file Drone.cpp
 * @brief Implementation of the autonomous UAV entity.
 */

#include "Drone.hpp"
#include <algorithm>
#include <cassert>

namespace SentinelGrid {

Drone::Drone(uint8_t id, Coordinate start_pos) noexcept
    : id_(id), location_(start_pos) {
    assert(Grid::isValid(start_pos) && "SentinelGrid Error: Drone deployed out of bounds!");
}

bool Drone::move(Coordinate target, float cost) noexcept {
    if (!isActive()) {
        return false; // Dead drones cannot move.
    }

    // Drain battery, clamping to 0.0f to avoid negative energy states.
    battery_ -= cost;
    if (battery_ < 0.0f) {
        battery_ = 0.0f;
    }

    location_ = target;
    return true;
}

std::vector<Coordinate> Drone::getVisibleSectors(const Grid& grid) const {
    // A drone always observes its own sector.
    std::vector<Coordinate> fov;
    
    // Reserve 9 to avoid any heap reallocations (1 current + up to 8 neighbors).
    fov.reserve(9);
    
    fov.push_back(location_);

    // Fetch surrounding valid sectors from the grid.
    std::vector<Coordinate> neighbors = grid.getNeighbors(location_);
    
    // Move semantics or simple insertion to transfer elements efficiently.
    fov.insert(fov.end(), neighbors.begin(), neighbors.end());

    return fov;
}

} 