#include "console_grade_box5.hpp"

using dim::ConsoleGradeBox5;

ConsoleGradeBox5::ConsoleGradeBox5(const Coord& top_left, const int width, const int height, UIFactory* ui_factory)
    : GradeBox5(top_left, width, height, ui_factory) {}

char ConsoleGradeBox5::get_brush() const noexcept {
    return '?';
}