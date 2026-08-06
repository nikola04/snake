#include "snake/Terminal.hpp"
#include <iostream>
#include <vector>

namespace snake {
void Terminal::write(std::vector<char> buffer) {
    std::cout.write(buffer.data(), buffer.size());
    std::cout.flush();
}
} // namespace snake