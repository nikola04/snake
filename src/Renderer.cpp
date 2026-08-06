#include "snake/Renderer.hpp"

namespace snake {

Renderer::Renderer(Terminal& terminal, const Board& board) : m_terminal(terminal) {
    m_screen_width = static_cast<size_t>(board.width) + 3;
    m_screen_height = static_cast<size_t>(board.height) + 2;

    m_screen_buffer.reserve(m_screen_width * m_screen_height);
}

void Renderer::render(const Snake& snake, const Position food) {
    clear_buffer();

    render_board();

    for (const auto& body_part : snake.body()) {
        render_symbol(body_part, SNAKE_SYMBOL);
    }

    render_symbol(food, FOOD_SYMBOL);

    m_terminal.write(m_screen_buffer);
}

void Renderer::clear_buffer() {
    size_t size = m_screen_width * m_screen_height;
    m_screen_buffer.assign(size, ' ');
}

void Renderer::render_board() {
    // TOP + BOTTOM
    for (size_t i{0}; i < m_screen_width; ++i) {
        size_t bottom = (m_screen_height - 1) * m_screen_width + i;

        m_screen_buffer[i] = BOARD_SYMBOL;
        m_screen_buffer[bottom] = BOARD_SYMBOL;
    }

    // LEFT + RIGHT
    for (size_t i{0}; i < m_screen_height; ++i) {
        size_t left = m_screen_width * i;
        size_t right = (i + 1) * m_screen_width - 2;

        m_screen_buffer[left] = BOARD_SYMBOL;
        m_screen_buffer[right] = BOARD_SYMBOL;
        m_screen_buffer[right + 1] = '\n';
    }
}

void Renderer::render_symbol(const Position position, const char symbol) {
    m_screen_buffer.at(m_screen_width * (position.y + 1) + position.x + 1) = symbol; // +1 for top and left border
}

} // namespace snake