#pragma once

#include "snake/Position.hpp"
#include <cstdint>
namespace snake {

struct Board {
    uint32_t width;
    uint32_t height;

    bool collides(Position position) {
        return position.x < 0 || position.x >= width || position.y < 0 || position.y >= height;
    }
};

} // namespace snake