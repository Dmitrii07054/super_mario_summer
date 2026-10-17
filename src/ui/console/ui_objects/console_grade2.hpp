#pragma once
#include <functional>
#include "console_ui_obj_rect_adapter.hpp"
#include "grade2.hpp"

namespace dim {
    class ConsoleGrade2 : public Grade2, public ConsoleUIObjectRectAdapter {
    public:
        ConsoleGrade2(const Coord& top_left, const int width, const int height,
                      std::function<void()> on_collect);

        char get_brush() const noexcept override;
    };
}