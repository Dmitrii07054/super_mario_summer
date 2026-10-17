#pragma once

#include "console_ui_obj_rect_adapter.hpp"
#include "grade_box2.hpp"

namespace dim {
    class ConsoleGradeBox2 : public GradeBox2, public ConsoleUIObjectRectAdapter {
    public:
        ConsoleGradeBox2(const Coord& top_left, const int width, const int height, UIFactory* ui_factory);

        char get_brush() const noexcept override;
    };
}