#include "console_grade5.hpp"

using dim::ConsoleGrade5;

ConsoleGrade5::ConsoleGrade5(const Coord& top_left, const int width, const int height)
    : Grade5(top_left, width, height) {}

char ConsoleGrade5::get_brush() const noexcept {
    return '5';
}