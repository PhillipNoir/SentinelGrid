#include <gtest/gtest.h>
#include "Grid.hpp"
#include "Drone.hpp"
#include <cmath>

namespace SentinelGrid::Tests {

// Validate 1D array indexing
TEST(GridTests, FlatIndexMathIsFlawless) {
    EXPECT_EQ(Grid::getIndex({0, 0}), 0);
    EXPECT_EQ(Grid::getIndex({3, 0}), 3);
    EXPECT_EQ(Grid::getIndex({0, 1}), 4);
    EXPECT_EQ(Grid::getIndex({3, 3}), 15);
}

// Validate boundary checks
TEST(GridTests, BoundaryChecks) {
    EXPECT_TRUE(Grid::isValid({0, 0}));
    EXPECT_TRUE(Grid::isValid({3, 3}));
    EXPECT_FALSE(Grid::isValid({-1, 0}));
    EXPECT_FALSE(Grid::isValid({4, 4}));
}

// Validate Octile distance calculation (Our O(1) Dijkstra)
TEST(MathTests, OctileDistanceLogic) {
    Coordinate incident{3, 3}; // Bottom-right corner
    Coordinate drone_pos{1, 1}; // Center (Sector F)
    
    int8_t dx = std::abs(drone_pos.x - incident.x);
    int8_t dy = std::abs(drone_pos.y - incident.y);
    
    // From {1,1} to {3,3} is 2 diagonal moves. Expected cost: 2 * 1.5 = 3.0
    float path_cost = Drone::kOrthogonalCost * std::abs(dx - dy) + 
                      Drone::kDiagonalCost * std::min(dx, dy);
                      
    EXPECT_FLOAT_EQ(path_cost, 3.0f);
}

}