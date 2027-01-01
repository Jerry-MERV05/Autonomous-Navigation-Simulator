#include "../include/robot.hpp"
#include "../include/environment.hpp"
#include <cmath>
#include <stdexcept>

using namespace std;

Robot::Robot(const Environment& environment, tuple<int, int> pos) : position(pos), env(environment){
    if (!env.isTraversable(position))
    {
        throw invalid_argument("Initial robot position is invalid or not traversable");
    }
    
} // Robot constructor

bool Robot::checkDistance(const tuple<int, int> coordinate) const{
    int d; // Stores the combine Manhattan distance 

    tuple<int, int> to = coordinate; // Target coordinate
    tuple<int, int> from = position; // Robot's current position

    int dx = get<0>(to) - get<0>(from); // x_2-x_1
    int dy = get<1>(to) - get<1>(from); // y_2-y_1

    d = abs(dx) + abs(dy);

    return d == 1; // Retruns whether it is exactly one cell away
};

tuple<int, int> Robot::getPosition() const{
    return position; // Returns the Robot's current coordinates.
}; 

bool Robot::moveTo(const tuple<int, int> coordinate){
    // Validates coordinates with the environment and prevents jumps by moving exactly 1 cell
    if (env.isTraversable(coordinate) && checkDistance(coordinate))
    {
        position = coordinate; // Update Robot position

        return true;
    }

    return false;
    
};
