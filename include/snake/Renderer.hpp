#pragma once

#include "Board.hpp"
#include "Position.hpp"
#include "Snake.hpp"
#include "snake/Colors.hpp"
#include "snake/Terminal.hpp"
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <vector>

namespace snake {

struct RenderSymbol {
    char symbol;
    Color color;
};

class Renderer {
public:
    Renderer(Terminal& terminal, const Board& board);

    void clear();

    void draw(const Snake& snake, const Position food);
    void draw_game_over();
    void draw_pause();
    void draw_score(uint32_t score);

    void render();

private:
    static constexpr RenderSymbol BOARD_SYMBOL{'#', Color::Reset};
    static constexpr RenderSymbol SNAKE_HEAD_SYMBOL{'@', Color::Green};
    static constexpr RenderSymbol SNAKE_BODY_SYMBOL{'o', Color::Green};
    static constexpr RenderSymbol FOOD_SYMBOL{'*', Color::Red};

    Terminal& m_terminal;
    std::vector<RenderSymbol> m_screen_buffer;
    size_t m_screen_width;
    size_t m_screen_height;

    void clear_buffer();
    void render_board();
    void render_symbol(const Position& position, const RenderSymbol& symbol);
    void draw_text_centered(std::string_view text, int offset = 0);
};

} // namespace snake