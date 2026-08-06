#pragma once

#include "termios.h"
#include <string_view>

namespace snake {

class Terminal {
public:
    Terminal();
    ~Terminal();

    void set_blocking(bool blocking);

    void write(const std::string_view& buffer);
    char read_input();

private:
    termios m_original{};

    void move_to_start();
    void hide_cursor();
    void show_cursor();
    void clear_terminal();
};

} // namespace snake