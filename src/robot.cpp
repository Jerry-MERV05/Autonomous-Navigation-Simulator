#include "../include/robot.hpp"
#include "../include/environment.hpp"

#include <vector>

using namespace std;

Robot::Robot(const Environment& environment) : position (0, 0), env(environment){}

tuple<int, int> Robot::getPosition(){
    return position;
}; 

bool Robot::moveTo(const tuple<int, int> coordinate){
    if (env.isWithinBounds(coordinate) && env.isTraversable(coordinate))
    {
        position = coordinate;

        return true;
    }

    return false;
    
};
