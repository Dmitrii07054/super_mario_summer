#pragma once

#include "rect.hpp"
#include "speed.hpp"
#include "rect_map_movable_adapter.hpp"
#include "movable.hpp"
#include "collisionable.hpp"
#include "console_ui_obj_rect_adapter.hpp"

namespace dim {
    class MovingPlatform : public RectMapMovableAdapter,
                           public Movable,
                           public Collisionable,
                           public ConsoleUIObjectRectAdapter {
    private:
        float left_bound_;      // левая граница движения
        float right_bound_;     // правая граница движения
        bool moving_right_;     // направление движения
        float last_x;           // позиция платформы на начало кадра

    public:
        MovingPlatform(const Coord& top_left, int width, int height,
                       float hspeed, float left_bound, float right_bound);

        // ===== Collisionable =====
        Rect get_rect() const noexcept override;
        Speed get_speed() const noexcept override;
        void process_horizontal_static_collision(Rect* obj) noexcept override;
        void process_vertical_static_collision(Rect* obj) noexcept override;
        void process_mario_collision(Collisionable* mario) noexcept override;

        // ===== Movable =====
        void move_horizontally() noexcept override;
        void move_vertically() noexcept override;

        // ===== MapMovable =====
        void move_map_left() noexcept override;
        void move_map_right() noexcept override;

        // ===== ConsoleUIObjectRectAdapter =====
        char get_brush() const noexcept override;

        // ===== Геттеры/сеттеры для дельты =====
        float get_hspeed() const noexcept;
        float get_delta_x() const noexcept;
        void update_prev_x() noexcept;
		
		bool is_on_platform(Collisionable* obj) const noexcept;
    };
}