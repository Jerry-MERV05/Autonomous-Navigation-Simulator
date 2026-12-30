#ifndef ENVIRONMENT_HEADER_HPP
#define ENVIRONMENT_HEADER_HPP

#include <vector>

using namespace std;

class Environment {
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

        Environment(int rows, int columns) : twoDGrid(rows, vector<int>(columns, 0)) {};
};

#endif