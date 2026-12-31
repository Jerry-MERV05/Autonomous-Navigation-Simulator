#include "../include/environment.hpp"

#include <vector>
#include <cstddef> //size_t, null_ptr, etc...
#include <stdexcept>

using namespace std;

namespace{ // **Makes the helper function available throughout environment.cpp but keeps it private to that source file, avoiding name conflicts with other files.

    /*This helper function prevents a negative number from becoming a huge positive size for twoDGrid*/
    size_t checkDimensions(const int value) const{
        if (value < 0 )
        {
            throw invalid_argument("Grid dimensions cannot be negative");
        }

        return static_cast<size_t>(value);
        
    }
}

Environment::Environment(int rows, int columns) : // Note to self: ':' introduces the member initializer (it’s part of the constructor declaration). 
    twoDGrid(checkDimensions(rows), vector<int>(checkDimensions(columns), 0)), rows(rows), columns(columns) {} // Each member(value) directly initializes one member before the constructor body runs
// Assigning values inside the body would, instead, initialize the members first with default values and assign afterward; the initializer list sets them directly

void Environment::addObstacle(const tuple<int, int>& coordinate){ // Places an obstacle at a valid position
    int x = get<0>(coordinate);
    int y = get<1>(coordinate);

    if (!isWithinBounds({x, y})) // Check if we are not accessing an out-of-bound position
    {
        throw out_of_range("Obstacle coordinates are outside the grid");
    }
    
    twoDGrid[y][x] = 1; // Arbitrarily, 1 means there is an obstacle and 0 means it is traversable (not occupied)
}

void Environment::removeObstacle(const tuple<int, int>& coordinate){ // Removes an existing obstacle at a valid position
    int x = get<0>(coordinate);
    int y = get<1>(coordinate);

    if (!isWithinBounds({x, y})) // Check if we are not accessing an out-of-bound position
    {
        throw out_of_range("Obstacle coordinates are outside the grid");
    }

    twoDGrid[y][x] = 0;
}

bool Environment::isWithinBounds(const tuple<int, int>& coordinate) const{ // Checks whether coordinates are valid.
    int x = get<0>(coordinate);
    int y = get<1>(coordinate);

    return x >= 0 && y >= 0 && static_cast<size_t>(y) < twoDGrid.size() && static_cast<size_t>(x) < twoDGrid[y].size(); // use static_cast to avoid converting negative numbers into huger positive numbers
    
}

bool Environment::isTraversable(const tuple<int, int>& coordinate) const{ //  Checks whether a position is occupied.
    int x = get<0>(coordinate);
    int y = get<1>(coordinate);

    return isWithinBounds({x, y}) && twoDGrid[y][x] != 1; // To be traversable, the position needs to be valid and not occupied
}

int Environment::getColumns() const{ // Returns the environment's width.
    return columns;
}

int Environment::getRows() const{ // Returns the environment's height.
    return rows;
}
