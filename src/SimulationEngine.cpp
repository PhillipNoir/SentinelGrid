/**
 * @file SimulationEngine.cpp
 * @brief Core orchestrator for the UAV surveillance simulation.
 */

#include "SimulationEngine.hpp"
#include "Drone.hpp"
#include <algorithm>
#include <cmath>
#include <limits>

namespace SentinelGrid {

SimulationEngine::SimulationEngine(PatrolStrategy strategy, std::optional<uint32_t> seed)
    : incident_mgr_(seed), current_strategy_(strategy) {
    
    // Deploy all drones to the starting location (Sector F)
    for (int8_t i = 0; i < kNumDrones; ++i) {
        fleet_[i] = Drone(i, kStartLocation);
    }
}

SimulationMetrics SimulationEngine::run() {
    auto start_time = std::chrono::high_resolution_clock::now();

    // The Game Loop: Runs until all drones deplete their battery.
    while (tick()) {
        // Tick advances the simulation state intrinsically.
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    metrics_.exec_time = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);

    // Calculate final energy and coverage metrics
    float current_energy = 0.0f;
    for (const auto& drone : fleet_) {
        current_energy += drone.getBattery();
    }
    metrics_.total_energy_consumed = (kNumDrones * Drone::kMaxBattery) - current_energy;

    uint8_t observed_count = 0;
    for (int8_t y = 0; y < Grid::kHeight; ++y) {
        for (int8_t x = 0; x < Grid::kWidth; ++x) {
            if (grid_.getSector({x, y}).is_observed) {
                observed_count++;
            }
        }
    }
    metrics_.coverage_percentage = (static_cast<float>(observed_count) / Grid::kTotalSectors) * 100.0f;

    return metrics_;
}

bool SimulationEngine::tick() {
    current_tick_++;
    
    // 1. Check if fleet is dead
    bool any_alive = false;
    for (const auto& drone : fleet_) {
        if (drone.isActive()) {
            any_alive = true;
            break;
        }
    }
    if (!any_alive) return false;

    // 2. Update Incident
    incident_mgr_.update();

    // 3. Move Drones based on strategy
    for (auto& drone : fleet_) {
        if (!drone.isActive()) continue;

        Coordinate current_pos = drone.getLocation();
        std::vector<Coordinate> neighbors = grid_.getNeighbors(current_pos);
        Coordinate next_pos = current_pos;

        // --- STRATEGY IMPLEMENTATION ---
        if (current_strategy_ == PatrolStrategy::Random) {
            // Pick the first neighbor for raw baseline (could be randomized further with RNG)
            next_pos = neighbors.front(); 
        } 
        else if (current_strategy_ == PatrolStrategy::Greedy) {
            // Prioritize unvisited sectors (MST logic)
            bool found_unvisited = false;
            for (const auto& neighbor : neighbors) {
                if (!grid_.getSector(neighbor).is_observed) {
                    next_pos = neighbor;
                    found_unvisited = true;
                    break;
                }
            }
            if (!found_unvisited) {
                next_pos = neighbors.front(); // Fallback if surrounded by visited sectors
            }
        }
        else if (current_strategy_ == PatrolStrategy::Cyclic) {
            // Hamiltonian cycle mapping over the 16 indices for continuous coverage
            static constexpr std::array<int8_t, 16> cycle_map = {
                4, 2, 6, 0,   // 0->4, 1->2, 2->6, 3->0
                8, 1, 10, 3,  // 4->8, 5->1, 6->10, 7->3
                12, 5, 14, 7, // 8->12, 9->5, 10->14, 11->7
                13, 9, 15, 11 // 12->13, 13->9, 14->15, 15->11
            };
            int8_t current_idx = Grid::getIndex(current_pos);
            int8_t next_idx = cycle_map[current_idx];
            next_pos = { static_cast<int8_t>(next_idx % Grid::kWidth), static_cast<int8_t>(next_idx / Grid::kWidth) };
        }

        // Calculate move cost
        int8_t dx = std::abs(next_pos.x - current_pos.x);
        int8_t dy = std::abs(next_pos.y - current_pos.y);
        float cost = (dx == 1 && dy == 1) ? Drone::kDiagonalCost : Drone::kOrthogonalCost;
        
        drone.move(next_pos, cost);

        // Update Grid Vision
        auto fov = drone.getVisibleSectors(grid_);
        for (const auto& visible_coord : fov) {
            grid_.getSector(visible_coord).is_observed = true;
        }
    }

    // 4. Incident Detection & Dispatch
    if (checkDetections()) {
        dispatchClosestDrone();
    }

    return true;
}

bool SimulationEngine::checkDetections() {
    Coordinate incident = incident_mgr_.getCurrentLocation();
    
    for (const auto& drone : fleet_) {
        if (!drone.isActive()) continue;
        
        auto fov = drone.getVisibleSectors(grid_);
        for (const auto& view : fov) {
            if (view.x == incident.x && view.y == incident.y) {
                return true;
            }
        }
    }
    return false;
}

void SimulationEngine::dispatchClosestDrone() {
    Coordinate incident = incident_mgr_.getCurrentLocation();
    
    Drone* best_drone = nullptr;
    float min_cost = std::numeric_limits<float>::max();

    // O(1) Dijkstra using Octile Distance Math
    for (auto& drone : fleet_) {
        if (!drone.isActive()) continue;

        Coordinate pos = drone.getLocation();
        int8_t dx = std::abs(pos.x - incident.x);
        int8_t dy = std::abs(pos.y - incident.y);
        
        // Exact path cost in an 8-way grid without obstacles
        float path_cost = Drone::kOrthogonalCost * std::abs(dx - dy) + Drone::kDiagonalCost * std::min(dx, dy);

        if (path_cost < min_cost) {
            min_cost = path_cost;
            best_drone = &drone;
        }
    }

    if (best_drone != nullptr && best_drone->getBattery() >= min_cost) {
        // Execute the dispatch
        best_drone->move(incident, min_cost);
        
        // Log metrics
        metrics_.total_distance_traveled += min_cost;
        metrics_.incidents_detected++;
        metrics_.iterations_to_detect += current_tick_;
        
        // Resolve so the IncidentManager spawns a new one next tick
        incident_mgr_.resolveIncident();
    }
}

} 