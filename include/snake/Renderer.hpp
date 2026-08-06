#pragma once

#include "Board.hpp"
#include "Position.hpp"
#include "Snake.hpp"
#include "snake/Terminal.hpp"
#include <cstddef>
#include <vector>

namespace snake {

class Renderer {
public:
    Renderer(Terminal& terminal, const Board& board);

    void render(const Snake& snake, const Position food);

private:
    static constexpr char BOARD_SYMBOL{'#'};
    static constexpr char SNAKE_SYMBOL{'+'};
    static constexpr char FOOD_SYMBOL{'O'};

    Terminal& m_terminal;
    std::vector<char> m_screen_buffer;
    size_t m_screen_width;
    size_t m_screen_height;

    void clear_buffer();
    void render_board();
    void render_symbol(const Position position, const char symbol);
};

} // namespace snake