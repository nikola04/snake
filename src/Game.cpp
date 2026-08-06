#include "snake/Game.hpp"
#include "snake/Position.hpp"
#include "snake/Terminal.hpp"

namespace snake {

Game::Game(Terminal& terminal)
    : m_terminal(terminal), m_board({45, 15}), m_snake({Position{10, 10}, 3}), m_renderer(m_terminal, m_board) {
}

void Game::run() {
    while (m_running) {
        update();
    }
}

void Game::stop() {
    m_running = false;
}

void Game::update() {
    m_renderer.render(m_snake, {3, 3});
}

} // namespace snake