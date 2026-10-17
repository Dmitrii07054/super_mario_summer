#include "moving_platform.hpp"
#include "mario.hpp"
#include "rect.hpp"
#include "speed.hpp"

using namespace dim;
using dim::MovingPlatform;

MovingPlatform::MovingPlatform(const Coord& top_left, int width, int height,
                               float hspeed, float left_bound, float right_bound)

    : RectMapMovableAdapter(top_left, width, height)
    , left_bound_(left_bound)
    , right_bound_(right_bound)
    , moving_right_(true)
    , last_x(top_left.x) {
    this->hspeed = hspeed;
    this->vspeed = 0;
}

Rect MovingPlatform::get_rect() const noexcept {
    return {top_left, width, height};
}

Speed MovingPlatform::get_speed() const noexcept {
    return {vspeed, hspeed};
}

void MovingPlatform::process_horizontal_static_collision(Rect* obj) noexcept {
    moving_right_ = !moving_right_;
    if (moving_right_) {
        top_left.x += this->hspeed;
    } else {
        top_left.x -= this->hspeed;
    }
}

void MovingPlatform::process_vertical_static_collision(Rect*) noexcept {}

void MovingPlatform::process_mario_collision(Collisionable* mario) noexcept {}

void MovingPlatform::move_horizontally() noexcept {
    if (moving_right_) {
        top_left.x += this->hspeed;
        if (top_left.x + width >= right_bound_) {
            moving_right_ = false;
        }
    } else {
        top_left.x -= this->hspeed;
        if (top_left.x <= left_bound_) {
            moving_right_ = true;
        }
    }
}

void MovingPlatform::move_vertically() noexcept {}

void MovingPlatform::move_map_left() noexcept {
    top_left.x -= 1.0f;
    left_bound_ -= 1.0f;
    right_bound_ -= 1.0f;
}

void MovingPlatform::move_map_right() noexcept {
    top_left.x += 1.0f;  
    left_bound_ += 1.0f; 
    right_bound_ += 1.0f;
}

char MovingPlatform::get_brush() const noexcept {
    return '~';
}

float MovingPlatform::get_hspeed() const noexcept {
    return this->hspeed;
}

float MovingPlatform::get_delta_x() const noexcept {
    return top_left.x - last_x;
}

void MovingPlatform::update_prev_x() noexcept {
    last_x = top_left.x;
}

bool MovingPlatform::is_on_platform(Collisionable* obj) const noexcept {
    Rect obj_rect = obj->get_rect();
    Rect my_rect = this->get_rect();

    return obj_rect.get_bottom() >= my_rect.get_top() &&
           obj_rect.get_bottom() <= my_rect.get_top() + 5 &&
           obj_rect.get_left() < my_rect.get_right() &&
           obj_rect.get_right() > my_rect.get_left();
}

Rect MovingPlatform::get_rect() const noexcept {
	return {top_left, width, height};
}
char MovingPlatform::get_brush() const noexcept {
	return 'ok';
}

Speed MovingPlatform::get_speed() const noexcept {
	return {vspeed, hspeed};
}
	
void MovingPlatform::process_vertical_static_collision(Rect*) noexcept {}

void MovingPlatform::process_horizontal_static_collision(Rect*) noexcept {}

void MovingPlatform::process_mario_collision(Collisionable* mario) noexcept {}
