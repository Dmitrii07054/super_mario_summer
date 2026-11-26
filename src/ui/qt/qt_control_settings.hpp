#pragma once
#include "os_control_settings.hpp"
#include <QGraphicsView>
#include <QApplication>

namespace dim {
    class QtControlSettings : public OSControlSettings {
    private:
        QGraphicsView* view;
    public:
        QtControlSettings(QGraphicsView* v) : view(v) {}
        
        void init() override {} 
        void set_cursor_start_position() override {} 
        
        void update_view(float mario_x, float mario_y) {
            view->centerOn(mario_x * 32, mario_y * 32);
            QApplication::processEvents(); 
        }
    };
}