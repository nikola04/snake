#include "snake/Renderer.hpp"
#include "snake/Colors.hpp"
#include "snake/Position.hpp"
#include <string>

namespace snake {

Renderer::Renderer(Terminal& terminal, const Board& board) : m_terminal(terminal) {
    m_screen_width = static_cast<size_t>(board.width) + 3;
    m_screen_height = static_cast<size_t>(board.height) + 2;

    m_screen_buffer.resize(m_screen_width * m_screen_height);
}

void Renderer::clear() {
    clear_buffer();
    render_board();
}

void Renderer::draw_game_over() {
    draw_text_centered(" GAME OVER ");
}

void Renderer::draw_pause() {
    draw_text_centered(" PAUSED ");
}

void Renderer::draw_score(uint32_t score) {
    draw_text_centered(std::to_string(score), 1);
}

void Renderer::draw_text_centered(std::string_view text, int offset) {
    size_t y = m_screen_height / 2 - 1 + offset;
    size_t x = (m_screen_width - 1 - text.size()) / 2; // -1 for \n

    for (size_t i{0}; i < text.size(); ++i) {
        m_screen_buffer[y * m_screen_width + x + i] = {text[i], Color::Yellow};
    }
}

void Renderer::draw(const Snake& snake, const Position food) {
    for (size_t i{0}; i + 1 < snake.body().size(); ++i) {
        render_symbol(snake.body()[i], SNAKE_BODY_SYMBOL);
    }
    render_symbol(snake.head(), SNAKE_HEAD_SYMBOL);

    render_symbol(food, FOOD_SYMBOL);
}

void Renderer::render() {
    std::string buffer;
    buffer.reserve(m_screen_buffer.size() * 6);

    Color current_color = Color::Reset;

    for (const RenderSymbol& symbol : m_screen_buffer) {
        if (current_color != symbol.color) {
            buffer += color_code(symbol.color);
            current_color = symbol.color;
        }
        buffer += symbol.symbol;
    }
    buffer += color_code(Color::Reset);

    m_terminal.write(buffer);
}

void Renderer::clear_buffer() {
    for (auto& symbol : m_screen_buffer)
        symbol = {' ', Color::Reset};
}

void Renderer::render_board() {
    // TOP + BOTTOM
    for (size_t i{0}; i < m_screen_width; ++i) {
        size_t bottom{(m_screen_height - 1) * m_screen_width + i};

        m_screen_buffer[i] = BOARD_SYMBOL;
        m_screen_buffer[bottom] = BOARD_SYMBOL;
    }

    // LEFT + RIGHT
    for (size_t i{0}; i < m_screen_height; ++i) {
        size_t left{m_screen_width * i};
        size_t right{(i + 1) * m_screen_width - 2};

        m_screen_buffer[left] = BOARD_SYMBOL;
        m_screen_buffer[right] = BOARD_SYMBOL;
        m_screen_buffer[right + 1] = {'\n'};
    }
}

void Renderer::render_symbol(const Position& position, const RenderSymbol& symbol) {
    m_screen_buffer.at(m_screen_width * (position.y + 1) + position.x + 1) = symbol; // +1 for top and left border
}

} // namespace snake