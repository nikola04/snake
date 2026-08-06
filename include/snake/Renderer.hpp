#pragma once

#include "Board.hpp"
#include "Position.hpp"
#include "Snake.hpp"
#include "snake/Terminal.hpp"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace snake {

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
    static constexpr char BOARD_SYMBOL{'#'};
    static constexpr char SNAKE_HEAD_SYMBOL{'@'};
    static constexpr char SNAKE_BODY_SYMBOL{'o'};
    static constexpr char FOOD_SYMBOL{'*'};

    Terminal& m_terminal;
    std::vector<char> m_screen_buffer;
    size_t m_screen_width;
    size_t m_screen_height;

    void clear_buffer();
    void render_board();
    void render_symbol(const Position position, const char symbol);
    void draw_text_centered(std::string_view text, int offset = 0);
};

} // namespace snake