#include "SnakeLogic.h"
#include <random>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <ctime>

SnakeLogic::SnakeLogic() : board_size(10, 10), game_over(false), score(0), update_interval(0.5f), difficulty("Slow"), state(GameState::WELCOME), direction(Direction::RIGHT) {
    snake_segments = {{5, 5}, {4, 5}};
    load_scores();
    spawn_food();
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    std::cout << "Game initialized. Snake head at: (" << snake_segments[0].x << ", " << snake_segments[0].y << "), Food at: (" << food.x << ", " << food.y << ")\n";
}

void SnakeLogic::reset() {
    snake_segments = {{5, 5}, {4, 5}};
    direction = Direction::RIGHT;
    game_over = false;
    score = 0;
    spawn_food();
    std::cout << "Game reset. Snake head at: (" << snake_segments[0].x << ", " << snake_segments[0].y << "), Food at: (" << food.x << ", " << food.y << ")\n";
}

void SnakeLogic::spawn_food() {
    do {
        food.x = std::rand() % board_size.x;
        food.y = std::rand() % board_size.y;
    } while (is_occupied(food));

    std::cout << "Food spawned at: (" << food.x << ", " << food.y << ")\n";
}

bool SnakeLogic::is_occupied(const sf::Vector2i& pos) const {
    for (const auto& segment : snake_segments) {
        if (segment == pos) return true;
    }
    return false;
}

void SnakeLogic::update() {
    if (game_over || state != GameState::PLAYING) return;

    sf::Vector2i new_head = snake_segments[0];
    switch (direction) {
        case Direction::UP:    new_head.y--; break;
        case Direction::DOWN:  new_head.y++; break;
        case Direction::LEFT:  new_head.x--; break;
        case Direction::RIGHT: new_head.x++; break;
    }

    std::cout << "Moving to: (" << new_head.x << ", " << new_head.y << ")\n";

    if (new_head.x < 0 || new_head.x >= board_size.x || new_head.y < 0 || new_head.y >= board_size.y) {
        game_over = true;
        save_score();
        state = GameState::SCORES;
        std::cout << "Collision with border!\n";
        return;
    }

    for (size_t i = 1; i < snake_segments.size(); ++i) {
        if (snake_segments[i] == new_head) {
            game_over = true;
            save_score();
            state = GameState::SCORES;
            std::cout << "Collision with self at: (" << new_head.x << ", " << new_head.y << ")\n";
            return;
        }
    }

    snake_segments.insert(snake_segments.begin(), new_head);
    if (new_head == food) {
        score++;
        std::cout << "Food eaten! Score: " << score << "\n";
        spawn_food();
    } else {
        snake_segments.pop_back();
    }
}

void SnakeLogic::turn(Direction new_direction) {
    if ((direction == Direction::UP && new_direction == Direction::DOWN) ||
        (direction == Direction::DOWN && new_direction == Direction::UP) ||
        (direction == Direction::LEFT && new_direction == Direction::RIGHT) ||
        (direction == Direction::RIGHT && new_direction == Direction::LEFT)) {
        return;
    }
    direction = new_direction;
    std::cout << "New direction: ";
    switch (direction) {
        case Direction::UP:    std::cout << "UP\n"; break;
        case Direction::DOWN:  std::cout << "DOWN\n"; break;
        case Direction::LEFT:  std::cout << "LEFT\n"; break;
        case Direction::RIGHT: std::cout << "RIGHT\n"; break;
    }
}

void SnakeLogic::load_scores() {
    std::ifstream file("scores.txt");
    high_scores.clear();
    if (file.is_open()) {
        int pts;
        std::string diff, date;
        while (file >> pts >> diff) {
            std::getline(file >> std::ws, date); // читаем остаток строки (дата) с пропуском начальных пробелов
            if (!date.empty() && date.front() == ' ') {
                date.erase(0, 1); // удаляем пробел перед датой, если он есть
            }
            high_scores.emplace_back(pts, diff, date);
        }
        file.close();
        std::sort(high_scores.begin(), high_scores.end(), [](const auto& a, const auto& b) {
             return std::get<0>(a) > std::get<0>(b);
                  });
        if (high_scores.size() > 6) {
            high_scores.resize(6);
        }
    }
}

void SnakeLogic::save_score() {
    time_t now = time(nullptr);
    std::string date = ctime(&now);
    date.pop_back();
    high_scores.emplace_back(score, difficulty, date);
    std::sort(high_scores.begin(), high_scores.end(), [](const auto& a, const auto& b) {
        return std::get<0>(a) > std::get<0>(b);
    });
    if (high_scores.size() > 10) high_scores.resize(10);

    std::ofstream file("scores.txt");
    if (file.is_open()) {
        for (const auto& s : high_scores) {
            file << std::get<0>(s) << " " << std::get<1>(s) << " " << std::get<2>(s) << "\n";
        }
        file.close();
    }
}

void SnakeLogic::select_difficulty(const std::string& diff) {
    if (diff == "Slow") {
        update_interval = 0.5f;
        difficulty = "Slow";
    } else if (diff == "Medium") {
        update_interval = 0.3f;
        difficulty = "Medium";
    } else if (diff == "Fast") {
        update_interval = 0.1f;
        difficulty = "Fast";
    }
    std::cout << "Selected difficulty: " << difficulty << "\n";
}

void SnakeLogic::set_state(GameState new_state) {
    state = new_state;
}