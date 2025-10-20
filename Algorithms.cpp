#include "Algorithms.h"
#include <queue>
#include <thread>
#include <chrono>

void bfs(Grid &grid, sf::RenderWindow &window, int delay)
{
    auto start = grid.getStart();
    auto end = grid.getEnd();
    auto &cells = grid.getCells();

    if (start.first == -1 || end.first == -1)
        return;

    int rows = cells.size();
    int cols = cells[0].size();
    std::vector<std::vector<bool>> visited(rows, std::vector<bool>(cols, false));
    std::vector<std::vector<std::pair<int, int>>> parent(rows, std::vector<std::pair<int, int>>(cols, {-1, -1}));

    std::queue<std::pair<int, int>> q;
    q.push(start);
    visited[start.first][start.second] = true;

    bool found = false;
    std::vector<std::pair<int, int>> dirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    while (!q.empty() && !found)
    {
        auto [r, c] = q.front();
        q.pop();

        for (auto [dr, dc] : dirs)
        {
            int nr = r + dr, nc = c + dc;
            if (nr < 0 || nr >= rows || nc < 0 || nc >= cols)
                continue;
            if (visited[nr][nc] || cells[nr][nc] == WALL)
                continue;

            visited[nr][nc] = true;
            parent[nr][nc] = {r, c};
            if (cells[nr][nc] != END)
                cells[nr][nc] = VISITED;

            window.clear();
            grid.draw(window);
            window.display();
            std::this_thread::sleep_for(std::chrono::milliseconds(delay));

            if (cells[nr][nc] == END)
            {
                found = true;
                break;
            }
            q.push({nr, nc});
        }
    }

    if (found)
    {
        auto [r, c] = end;
        while (parent[r][c].first != -1)
        {
            auto [pr, pc] = parent[r][c];
            if (cells[r][c] != START && cells[r][c] != END)
                cells[r][c] = PATH;
            r = pr;
            c = pc;
        }
    }

    window.clear();
    grid.draw(window);
    window.display();
}
