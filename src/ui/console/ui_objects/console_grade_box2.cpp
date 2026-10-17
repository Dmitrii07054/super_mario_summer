#include "console_grade_box2.hpp"

using dim::ConsoleGradeBox2;

ConsoleGradeBox2::ConsoleGradeBox2(const Coord& top_left, const int width, const int height, UIFactory* ui_factory)
    : GradeBox2(top_left, width, height, ui_factory) {}

char ConsoleGradeBox2::get_brush() const noexcept {
    if (is_active_) {
        return '?';
    } else {
        return '-';
    }
}