#ifndef SNAKE_VIEW_HPP
#define SNAKE_VIEW_HPP

#include "SnakeLogic.h"
#include <SFML/Graphics.hpp>

class SnakeView {
private:
    const SnakeLogic& logic;
    sf::Font font;
    float cell_size;

    bool is_mouse_over_button(const sf::Vector2f& mouse_pos, float y) const;

public:
    SnakeView(const SnakeLogic& logic);
    void render(sf::RenderWindow& window, const sf::Vector2f& mouse_pos) const;
};

#endif // SNAKE_VIEW_HPP