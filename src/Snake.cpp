#include "snake/Snake.hpp"
#include "snake/Direction.hpp"
#include "snake/Position.hpp"
#include <cstdint>

namespace snake {
Snake::Snake(const Position start, uint32_t size) {
    for (uint32_t x{start.x - size + 1}; x <= start.x; ++x) {
        m_body.push_back(Position{x, start.y});
    }
}

Position Snake::next_head() const {
    Position next_head{head()};

    switch (m_direction) {
    case Direction::UP:
        next_head.y--;
        break;
    case Direction::DOWN:
        next_head.y++;
        break;
    case Direction::LEFT:
        next_head.x--;
        break;
    case Direction::RIGHT:
        next_head.x++;
        break;
    }

    return next_head;
}

bool Snake::contains(Position position) const {
    for (const auto& part : m_body) {
        if (part == position)
            return true;
    }

    return false;
}

void Snake::move(bool grow) {
    Position new_head{next_head()};

    m_body.push_back(new_head);

    if (!grow)
        m_body.pop_front();
}

Direction Snake::direction() {
    return m_direction;
}

void Snake::set_direction(const Direction direction) {
    m_direction = direction;
}

const std::deque<Position>& Snake::body() const {
    return m_body;
}

Position Snake::head() const {
    return m_body.back();
}

} // namespace snake