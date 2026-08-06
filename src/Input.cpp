#include "snake/Input.hpp"

namespace snake {

Input::Input(size_t max_buffer_size) : m_max_buffer_size(max_buffer_size) {
}

void Input::push(char c) {
    m_buffer.push_back(c);
    if (m_buffer.size() > m_max_buffer_size)
        m_buffer.pop_front();
}

char Input::pop_last() {
    if (m_buffer.size() < 1)
        return '\0';

    char c = m_buffer.front();
    m_buffer.pop_front();

    return c;
}

} // namespace snake