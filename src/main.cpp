#include "snake/Game.hpp"
#include "snake/Terminal.hpp"
#include <csignal>
#include <iostream>

void restore_terminal(int) {
    std::cout << "\033[?25h\033[2J\033[H";
    std::cout.flush();

    std::exit(0);
}

int main(int argc, char** argv) {
    std::signal(SIGINT, restore_terminal);

    snake::Terminal terminal;
    snake::Game game{terminal};

    game.run();

    while (terminal.read_input() != 'q')
        ;
}