/**
 * @file Grid.hpp
 * @brief Class and structs for the grid structure
 * @author Sergio "Phillip Noir" Gonzalez
 * @date 07-04-2026
 */

#pragma once

#include <array>
#include <compare>
#include <cstdint>
#include <optional>
#include <vector>

namespace SentinelGrid {
    /**
 * @brief Represents a 2D spatial coordinate within the grid.
 */
struct Coordinate {
    int8_t x{0};
    int8_t y{0};

    /**
     * @brief Default three-way comparison operator for coordinate equality and ordering.
     */
    auto operator<=>(const Coordinate&) const = default;
    };

    /**
 * @brief Represents a single sector in the surveillance environment.
 */
struct Sector {
    Coordinate position;
    bool is_observed{false};
    bool has_incident{false};
    
    // Using chars 'A' through 'P' as defined in the simulation requirements
    char id{'A'}; 
};

/**
 * @brief Manages the 4x4 campus area using a flat 1D memory layout.
 * * This class isolates the spatial representation from the drone logic,
 * utilizing std::array for guaranteed contiguous stack memory allocation
 * to avoid heap fragmentation and cache misses during pathfinding.
 */
class Grid {
public:
    /// @brief The constant width of the campus grid.
    static constexpr int8_t kWidth = 4;
    
    /// @brief The constant height of the campus grid.
    static constexpr int8_t kHeight = 4;
    
    /// @brief The total number of sectors in the grid.
    static constexpr int8_t kTotalSectors = kWidth * kHeight;

    /**
     * @brief Constructs a new Grid, initializing all 16 sectors.
     */
    Grid() noexcept;

    /**
     * @brief Converts a 2D coordinate into a flat 1D array index.
     * * @param coord The 2D coordinate to convert.
     * @return The calculated 1D index.
     */
    [[nodiscard]] static constexpr int8_t getIndex(const Coordinate& coord) noexcept {
        return (coord.y * kWidth) + coord.x;
    }

    /**
     * @brief Validates if a given coordinate is strictly within the grid boundaries.
     * * @param coord The coordinate to evaluate.
     * @return true if the coordinate is within [0, kWidth-1] and [0, kHeight-1].
     * @return false otherwise.
     */
    [[nodiscard]] static constexpr bool isValid(const Coordinate& coord) noexcept {
        return coord.x >= 0 && coord.x < kWidth && coord.y >= 0 && coord.y < kHeight;
    }

    /**
     * @brief Retrieves a reference to the sector at the specified coordinate.
     * * @param coord The 2D coordinate of the desired sector.
     * @return A reference to the Sector.
     */
    [[nodiscard]] Sector& getSector(const Coordinate& coord);

    /**
     * @brief Retrieves a constant reference to the sector at the specified coordinate.
     * * @param coord The 2D coordinate of the desired sector.
     * @return A constant reference to the Sector.
     */
    [[nodiscard]] const Sector& getSector(const Coordinate& coord) const;

    /**
     * @brief Retrieves all valid adjacent coordinates (horizontal, vertical, and diagonal).
     * * @param center The coordinate from which to calculate adjacency.
     * @return A vector containing all valid neighboring coordinates.
     */
    [[nodiscard]] std::vector<Coordinate> getNeighbors(const Coordinate& center) const;

private:
    /// @brief The flat 1D array storing the grid sectors.
    std::array<Sector, kTotalSectors> sectors_;
};
}