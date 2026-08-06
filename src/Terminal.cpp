#include "snake/Terminal.hpp"
#include <iostream>
#include <termios.h>
#include <unistd.h>

namespace snake {

Terminal::Terminal() {
    tcgetattr(STDIN_FILENO, &m_original);

    termios raw = m_original;

    raw.c_lflag &= ~(ICANON);
    raw.c_lflag &= ~(ECHO);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSANOW, &raw);

    std::cout << "\033[?25l\033[2J\033[H";
    std::cout.flush();
}
Terminal::~Terminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &m_original);

    std::cout << "\033[?25h\033[2J\033[H";
    std::cout.flush();
}

void Terminal::set_blocking(bool blocking) {
    termios current;
    tcgetattr(STDIN_FILENO, &current);

    if (blocking)
        current.c_cc[VMIN] = 1;
    else
        current.c_cc[VMIN] = 0;

    current.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSANOW, &current);
}

void Terminal::write(const std::string_view& buffer) {
    move_to_start();
    std::cout << buffer;
    std::cout.flush();
}

char Terminal::read_input() {
    char c{};

    if (read(STDIN_FILENO, &c, 1) > 0)
        return c;

    return '\0';
}

void Terminal::move_to_start() {
    std::cout << "\033[H";
}

void Terminal::hide_cursor() {
    std::cout << "\033[?25l";
}
void Terminal::show_cursor() {
    std::cout << "\033[?25h";
}

void Terminal::clear_terminal() {
    std::cout << "\033[2J";
}

} // namespace snake