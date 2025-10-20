#ifndef GRID_H
#define GRID_H

#include <SFML/Graphics.hpp>
#include <vector>

enum CellType
{
    EMPTY,
    START,
    END,
    WALL,
    VISITED,
    PATH
};

class Grid
{
public:
    Grid(int rows, int cols, int cellSize);
    void draw(sf::RenderWindow &window);
    void handleClick(int x, int y, CellType type);
    void reset();
    std::pair<int, int> getStart() const;
    std::pair<int, int> getEnd() const;
    std::vector<std::vector<CellType>> &getCells();

private:
    int rows, cols, cellSize;
    std::vector<std::vector<CellType>> cells;
    std::pair<int, int> start;
    std::pair<int, int> end;
};

#endif
