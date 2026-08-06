#pragma once

#include "Board.hpp"
#include "Game.hpp"
#include "Snake.hpp"
#include <vector>
namespace snake {

class Renderer {
public:
    void render(const Board& board, const Snake& snake, const Position& food);

private:
    std::vector<char> m_screen_buffer;
};

} // namespace snake