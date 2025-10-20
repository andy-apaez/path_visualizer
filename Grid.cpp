#include "Grid.h"

Grid::Grid(int rows, int cols, int cellSize)
    : rows(rows), cols(cols), cellSize(cellSize),
      cells(rows, std::vector<CellType>(cols, EMPTY)),
      start({-1, -1}), end({-1, -1}) {}

void Grid::draw(sf::RenderWindow &window)
{
    sf::RectangleShape cellShape(sf::Vector2f(cellSize - 1, cellSize - 1));
    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            switch (cells[r][c])
            {
            case EMPTY:
                cellShape.setFillColor(sf::Color::White);
                break;
            case START:
                cellShape.setFillColor(sf::Color::Green);
                break;
            case END:
                cellShape.setFillColor(sf::Color::Red);
                break;
            case WALL:
                cellShape.setFillColor(sf::Color::Black);
                break;
            case VISITED:
                cellShape.setFillColor(sf::Color(100, 149, 237));
                break; // blue
            case PATH:
                cellShape.setFillColor(sf::Color::Yellow);
                break;
            }
            cellShape.setPosition(c * cellSize, r * cellSize);
            window.draw(cellShape);
        }
    }
}

void Grid::handleClick(int x, int y, CellType type)
{
    int c = x / cellSize;
    int r = y / cellSize;
    if (r < 0 || r >= rows || c < 0 || c >= cols)
        return;

    if (type == START)
    {
        if (start.first != -1)
            cells[start.first][start.second] = EMPTY;
        start = {r, c};
    }
    if (type == END)
    {
        if (end.first != -1)
            cells[end.first][end.second] = EMPTY;
        end = {r, c};
    }

    cells[r][c] = type;
}

void Grid::reset()
{
    for (auto &row : cells)
        std::fill(row.begin(), row.end(), EMPTY);
    start = {-1, -1};
    end = {-1, -1};
}

std::pair<int, int> Grid::getStart() const { return start; }
std::pair<int, int> Grid::getEnd() const { return end; }
std::vector<std::vector<CellType>> &Grid::getCells() { return cells; }
