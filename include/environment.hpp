#ifndef ENVIRONMENT_HEADER_HPP
#define ENVIRONMENT_HEADER_HPP

#include <vector>
#include <tuple>

using namespace std;

class Environment {
    private:
        vector<vector<int>> twoDGrid;

        int rows;
        int columns;

        void addObstacle(const tuple<int, int>& coordinate);
        void removeObstacle(const tuple<int, int>& coordinate);

    public:
        bool isWithinBounds(const tuple<int, int>& coordinate);
        bool isTraversable(const tuple<int, int>& coordinate);
        int getColumns();
        int getRows();

        Environment(int rows, int columns);
};

#endif