#include "grade_box2.hpp"
#include "ui_factory.hpp"

using dim::GradeBox2;

GradeBox2::GradeBox2(const Coord& top_left, const int width, const int height, UIFactory* ui_factory)
    : RectMapMovableAdapter(top_left, width, height)
    , ui_factory(ui_factory) {}

dim::Rect GradeBox2::get_rect() const noexcept {
    return {top_left, width, height};
}

dim::Speed GradeBox2::get_speed() const noexcept {
    return {0, 0};
}

void GradeBox2::process_horizontal_static_collision(Rect*) noexcept {
}

void GradeBox2::process_mario_collision(Collisionable* mario) noexcept {
    if (mario->get_speed().v < 0) {
		kill();
        ui_factory->create_grade2({top_left.x, top_left.y - 3}, 3, 3);
    }
}

void GradeBox2::process_vertical_static_collision(Rect*) noexcept {
}
