 #include "qt_ui_obj_rect_adapter.hpp"
using dim::QtUIObjectRectAdapter;
QtUIObjectRectAdapter::QtUIObjectRectAdapter(const Coord& top_left, int width, int height) : Rect(top_left, width, height) {}
int QtUIObjectRectAdapter::get_height() const noexcept { return Rect::get_height(); }
int QtUIObjectRectAdapter::get_width() const noexcept { return width; }
float QtUIObjectRectAdapter::get_x() const noexcept { return Rect::get_x(); }
float QtUIObjectRectAdapter::get_y() const noexcept { return Rect::get_y(); }