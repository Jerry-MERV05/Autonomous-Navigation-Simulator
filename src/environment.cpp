#include "../include/environment.hpp"

#include <vector>
#include <cstddef>
#include <stdexcept>

using namespace std;

namespace{
    size_t checkDimensions(const int value) const{
        if (value < 0 )
        {
            throw invalid_argument("Grid dimensions cannot be negative");
        }

        return static_cast<size_t>(value);
        
    }
}

Environment::Environment(int rows, int columns) : 
    twoDGrid(checkDimensions(rows), vector<int>(checkDimensions(columns), 0)), rows(rows), columns(columns) {}

void Environment::addObstacle(const tuple<int, int>& coordinate){
    int x = get<0>(coordinate);
    int y = get<1>(coordinate);

    if (!isWithinBounds({x, y}))
    {
        throw out_of_range("Obstacle coordinates are outside the grid");
    }
    
    twoDGrid[y][x] = 1;
}

void Environment::removeObstacle(const tuple<int, int>& coordinate){
    int x = get<0>(coordinate);
    int y = get<1>(coordinate);

    if (!isWithinBounds({x, y}))
    {
        throw out_of_range("Obstacle coordinates are outside the grid");
    }

    twoDGrid[y][x] = 0;
}

bool Environment::isWithinBounds(const tuple<int, int>& coordinate) const{
    int x = get<0>(coordinate);
    int y = get<1>(coordinate);

    return x >= 0 && y >= 0 && static_cast<size_t>(y) < twoDGrid.size() && static_cast<size_t>(x) < twoDGrid[y].size();
    
}

bool Environment::isTraversable(const tuple<int, int>& coordinate) const{
    int x = get<0>(coordinate);
    int y = get<1>(coordinate);

    return isWithinBounds({x, y}) && twoDGrid[y][x] != 1;
}

int Environment::getColumns() const{
    return columns;
}

int Environment::getRows() const{
    return rows;
}
