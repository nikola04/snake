#pragma once

#include <string_view>

namespace snake {

enum class Color { Reset, Red, Green, Yellow, Blue, Cyan };

constexpr std::string_view color_code(Color color) {
    switch (color) {
    case Color::Reset:
        return "\033[0m";
    case Color::Red:
        return "\033[31m";
    case Color::Green:
        return "\033[32m";
    case Color::Yellow:
        return "\033[33m";
    case Color::Blue:
        return "\033[34m";
    case Color::Cyan:
        return "\033[36m";
    }

    return "\033[0m";
}

} // namespace snake