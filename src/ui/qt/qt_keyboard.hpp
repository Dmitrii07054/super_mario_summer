#pragma once
#include "keyboard.hpp"
#include <QGraphicsView>
#include <QKeyEvent>
#include <thread>
#include <chrono>

namespace dim {

    class QtGameView : public QGraphicsView {
    public:
        bool key_left = false;
        bool key_right = false;
        bool key_jump = false;

        QtGameView(QGraphicsScene* scene) : QGraphicsView(scene) {
            setFocusPolicy(Qt::StrongFocus);
            setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
            setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        }

    protected:
        void keyPressEvent(QKeyEvent* e) override {
            if (e->key() == Qt::Key_A) key_right = true;
            if (e->key() == Qt::Key_D) key_left = true;
            if (e->key() == Qt::Key_Space) key_jump = true;
        }

        void keyReleaseEvent(QKeyEvent* e) override {
            if (e->key() == Qt::Key_A) key_right = false;
            if (e->key() == Qt::Key_D) key_left = false;
            if (e->key() == Qt::Key_Space) key_jump = false;
        }
    };

    class QtKeyboard : public KeyBoard {
    private:
        QtGameView* view;
    public:
        QtKeyboard(QtGameView* v) : view(v) {}

        void on() override {} 
        void off() override {}

        UserInput get_user_input() override {
            if (view->key_left) return UserInput::MAP_LEFT;
            if (view->key_right) return UserInput::MAP_RIGHT;
            if (view->key_jump) {
                view->key_jump = false;
                return UserInput::MARIO_JUMP;
            }
            return UserInput::NONE;
        }

        void sleep(int ms) {
            std::this_thread::sleep_for(std::chrono::milliseconds(ms));
        }
    };
}