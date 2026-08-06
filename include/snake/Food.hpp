#pragma once

#include "snake/Position.hpp"
#include <random>

namespace snake {
class Food {
public:
    void spawn(const std::vector<Position>& available);

    Position position() const;
    bool spawned() const {
        return m_spawned;
    }

private:
    Position m_position{};
    bool m_spawned{false};

    std::random_device m_rd{};
    std::mt19937 m_rnd_gen{m_rd()};
};

} // namespace snake