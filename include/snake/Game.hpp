#pragma once

#include "Board.hpp"
#include "Renderer.hpp"
#include "Snake.hpp"
#include "snake/Input.hpp"
#include "snake/Position.hpp"
#include "snake/Terminal.hpp"
#include <random>

namespace snake {

class Game {
public:
    Game(Terminal& terminal);

    void update();

    void run();
    void stop();

    void spawn_food();

private:
    Snake m_snake;
    Board m_board;
    Terminal m_terminal;
    Renderer m_renderer;
    Input m_input;

    std::random_device m_rd{};
    std::mt19937 m_rnd_gen{m_rd()};

    Position m_food_position;

    bool m_running{true};
};

} // namespace snake