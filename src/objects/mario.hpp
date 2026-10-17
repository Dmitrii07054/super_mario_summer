#pragma once

#include "collisionable.hpp"
#include "movable.hpp"
#include "rect.hpp"
#include "speed.hpp"

namespace dim {
    class Mario : public Movable, public Collisionable {
    private:
        int lives_ = 3;

    public:
        Mario(const Coord& top_left, const int width, const int height);

        Rect get_rect() const noexcept override;
        Speed get_speed() const noexcept override;

        void move_map_left() noexcept;
        void move_map_right() noexcept;

        int get_lives() const noexcept;
        void decrease_lives() noexcept;

        void process_horizontal_static_collision(Rect*) noexcept override;
        void process_mario_collision(Collisionable*) noexcept override;
        void process_vertical_static_collision(Rect*) noexcept override;
    };
}
