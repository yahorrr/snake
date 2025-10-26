#include "SnakeView.h"
#include <iostream>

SnakeView::SnakeView(const SnakeLogic& logic_ref) : logic(logic_ref), cell_size(50.0f) {
    if (!font.loadFromFile("../arial.ttf")) {
        std::cout << "Error: Could not load font 'arial.ttf'. Please ensure it is in the project directory.\n";
    }
}

bool SnakeView::is_mouse_over_button(const sf::Vector2f& mouse_pos, float y) const {
    return mouse_pos.x >= 100 && mouse_pos.x <= 400 && mouse_pos.y >= y && mouse_pos.y <= y + 50;
}

void SnakeView::render(sf::RenderWindow& window, const sf::Vector2f& mouse_pos) const {
    window.clear(sf::Color::Black);

    if (logic.get_state() == GameState::WELCOME) {
        sf::RectangleShape button(sf::Vector2f(300, 50));
        button.setOutlineColor(sf::Color::White);
        button.setOutlineThickness(2);
        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::White);

        button.setPosition(100, 100);
        button.setFillColor(is_mouse_over_button(mouse_pos, 100) ? sf::Color(100, 100, 255) : sf::Color::Blue);
        window.draw(button);
        text.setString("Slow (0.5s)");
        text.setPosition(150, 110);
        window.draw(text);

        button.setPosition(100, 200);
        button.setFillColor(is_mouse_over_button(mouse_pos, 200) ? sf::Color(100, 100, 255) : sf::Color::Blue);
        window.draw(button);
        text.setString("Medium (0.3s)");
        text.setPosition(150, 210);
        window.draw(text);

        button.setPosition(100, 300);
        button.setFillColor(is_mouse_over_button(mouse_pos, 300) ? sf::Color(100, 100, 255) : sf::Color::Blue);
        window.draw(button);
        text.setString("Fast (0.1s)");
        text.setPosition(150, 310);
        window.draw(text);
    } else if (logic.get_state() == GameState::PLAYING) {
        sf::RectangleShape grid(sf::Vector2f(cell_size - 2, cell_size - 2));
        grid.setFillColor(sf::Color::Transparent);
        grid.setOutlineColor(sf::Color(50, 50, 50));
        grid.setOutlineThickness(1);
        for (int x = 0; x < 10; ++x) {
            for (int y = 0; y < 10; ++y) {
                grid.setPosition(x * cell_size, y * cell_size);
                window.draw(grid);
            }
        }

        sf::RectangleShape cell(sf::Vector2f(cell_size - 2, cell_size - 2));
        const auto& segments = logic.get_snake_segments();
        if (!segments.empty()) {
            cell.setPosition(segments[0].x * cell_size, segments[0].y * cell_size);
            cell.setFillColor(sf::Color::Green);
            window.draw(cell);
            cell.setFillColor(sf::Color(0, 100, 0));
            for (size_t i = 1; i < segments.size(); ++i) {
                cell.setPosition(segments[i].x * cell_size, segments[i].y * cell_size);
                window.draw(cell);
            }
        }

        cell.setFillColor(sf::Color::Red);
        auto food = logic.get_food();
        cell.setPosition(food.x * cell_size, food.y * cell_size);
        window.draw(cell);

        sf::Text score_text;
        score_text.setFont(font);
        score_text.setCharacterSize(20);
        score_text.setFillColor(sf::Color::White);
        score_text.setPosition(10, 10);
        score_text.setString("Score: " + std::to_string(logic.get_score()));
        window.draw(score_text);
    } else if (logic.get_state() == GameState::SCORES) {
        sf::RectangleShape score_bg(sf::Vector2f(400, 30));
        score_bg.setFillColor(sf::Color(50, 50, 50));
        score_bg.setOutlineColor(sf::Color::White);
        score_bg.setOutlineThickness(1);
        sf::Text text;
        text.setFont(font);
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::White);

        text.setString("High Scores:");
        text.setPosition(150, 30);
        window.draw(text);

        const auto& high_scores = logic.get_high_scores();
        for (size_t i = 0; i < 6; ++i) {
            score_bg.setPosition(50, 70 + i * 40);
            window.draw(score_bg);
            text.setCharacterSize(20);
            text.setString(std::to_string(i + 1) + ". " + std::to_string(std::get<0>(high_scores[i])) +
                          " - " + std::get<1>(high_scores[i]) + " - " + std::get<2>(high_scores[i]));
            text.setPosition(60, 75 + i * 40);
            window.draw(text);
        }

        score_bg.setPosition(150, 400);
        window.draw(score_bg);
        text.setString("Press Enter to return");
        text.setPosition(160, 405);
        window.draw(text);
    }

    window.display();
}