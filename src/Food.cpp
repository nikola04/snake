#include "snake/Food.hpp"
#include "snake/Position.hpp"

namespace snake {

void Food::spawn(const std::vector<Position>& available) {
    size_t n = available.size();
    size_t random = std::uniform_int_distribution<size_t>(0, n - 1)(m_rnd_gen);

    m_position = available.at(random);
    m_spawned = true;
}

Position Food::position() const {
    return m_position;
}

} // namespace snake