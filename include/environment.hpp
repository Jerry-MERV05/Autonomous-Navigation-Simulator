#ifndef ENVIRONMENT_HEADER_HPP
#define ENVIRONMENT_HEADER_HPP

#include <vector>

using namespace std;

class environment {
    private:
        vector<vector<int>> twoDGrid;

        int rows;
        int columns;

        void addObstacle();
        void removeObstacle();

    public:
        bool isWithinBounds();
        bool isTraversable();
        int getColumns();
        int getRows();
};

#endif