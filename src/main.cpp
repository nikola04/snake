#include "snake/Game.hpp"
#include "snake/Terminal.hpp"
#include <csignal>
#include <cstddef>
#include <format>
#include <iostream>
#include <span>
#include <string>
#include <unistd.h>

void restore_terminal(int) {
    constexpr char seq[] = "\033[?25h\033[2J\033[H";

    write(STDOUT_FILENO, seq, sizeof(seq) - 1);
    _exit(0);
}

struct GameOptions {
    std::optional<snake::Difficulty> difficulty;
};

GameOptions parse_arguments(std::span<char*> arguments) {
    GameOptions options{};
    size_t n{arguments.size()};
    size_t i{1};

    while (i < n) {
        const std::string arg{arguments[i++]};

        if (arg == "-d" || arg == "--difficulty") {
            if (i == n) {
                std::cerr << std::format(
                    "wrong usecase of {}. Value <easy|medium|hard|pro> is required after argument {}", arg, arg);
                continue;
            }

            std::string value{arguments[i++]};
            if (value == "easy" || value == "1")
                options.difficulty = snake::Difficulty::EASY;
            else if (value == "medium" || value == "2")
                options.difficulty = snake::Difficulty::MEDIUM;
            else if (value == "hard" || value == "3")
                options.difficulty = snake::Difficulty::HARD;
            else if (value == "pro" || value == "4")
                options.difficulty = snake::Difficulty::PRO;
            else {
                std::cerr << std::format(
                    "wrong usecase of {}. Value <easy|medium|hard|pro> is required after argument {}", arg, arg);
                continue;
            }

        } else {
            std::cerr << "unknown argument. To specify difficulty user -d!";
            continue;
        }
    }

    return options;
}

int main(int argc, char** argv) {
    std::signal(SIGINT, restore_terminal);

    GameOptions options = parse_arguments({argv, static_cast<size_t>(argc)});

    snake::Terminal terminal;
    snake::Game game{terminal, options.difficulty.value_or(snake::Difficulty::MEDIUM)};

    game.run();
    terminal.set_blocking(true);

    while (true) {
        char c{terminal.read_input()};

        if (c == 'q')
            break;
        if (c == 'r') {
            terminal.set_blocking(false);
            game.reset();
            game.run();
            terminal.set_blocking(true);
        }
    }
}