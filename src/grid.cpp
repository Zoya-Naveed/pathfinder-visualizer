#include "grid.h"

Grid::Grid(int rows_, int cols_) : rows(rows_), cols(cols_), startRow(-1), startCol(-1), endRow(-1), endCol(-1) {
    cells.resize(rows, std::vector<char>(cols, '.'));
}

void Grid::print() {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            std::cout << cells[r][c] << " ";
        }
        std::cout << std::endl;
    }
}

void Grid::setStart(int r, int c) {
    startRow = r;
    startCol = c;
    cells[r][c] = 'S';
}

void Grid::setEnd(int r, int c) {
    endRow = r;
    endCol = c;
    cells[r][c] = 'E';
}

void Grid::markVisited(int r, int c) {
    if (cells[r][c] != 'S' && cells[r][c] != 'E') {
        cells[r][c] = 'X';
    }
}

void Grid::markPath(int r, int c) {
    if (cells[r][c] != 'S' && cells[r][c] != 'E') {
        cells[r][c] = 'O';
    }
}

int Grid::getRows() const { return rows; }
int Grid::getCols() const { return cols; }

bool Grid::isValid(int r, int c) const {
    return r >= 0 && r < rows && c >= 0 && c < cols;
}
