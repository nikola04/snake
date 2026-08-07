#include "snake/Game.hpp"
#include "snake/Direction.hpp"
#include "snake/Position.hpp"
#include "snake/Terminal.hpp"
#include <chrono>
#include <utility>

namespace snake {

Game::Game(Terminal& terminal, Difficulty difficulty)
    : m_terminal(terminal), m_input(2), m_board({40, 14}), m_snake(), m_renderer(m_terminal, m_board),
      m_difficulty(difficulty) {
    m_food.spawn(empty_positions());

    switch (m_difficulty) {
    case Difficulty::EASY:
        m_tick = std::chrono::milliseconds(200);
        break;
    case Difficulty::MEDIUM:
        m_tick = std::chrono::milliseconds(160);
        break;
    case Difficulty::HARD:
        m_tick = std::chrono::milliseconds(120);
        break;
    case Difficulty::PRO:
        m_tick = std::chrono::milliseconds(80);
        break;
    }
}

using Clock = std::chrono::steady_clock;

void Game::run() {
    static auto last_update{Clock::now()};

    m_running = true;
    while (m_running) {
        if (char c{m_terminal.read_input()}; c != '\0') {
            m_input.push(c);
        }

        if (auto now{Clock::now()}; now - last_update >= m_tick) {
            last_update = now;

            process_input();

            if (m_paused)
                continue;

            if (bool stopped{update()}; stopped)
                continue;

            m_renderer.clear();
            m_renderer.draw(m_snake, m_food.position());
            m_renderer.render();
        }
    }
}

void Game::stop() {
    m_running = false;
}

void Game::reset() {
    m_snake = {};
    m_paused = false;
    m_score = 0;
}

void Game::game_over() {
    stop();
    m_renderer.draw_game_over();
    m_renderer.draw_score(m_score);
    m_renderer.render();
}
void Game::pause() {
    if (m_paused) {
        m_paused = false;
        return;
    }

    m_paused = true;
    m_renderer.draw_pause();
    m_renderer.render();
}

bool Game::update() {
    Position next{m_snake.next_head()};
    if (m_board.collides(next) || m_snake.contains(next)) {
        game_over();
        return true; // end game
    }

    bool has_eaten{m_food.spawned() && next == m_food.position()};
    m_snake.move(has_eaten);

    if (has_eaten) {
        m_food.spawn(empty_positions());
        m_score += std::to_underlying(m_difficulty);
    }

    return false;
}

void Game::process_input() {
    char c{m_input.pop_last()};

    if (c == '\033') {
        pause();
        return;
    }

    if (m_paused)
        return;

    switch (c) {
    case 'w':
        if (m_snake.direction() != Direction::DOWN)
            m_snake.set_direction(Direction::UP);
        break;
    case 's':
        if (m_snake.direction() != Direction::UP)
            m_snake.set_direction(Direction::DOWN);
        break;
    case 'a':
        if (m_snake.direction() != Direction::RIGHT)
            m_snake.set_direction(Direction::LEFT);
        break;
    case 'd':
        if (m_snake.direction() != Direction::LEFT)
            m_snake.set_direction(Direction::RIGHT);
        break;
    }
}

std::vector<Position> Game::empty_positions() const {
    std::vector<Position> available;

    for (uint32_t i{0}; i < m_board.width; ++i)
        for (uint32_t j{0}; j < m_board.height; ++j) {
            if (m_snake.contains({i, j}))
                continue;
            available.push_back({i, j});
        }

    return available;
}

} // namespace snake