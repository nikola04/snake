#pragma once

#include "termios.h"
#include <vector>
namespace snake {

class Terminal {
public:
    Terminal();
    ~Terminal();

    void write(const std::vector<char>& buffer);
    char read_input();

private:
    termios m_original{};

    void move_to_start();
    void hide_cursor();
    void show_cursor();
    void clear_terminal();
};

} // namespace snake