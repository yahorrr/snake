#include "SnakeLogic.h"
#include "SnakeController.h"
#include "SnakeView.h"
#include <SFML/Graphics.hpp>
#include <iostream>

int main() {
    SnakeLogic logic;
    SnakeController controller(logic);
    SnakeView view(logic);
    sf::RenderWindow window(sf::VideoMode(500, 500), "Snake Game");
    window.setFramerateLimit(30);

    sf::Clock clock;

    while (window.isOpen()) {
        sf::Vector2f mouse_pos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        sf::Event event;
        while (window.pollEvent(event)) {
            controller.handle_input(window, event);
        }

        if (logic.get_state() == GameState::PLAYING && !logic.is_game_over() && clock.getElapsedTime().asSeconds() >= logic.get_update_interval()) {
            logic.update();
            clock.restart();
        }

        view.render(window, mouse_pos);
    }

    return 0;
}