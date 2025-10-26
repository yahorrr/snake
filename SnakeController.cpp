#include "SnakeController.h"

SnakeController::SnakeController(SnakeLogic& logic_ref) : logic(logic_ref) {}

void SnakeController::handle_input(sf::RenderWindow& window, sf::Event& event) {
    if (event.type == sf::Event::Closed) {
        window.close();
    }
    if (event.type == sf::Event::MouseButtonPressed && logic.get_state() == GameState::WELCOME) {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
        if (mouse.x >= 100 && mouse.x <= 400) {
            if (mouse.y >= 100 && mouse.y <= 150) {
                logic.select_difficulty("Slow");
                logic.set_state(GameState::PLAYING);
            } else if (mouse.y >= 200 && mouse.y <= 250) {
                logic.select_difficulty("Medium");
                logic.set_state(GameState::PLAYING);
            } else if (mouse.y >= 300 && mouse.y <= 350) {
                logic.select_difficulty("Fast");
                logic.set_state(GameState::PLAYING);
            }
        }
    }
    if (event.type == sf::Event::KeyPressed && logic.get_state() == GameState::PLAYING && !logic.is_game_over()) {
        if (event.key.code == sf::Keyboard::Up) {
            logic.turn(Direction::UP);
        } else if (event.key.code == sf::Keyboard::Down) {
            logic.turn(Direction::DOWN);
        } else if (event.key.code == sf::Keyboard::Left) {
            logic.turn(Direction::LEFT);
        } else if (event.key.code == sf::Keyboard::Right) {
            logic.turn(Direction::RIGHT);
        }
    }
    if (event.type == sf::Event::KeyPressed && logic.get_state() == GameState::SCORES) {
        if (event.key.code == sf::Keyboard::Enter) {
            logic.reset();
            logic.set_state(GameState::WELCOME);
        }
    }
}