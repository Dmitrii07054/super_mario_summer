#include <iostream>
#include <thread>
#include <chrono>

#ifdef QT_GAME
    #include <QApplication>
    #include "qt_ui_factory.hpp"
    #include "qt_game_map.hpp"
    #include "qt_keyboard.hpp"
    #include "qt_control_settings.hpp"
#else
    #include "console_ui_factory.hpp"
    #ifdef WINDOWS_CONSOLE
        #include "windows_control_settings.hpp"
        #include "windows_keyboard.hpp"
    #elif defined(LINUX_CONSOLE)
        #include "linux_control_settings.hpp"
        #include "linux_keyboard.hpp"
        #include "ncurses.h"
    #endif
#endif

#include "first_level.hpp"
#include "game.hpp"
#include "game_level.hpp"
#include "mario.hpp"
#include "ui_factory.hpp"
#include "os_control_settings.hpp"
#include "keyboard.hpp"

int main(int argc, char* argv[]) {
    dim::OSControlSettings* control_settings = nullptr;
    dim::KeyBoard* keyboard = nullptr;
    dim::UIFactory* ui_factory = nullptr;
    dim::Game game;
    auto frame_delay = std::chrono::milliseconds(0);

    #ifdef QT_GAME
        QApplication app(argc, argv);
        ui_factory = new dim::QtUIFactory(&game);
        dim::GameMap* game_map_qt = ui_factory->get_game_map(30, 200);
        
        dim::QtGameView view(dynamic_cast<dim::QtGameMap*>(game_map_qt));
        view.showMaximized();
        keyboard = new dim::QtKeyboard(&view);
        control_settings = new dim::QtControlSettings(&view);
        frame_delay = std::chrono::milliseconds(16);
    #else
        #ifdef WINDOWS_CONSOLE
            control_settings = new dim::WindowsControlSettings();
            keyboard = new dim::WindowsKeyBoard();
            frame_delay = std::chrono::milliseconds(10);
        #elif defined(LINUX_CONSOLE)
            control_settings = new dim::LinuxControlSettings(30, 200);
            keyboard = new dim::LinuxKeyboard();
            frame_delay = std::chrono::milliseconds(50);
        #endif
        ui_factory = new dim::ConsoleUIFactory(&game);
    #endif
    
    control_settings->init();
    keyboard->on();

    dim::GameLevel* game_level = new dim::FirstLevel(ui_factory);
    dim::Mario* mario = ui_factory->get_mario();
    dim::GameMap* game_map = ui_factory->get_game_map(30, 200);
    
    #ifndef QT_GAME
        auto* console_factory = dynamic_cast<dim::ConsoleUIFactory*>(ui_factory);
        if (console_factory) {
            console_factory->set_grade2_callback([&mario]() {
                if (mario) { mario->decrease_lives(); if (mario->get_lives() <= 0) mario->kill(); }
            });
        }
    #endif

    dim::UserInput user_input;
    do {
        user_input = keyboard->get_user_input();
        
        switch (user_input) {
            case dim::UserInput::MAP_LEFT:
                mario->move_map_left();
                if (!game.check_static_collisions(mario)) game.move_map_left();
                mario->move_map_right();
                break;
            case dim::UserInput::MAP_RIGHT:
                mario->move_map_right();
                if (!game.check_static_collisions(mario)) game.move_map_right();
                mario->move_map_left();
                break;
            case dim::UserInput::MARIO_JUMP:
                mario->jump();
                break;
            case dim::UserInput::EXIT:
                game.finish();
                break;
            case dim::UserInput::NONE:
                break;
        }
        
        game.move_objs_horizontally();
        game.check_horizontally_static_collisions();
        game.move_objs_vertically();
        game.check_mario_collision();
        game.check_platform_collisions();
        game.check_vertically_static_collisions();
        
        if (game_map->is_below_map(mario->get_top()) || !mario->is_active()) {
            keyboard->off(); keyboard->on();
            game_level->restart();
            mario = ui_factory->get_mario();
            std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        }
        
        if (game.is_level_end()) {
            if (!game_level->is_final()) {
                game_level = game_level->get_next();
                mario = ui_factory->get_mario();
                std::this_thread::sleep_for(std::chrono::milliseconds(1000));
                keyboard->off(); keyboard->on();
                game.start_level();
            } else {
                game.finish();
            }
        }
        
        game_map->refresh();
        control_settings->set_cursor_start_position();
        game_map->show();
        
        #ifdef QT_GAME
            static_cast<dim::QtControlSettings*>(control_settings)->update_view(mario->get_x(), mario->get_y());
        #endif
        
        std::this_thread::sleep_for(frame_delay);
        
    } while (!game.is_finished());
    
    return 0;
}