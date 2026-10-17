#include "grade5.hpp"
#include "map_movable.hpp"

using dim::Grade5;

Grade5::Grade5(const Coord& top_left, const int width, const int height)
    : RectMapMovableAdapter(top_left, width, height) {
    vspeed = 0;
    hspeed = 0.2;
}

dim::Rect Grade5::get_rect() const noexcept {
    return {top_left, width, height};
}

dim::Speed Grade5::get_speed() const noexcept {
    return {vspeed, hspeed};
}

void Grade5::process_horizontal_static_collision(Rect* obj) noexcept {
    hspeed = -hspeed;
    move_horizontally();
}

void Grade5::process_mario_collision(Collisionable* mario) noexcept {
    kill();
}

void Grade5::process_vertical_static_collision(Rect* obj) noexcept {
    if (vspeed > 0) {
        top_left.y -= vspeed;
        vspeed = 0;
    }
}
