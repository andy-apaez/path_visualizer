#include <SFML/Graphics.hpp>
#include "Grid.h"
#include "Algorithms.h"

int main()
{
    const int ROWS = 25;
    const int COLS = 40;
    const int CELL_SIZE = 25;

    sf::RenderWindow window(sf::VideoMode(COLS * CELL_SIZE, ROWS * CELL_SIZE), "Pathfinding Visualizer");
    Grid grid(ROWS, COLS, CELL_SIZE);

    CellType currentType = WALL; // default tool

    while (window.isOpen())
    {
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Num1)
                    currentType = START;
                if (event.key.code == sf::Keyboard::Num2)
                    currentType = END;
                if (event.key.code == sf::Keyboard::Num3)
                    currentType = WALL;
                if (event.key.code == sf::Keyboard::R)
                    grid.reset();
                if (event.key.code == sf::Keyboard::Space)
                    bfs(grid, window);
            }

            if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
            {
                sf::Vector2i pos = sf::Mouse::getPosition(window);
                grid.handleClick(pos.x, pos.y, currentType);
            }
        }

        window.clear();
        grid.draw(window);
        window.display();
    }

    return 0;
}
