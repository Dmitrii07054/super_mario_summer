#include "mario.hpp"

#include "map_movable.hpp"

using dim::Mario;

Mario::Mario(const Coord& top_left, const int width, const int height) 
	: Movable(top_left, width, height, 0, 0) {}

dim::Rect Mario::get_rect() const noexcept {
	return {top_left, width, height};
}

dim::Speed Mario::get_speed() const noexcept {
	return {vspeed, hspeed};
}

void Mario::move_map_left() noexcept {
	move_horizontal_offset(dim::MapMovable::MAP_STEP);
}

void Mario::move_map_right() noexcept {
	move_horizontal_offset(-dim::MapMovable::MAP_STEP);
}

void Mario::process_horizontal_static_collision(Rect* obj) noexcept {
	hspeed = -hspeed;
	move_horizontally();
}

void Mario::process_mario_collision(Collisionable* mario) noexcept {}

void Mario::process_vertical_static_collision(Rect* obj) noexcept {
	if (vspeed > 0) {
		top_left.y -= vspeed;
	} else if (vspeed < 0) {
		top_left.y -= vspeed;
	}
	vspeed = 0;
}

int Mario::get_lives() const noexcept {
    return lives_;
}

void Mario::decrease_lives() noexcept {
    lives_--;
}
