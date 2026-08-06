#include "snake/Game.hpp"
#include "snake/Direction.hpp"
#include "snake/Position.hpp"
#include "snake/Terminal.hpp"
#include <chrono>

namespace snake {

Game::Game(Terminal& terminal)
    : m_terminal(terminal), m_input(2), m_board({45, 15}), m_snake({Position{10, 10}, 5}),
      m_renderer(m_terminal, m_board) {
}

using Clock = std::chrono::steady_clock;

void Game::run() {
    constexpr auto tick{std::chrono::milliseconds(200)};
    auto last_update{Clock::now()};

    while (m_running) {
        if (char c{m_terminal.read_input()}; c != '\0') {
            m_input.push(c);
        }

        auto now = Clock::now();
        if (now - last_update < tick) {
            continue;
        }

        update();
        last_update = now;
    }
}

void Game::stop() {
    m_running = false;
}

void Game::update() {
    char c{m_input.pop_last()};
    switch (c) {
    case 'w':
        if (m_snake.direction() == Direction::DOWN)
            break;
        m_snake.set_direction(Direction::UP);
        break;
    case 's':
        if (m_snake.direction() == Direction::UP)
            break;
        m_snake.set_direction(Direction::DOWN);
        break;
    case 'a':
        if (m_snake.direction() == Direction::RIGHT)
            break;
        m_snake.set_direction(Direction::LEFT);
        break;
    case 'd':
        if (m_snake.direction() == Direction::LEFT)
            break;
        m_snake.set_direction(Direction::RIGHT);
        break;
    }

    Position next{m_snake.next_head()};
    if (m_snake.contains(next) || next.x < 0 || next.x >= m_board.width || next.y < 0 || next.y >= m_board.height) {
        stop();
        return; // end game
    }

    Position food{3, 3};
    bool grow{next == food};

    m_snake.move(grow);

    m_renderer.render(m_snake, food);
}

} // namespace snake