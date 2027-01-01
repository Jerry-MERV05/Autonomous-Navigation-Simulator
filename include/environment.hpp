/**
 * @brief Represents a 2D grid environment.
 *
 * Coordinate convention:
 * - Origin (0, 0) is at the top-left corner.
 * - X increases rightward; Y increases downward.
 * - Coordinates use (x, y) ordering.
 * - Grid cells are accessed as grid[y][x].
 */

#ifndef ENVIRONMENT_HEADER_HPP
#define ENVIRONMENT_HEADER_HPP

#include <vector>
#include <tuple>

using namespace std;

class Environment {
    private:
        vector<vector<int>> twoDGrid; //Represents the 2D environment

        int rows; // x
        int columns; // y

    public:
        void addObstacle(const tuple<int, int>& coordinate); // Places an obstacle at a valid position
        void removeObstacle(const tuple<int, int>& coordinate); // Removes an existing obstacle at a valid position
        bool isWithinBounds(const tuple<int, int>& coordinate) const; // Checks whether coordinates are valid
        bool isTraversable(const tuple<int, int>& coordinate) const; // Checks whether a given coordinate is traversable (not occupied)
        int getColumns() const; // Returns the width of the environment
        int getRows() const; // Returns the height of the environment

        Environment(int rows, int columns); // Constructor to initialize the 2D sapce environment
};

#endif
 
