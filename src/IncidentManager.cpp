/**
 * @file IncidentManager.cpp
 * @brief Implementation of the deterministic random incident generator.
 */

#include "IncidentManager.hpp"

namespace SentinelGrid {

IncidentManager::IncidentManager(std::optional<uint32_t> seed)
    // std::uniform_int_distribution requires at least 16-bit integers per the C++ standard.
    : x_dist_(0, Grid::kWidth - 1),
      y_dist_(0, Grid::kHeight - 1) {
    
    if (seed.has_value()) {
        rng_.seed(seed.value());
    } else {
        std::random_device rd;
        rng_.seed(rd());
    }

    // Initialize the first incident immediately upon creation.
    spawnNewIncident();
}

Coordinate IncidentManager::update() {
    --remaining_iterations_;

    // If the lifespan expires, the incident relocates automatically.
    if (remaining_iterations_ <= 0) {
        spawnNewIncident();
    }

    return current_location_;
}

void IncidentManager::resolveIncident() noexcept {
    // Setting iterations to 0 ensures the NEXT call to update() 
    // will spawn a new incident, maintaining a clean state tick.
    remaining_iterations_ = 0;
}

void IncidentManager::spawnNewIncident() {
    // Safely cast the 16-bit random output down to our 8-bit Coordinate structure.
    current_location_.x = static_cast<int8_t>(x_dist_(rng_));
    current_location_.y = static_cast<int8_t>(y_dist_(rng_));
    
    remaining_iterations_ = kIncidentLifespan;
}

}