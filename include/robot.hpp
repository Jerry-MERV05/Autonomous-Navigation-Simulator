#ifndef ROBOT_HEADER_HPP
#define ROBOT_HEADER_HPP

#include "environment.hpp"
#include <tuple>

using namespace std;

class Robot {
    private:
        tuple<int, int> position; // Robot's current position withing the 2d environment
        const Environment& env; // A reference to the current environment being simulated

        bool checkDistance(const tuple<int, int> coordinate) const; // Returns whether a target coordinate is exactly one cell away.
    
    public:
        tuple<int, int> getPosition() const; // Returns the Robot's current coordinates.
        bool moveTo(const tuple<int, int> coordinate); // Returns completion status of progression throughout the env (T/F)

        Robot(const Environment& environment, tuple<int, int> pos); // Constructor to establish the environment and initialize the robot's position
};

#endif // ROBOT_HEADER_HPP
