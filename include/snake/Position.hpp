#pragma once

#include <cstdint>

namespace snake {

struct Position {
    uint32_t x;
    uint32_t y;

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

} // namespace snake