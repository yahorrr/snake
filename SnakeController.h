#ifndef SNAKE_CONTROLLER_HPP
#define SNAKE_CONTROLLER_HPP

#include "SnakeLogic.h"
#include <SFML/Graphics.hpp>

class SnakeController {
private:
    SnakeLogic& logic;

public:
    SnakeController(SnakeLogic& logic);
    void handle_input(sf::RenderWindow& window, sf::Event& event);
};

#endif // SNAKE_CONTROLLER_HPP