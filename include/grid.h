#pragma once
#include <vector>
#include <iostream>

class Grid {
public:
    Grid(int rows, int cols);
    void print();
    void setStart(int r, int c);
    void setEnd(int r, int c);
    void markVisited(int r, int c);
    void markPath(int r, int c);
    int getRows() const;
    int getCols() const;
    bool isValid(int r, int c) const;

private:
    int rows, cols;
    std::vector<std::vector<char>> cells;
    int startRow, startCol;
    int endRow, endCol;
};
