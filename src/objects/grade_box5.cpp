#include "grade_box5.hpp"
#include "ui_factory.hpp"

using dim::GradeBox5;

GradeBox5::GradeBox5(const Coord& top_left, const int width, const int height, UIFactory* ui_factory)
    : RectMapMovableAdapter(top_left, width, height)
    , ui_factory(ui_factory) {}

dim::Rect GradeBox5::get_rect() const noexcept {
    return {top_left, width, height};
}

dim::Speed GradeBox5::get_speed() const noexcept {
    return {0, 0};
}

void GradeBox5::process_horizontal_static_collision(Rect*) noexcept {
}

void GradeBox5::process_mario_collision(Collisionable* mario) noexcept {
    if (mario->get_speed().v < 0) {
		kill();
        ui_factory->create_grade5({top_left.x, top_left.y - 3}, 3, 3);
    }
}

void GradeBox5::process_vertical_static_collision(Rect*) noexcept {
}
