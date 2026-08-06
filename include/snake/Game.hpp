#pragma once

#include "Board.hpp"
#include "Renderer.hpp"
#include "Snake.hpp"
#include "snake/Food.hpp"
#include "snake/Input.hpp"
#include "snake/Position.hpp"
#include "snake/Terminal.hpp"
#include <chrono>
#include <cstdint>
#include <vector>

namespace snake {

enum class Difficulty { EASY = 1, MEDIUM = 2, HARD = 3, PRO = 4 };

class Game {
public:
    Game(Terminal& terminal, Difficulty difficulty = Difficulty::MEDIUM);

    bool update();

    void run();
    void stop();
    void reset();

    std::vector<Position> empty_positions() const;
    void process_input();

private:
    Snake m_snake;
    Board m_board;
    Terminal& m_terminal;
    Renderer m_renderer;
    Input m_input;
    Food m_food;

    bool m_running{true};
    bool m_paused{false};

    Difficulty m_difficulty;
    std::chrono::milliseconds m_tick;

    uint32_t m_score{0};

    void pause();
    void game_over();
};

} // namespace snake