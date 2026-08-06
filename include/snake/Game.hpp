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

class Game {

    static constexpr auto tick{std::chrono::milliseconds(150)};

public:
    Game(Terminal& terminal);

    bool update();

    void run();
    void stop();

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

    uint32_t m_score{0};

    void pause();
    void game_over();
};

} // namespace snake