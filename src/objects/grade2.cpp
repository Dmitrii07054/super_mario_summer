#include "grade2.hpp" 
#include "map_movable.hpp"

using dim::Grade2;

Grade2::Grade2(const Coord& top_left, const int width, const int height, std::function<void()> on_collect)
    : RectMapMovableAdapter(top_left, width, height)
    , on_collect_(on_collect) {
    vspeed = 0;
    hspeed = 0.2;
}

dim::Rect Grade2::get_rect() const noexcept {
    return {top_left, width, height};
}

dim::Speed Grade2::get_speed() const noexcept {
    return {vspeed, hspeed};
}

void Grade2::process_horizontal_static_collision(Rect* obj) noexcept {
    hspeed = -hspeed;
    move_horizontally();
}

void Grade2::process_mario_collision(Collisionable* mario) noexcept {
    if (on_collect_) {
        on_collect_();
    }
    kill();
}

void Grade2::process_vertical_static_collision(Rect* obj) noexcept {
    if (vspeed > 0) {
        top_left.y -= vspeed;
        vspeed = 0;
    }
}
