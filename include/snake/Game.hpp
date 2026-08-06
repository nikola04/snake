#pragma once

#include "Board.hpp"
#include "Renderer.hpp"
#include "Snake.hpp"
#include "snake/Input.hpp"
#include "snake/Terminal.hpp"

namespace snake {

class Game {
public:
    Game(Terminal& terminal);

    void update();

    void run();
    void stop();

private:
    Snake m_snake;
    Board m_board;
    Terminal m_terminal;
    Renderer m_renderer;
    Input m_input;

    bool m_running{true};
};

} // namespace snake