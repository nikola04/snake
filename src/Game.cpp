#include "snake/Game.hpp"
#include "snake/Direction.hpp"
#include "snake/Position.hpp"
#include "snake/Terminal.hpp"
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

namespace snake {

Game::Game(Terminal& terminal)
    : m_terminal(terminal), m_input(2), m_board({45, 15}), m_snake({Position{10, 10}, 3}),
      m_renderer(m_terminal, m_board) {
}

using Clock = std::chrono::steady_clock;

void Game::run() {
    constexpr auto tick{std::chrono::milliseconds(200)};
    auto last_update{Clock::now()};
    spawn_food();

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

void Game::spawn_food() {
    std::vector<Position> available;

    for (uint32_t i{0}; i < m_board.width; ++i)
        for (uint32_t j{0}; j < m_board.height; ++j) {
            if (m_snake.contains({i, j}))
                continue;
            available.push_back({i, j});
        }

    size_t n = available.size();
    size_t random = std::uniform_int_distribution<size_t>(0, n - 1)(m_rnd_gen);

    m_food_position = available.at(random);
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

    bool has_eaten{next == m_food_position};
    m_snake.move(has_eaten);

    if (has_eaten) {
        spawn_food();
    }

    m_renderer.render(m_snake, m_food_position);
}

} // namespace snake