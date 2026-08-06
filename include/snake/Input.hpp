#include <cstddef>
#include <deque>

namespace snake {

class Input {
public:
    Input(size_t max_buffer_size);

    void push(char c);
    char pop_last();

private:
    std::deque<char> m_buffer;
    size_t m_max_buffer_size;
};

} // namespace snake