#include "algorithms.h"
#include <map>
#include <set>
#include <cmath>
#include <limits>
#include <algorithm>

// BFS
void bfs(Grid& grid) {
    int dr[] = { -1, 1, 0, 0 };
    int dc[] = { 0, 0, -1, 1 };
    int rows = grid.getRows();
    int cols = grid.getCols();

    std::queue<std::pair<int, int>> q;
    q.push({ 0,0 }); // assuming start at 0,0 for simplicity
    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    visited[0][0] = true;

    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        grid.markVisited(r, c);

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i];
            int nc = c + dc[i];
            if (grid.isValid(nr, nc) && !visited[nr][nc]) {
                visited[nr][nc] = true;
                q.push({ nr,nc });
            }
        }
    }
}

// Dijkstra
void dijkstra(Grid& grid) {
    int rows = grid.getRows();
    int cols = grid.getCols();

    std::vector<std::vector<int>> dist(rows, std::vector<int>(cols, std::numeric_limits<int>::max()));
    std::vector<std::vector<std::pair<int, int>>> parent(rows, std::vector<std::pair<int, int>>(cols, { -1,-1 }));

    auto cmp = [&](std::pair<int, int> a, std::pair<int, int> b) { return dist[a.first][a.second] > dist[b.first][b.second]; };
    std::set<std::pair<int, int>> q;

    int sr = 0, sc = 0, er = rows - 1, ec = cols - 1;
    dist[sr][sc] = 0;
    q.insert({ sr, sc });

    int dr[] = { -1,1,0,0 };
    int dc[] = { 0,0,-1,1 };

    while (!q.empty()) {
        auto it = q.begin();
        int r = it->first;
        int c = it->second;
        q.erase(it);

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];
            if (grid.isValid(nr, nc)) {
                int nd = dist[r][c] + 1;
                if (nd < dist[nr][nc]) {
                    q.erase({ nr,nc });
                    dist[nr][nc] = nd;
                    parent[nr][nc] = { r,c };
                    q.insert({ nr,nc });
                }
            }
        }
    }

    // mark path
    int r = er, c = ec;
    while (r != sr || c != sc) {
        grid.markPath(r, c);
        auto [pr, pc] = parent[r][c];
        r = pr; c = pc;
    }
}

// A* (simplified)
void a_star(Grid& grid) {
    int rows = grid.getRows();
    int cols = grid.getCols();

    auto heuristic = [&](int r, int c) { return std::abs(r - (rows - 1)) + std::abs(c - (cols - 1)); };

    std::vector<std::vector<int>> g(rows, std::vector<int>(cols, std::numeric_limits<int>::max()));
    std::vector<std::vector<std::pair<int, int>>> parent(rows, std::vector<std::pair<int, int>>(cols, { -1,-1 }));

    auto cmp = [&](std::pair<int, int> a, std::pair<int, int> b) {
        return g[a.first][a.second] + heuristic(a.first, a.second) > g[b.first][b.second] + heuristic(b.first, b.second);
        };
    std::set<std::pair<int, int>, decltype(cmp)> openSet(cmp);

    int sr = 0, sc = 0, er = rows - 1, ec = cols - 1;
    g[sr][sc] = 0;
    openSet.insert({ sr,sc });

    int dr[] = { -1,1,0,0 };
    int dc[] = { 0,0,-1,1 };

    while (!openSet.empty()) {
        auto it = openSet.begin();
        int r = it->first, c = it->second;
        openSet.erase(it);
        grid.markVisited(r, c);

        if (r == er && c == ec) break;

        for (int i = 0; i < 4; i++) {
            int nr = r + dr[i], nc = c + dc[i];
            if (grid.isValid(nr, nc)) {
                int tentative = g[r][c] + 1;
                if (tentative < g[nr][nc]) {
                    openSet.erase({ nr,nc });
                    g[nr][nc] = tentative;
                    parent[nr][nc] = { r,c };
                    openSet.insert({ nr,nc });
                }
            }
        }
    }

    int r = er, c = ec;
    while (r != sr || c != sc) {
        grid.markPath(r, c);
        auto [pr, pc] = parent[r][c];
        r = pr; c = pc;
    }
}
