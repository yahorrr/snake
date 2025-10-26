#ifndef SNAKE_LOGIC_HPP
#define SNAKE_LOGIC_HPP

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

enum class Direction { UP, DOWN, LEFT, RIGHT };
enum class GameState { WELCOME, PLAYING, SCORES };

class SnakeLogic {
private:
    std::vector<sf::Vector2i> snake_segments; // Segmenty węża
    Direction direction;                       // Kierunek węża
    sf::Vector2i food;                        // Pozycja jedzenia
    sf::Vector2i board_size;                  // Rozmiar planszy
    bool game_over;                           // Flaga końca gry
    int score;                                // Punktacja
    float update_interval;                    // Prędkość węża
    std::string difficulty;                   // Poziom trudności
    std::vector<std::tuple<int, std::string, std::string>> high_scores; // Wyniki: punkty, trudność, data

    void spawn_food();
    bool is_occupied(const sf::Vector2i& pos) const;
    void load_scores();
    void save_score();

public:
    SnakeLogic();
    void reset();
    void update();
    void turn(Direction new_direction);
    void select_difficulty(const std::string& diff);
    void set_state(GameState new_state);
    GameState get_state() const { return state; }
    bool is_game_over() const { return game_over; }
    const std::vector<sf::Vector2i>& get_snake_segments() const { return snake_segments; }
    sf::Vector2i get_food() const { return food; }
    int get_score() const { return score; }
    float get_update_interval() const { return update_interval; }
    const std::vector<std::tuple<int, std::string, std::string>>& get_high_scores() const { return high_scores; }
    std::string get_difficulty() const { return difficulty; }

private:
    GameState state;
};

#endif // SNAKE_LOGIC_HPP