#include "console_grade2.hpp"

using dim::ConsoleGrade2;

ConsoleGrade2::ConsoleGrade2(const Coord& top_left, const int width, const int height, std::function<void()> on_collect)
    : Grade2(top_left, width, height, on_collect) {}

char ConsoleGrade2::get_brush() const noexcept {
    return '2';
}