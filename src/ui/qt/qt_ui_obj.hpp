#pragma once
#include <QString>
namespace dim {
    class QtUIObject {
    public:
        virtual ~QtUIObject() = default;
        virtual QString get_sprite() const = 0;
        virtual int get_width() const noexcept = 0;
        virtual int get_height() const noexcept = 0;
        virtual float get_x() const noexcept = 0;
        virtual float get_y() const noexcept = 0;
    };
}