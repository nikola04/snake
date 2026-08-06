#pragma once

#include "snake/Direction.hpp"
#include "snake/Position.hpp"
#include <cstdint>
#include <deque>

namespace snake {

class Snake {
public:
    Snake(const Position start = Position{10, 10}, uint32_t size = 3);

    void move(bool grow = false);

    Direction direction();
    void set_direction(const Direction direction);

    const std::deque<Position>& body() const;
    Position head() const;
    Position next_head() const;

    bool contains(Position position) const;

private:
    std::deque<Position> m_body;
    Direction m_direction{Direction::RIGHT};
};

} // namespace snake