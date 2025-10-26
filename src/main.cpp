#include <iostream>
#include "grid.h"
#include "algorithms.h"

int main() {
    Grid grid(10, 10);
    grid.setStart(0, 0);
    grid.setEnd(9, 9);

    // Choose algorithm:
    // bfs(grid);
    // dijkstra(grid);
    a_star(grid);

    grid.print();

    std::cout << "Press Enter to exit...";
    std::cin.get();  // Waits for key press
    return 0;
}
