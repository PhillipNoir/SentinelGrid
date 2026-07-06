/**
 * @file Grid.cpp
 * @brief Implementation of the Grid class for the autonomous drone surveillance simulation.
 */

#include "Grid.hpp"
#include <cassert>

namespace SentinelGrid {

Grid::Grid() noexcept {
    // Initialize the flat 1D array sequentially to maximize CPU cache hit rate.
    for (int8_t y = 0; y < kHeight; ++y) {
        for (int8_t x = 0; x < kWidth; ++x) {
            const int8_t index = getIndex({x, y});
            sectors_[index].position = {x, y};
            
            // ASCII math: 'A' is 65, so index 0 becomes 'A', index 1 becomes 'B', up to 'P'.
            sectors_[index].id = static_cast<char>('A' + index);
        }
    }
}

Sector& Grid::getSector(const Coordinate& coord) {
    // assert() provides critical safety in Debug builds and zero overhead in Release builds.
    assert(isValid(coord) && "SentinelGrid Error: Coordinate out of bounds!");
    return sectors_[getIndex(coord)];
}

const Sector& Grid::getSector(const Coordinate& coord) const {
    assert(isValid(coord) && "SentinelGrid Error: Coordinate out of bounds!");
    return sectors_[getIndex(coord)];
}

std::vector<Coordinate> Grid::getNeighbors(const Coordinate& center) const {
    assert(isValid(center) && "SentinelGrid Error: Center coordinate out of bounds!");
    
    std::vector<Coordinate> neighbors;
    // Pre-allocate maximum possible neighbors to eliminate heap reallocations during pathfinding.
    neighbors.reserve(8); 

    // Statically define the 8 possible directions (N, NE, E, SE, S, SW, W, NW).
    // Using std::array avoids runtime overhead.
    constexpr std::array<Coordinate, 8> directions{{
        {0, -1}, {1, -1}, {1, 0}, {1, 1},
        {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}
    }};

    // Iterate through all possible directions and filter out invalid bounds.
    for (const auto& dir : directions) {
        Coordinate neighbor{
            static_cast<int8_t>(center.x + dir.x),
            static_cast<int8_t>(center.y + dir.y)
        };

        if (isValid(neighbor)) {
            neighbors.push_back(neighbor);
        }
    }

    return neighbors;
}

}