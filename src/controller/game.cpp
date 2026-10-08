#include "game.hpp"

#include <algorithm>

#include <iostream>

#include "moving_platform.hpp" 

using dim::Game;

Game::Game() {}

void Game::add_collisionable(Collisionable* obj) {
	collisionable_objs.push_back(obj);
}

void Game::add_map_movable(MapMovable* obj) {
	map_movable_objs.push_back(obj);
}

void Game::add_mario(Mario* obj) {
	mario = obj;
}

void Game::add_movable(Movable* obj) {
	movable_objs.push_back(obj);
}

void Game::add_static_obj(Rect* obj) {
	static_objs.push_back(obj);
}

void Game::check_horizontally_static_collisions() noexcept {
    for (Collisionable* obj : collisionable_objs) {
        for (Rect* static_obj : static_objs) {
            // ===== ПРОПУСКАЕМ СТОЛКНОВЕНИЕ ОБЪЕКТА С САМИМ СОБОЙ =====
            if (dynamic_cast<Rect*>(obj) == static_obj) continue;

            if (obj->has_collision(static_obj)) {
                obj->process_horizontal_static_collision(static_obj);
                break;
            }
        }
    }
}



void Game::check_mario_collision() {
    for (int i = 0; i < collisionable_objs.size(); i++) {
        Collisionable* obj = collisionable_objs[i];
        Rect mario_rect = mario->get_rect();   // ← сохраняем в переменную
		if (obj->has_collision(&mario_rect)) {
            obj->process_mario_collision(mario);
            if (!mario->is_active()) {
                break;
            } else if (!obj->is_active()) {
                // TODO
                collisionable_objs[i] = collisionable_objs.back();
                collisionable_objs.pop_back();
                i--;
            }
        }
    }
}

// ===== ДВИГАЕМ МАРИО И ВРАГОВ ВМЕСТЕ С ПЛАТФОРМАМИ =====
void Game::check_platform_collisions() noexcept {
    for (Collisionable* platform : collisionable_objs) {
        // Проверяем, что это MovingPlatform
        MovingPlatform* mp = dynamic_cast<MovingPlatform*>(platform);
        if (!mp) continue;

        // ===== ДЕЛЬТА = ВСЁ ДВИЖЕНИЕ ЗА КАДР (карта + своё) =====
        float delta = mp->get_delta_x();
        if (delta == 0) {
            mp->update_prev_x();
            continue;
        }

        // ===== ДВИГАЕМ МАРИО =====
        if (mario && mario->is_active()) {
            if (mp->is_on_platform(mario)) {   // ← используем is_on_platform!
                mario->move_horizontal_offset(delta);
            }
        }

        // ===== ДВИГАЕМ ВРАГОВ =====
        for (Collisionable* obj : collisionable_objs) {
            if (obj == platform) continue;
            if (obj == mario) continue;
            if (!obj->is_active()) continue;

            if (mp->is_on_platform(obj)) {     // ← используем is_on_platform!
                Movable* movable = dynamic_cast<Movable*>(obj);
                if (movable) {
                    movable->move_horizontal_offset(delta);
                }
            }
        }

        // ===== ОБНОВЛЯЕМ last_x НА КОНЕЦ КАДРА =====
        mp->update_prev_x();
    }
}

bool Game::check_static_collisions(Collisionable* obj) const noexcept {
	for (Rect* static_obj: static_objs) {
		if (obj->has_collision(static_obj)) {
			return true;
		}
	}
	return false;
}

void Game::check_vertically_static_collisions() noexcept {
    if (static_objs.empty()) return;

    // Марио касается последнего объекта — конец уровня
    Rect mario_rect = mario->get_rect();
    if (mario->has_collision(static_objs[static_objs.size() - 1])) {
        is_level_end_ = true;
    }

    for (Collisionable* obj : collisionable_objs) {
        for (Rect* static_obj : static_objs) {
            // ===== ПРОПУСКАЕМ СТОЛКНОВЕНИЕ ОБЪЕКТА С САМИМ СОБОЙ =====
            if (dynamic_cast<Rect*>(obj) == static_obj) continue;

            if (obj->has_collision(static_obj)) {
                obj->process_vertical_static_collision(static_obj);
                break;
            }
        }
    }
}

void Game::finish() noexcept {
	is_finished_ = true;
}

bool Game::is_finished() const noexcept {
	return is_finished_;
}

bool Game::is_level_end() const noexcept {
	return is_level_end_;
}

void Game::move_map_left() noexcept {
	for (MapMovable* obj: map_movable_objs) {
		obj->move_map_left();
	}
}

void Game::move_map_right() noexcept {
	for (MapMovable* obj: map_movable_objs) {
		obj->move_map_right();
	}
}

void Game::move_objs_horizontally() noexcept {
	for (Movable* obj: movable_objs) {
		obj->move_horizontally();
	}
}

void Game::move_objs_vertically() noexcept {
	for (Movable* obj: movable_objs) {
		obj->move_vertically();
	}
}

void Game::remove_collisionable(Collisionable* obj) {
	remove_obj(collisionable_objs, obj);
}

void Game::remove_map_movable(MapMovable* obj) {
	remove_obj(map_movable_objs, obj);
}

void Game::remove_mario() noexcept {
	mario = nullptr;
}

void Game::remove_movable(Movable* obj) {
	remove_obj(movable_objs, obj);
}

void Game::remove_objs() {
	collisionable_objs.clear();
	map_movable_objs.clear();
	movable_objs.clear();
	static_objs.clear();
	remove_mario();
}

void Game::remove_static_obj(Rect* obj) {
	remove_obj(static_objs, obj);
}

void Game::start_level() noexcept {
	is_level_end_ = false;
}

// ----------------------------------------------------------------------------
// 									PRIVATE
// ----------------------------------------------------------------------------
template<class T>
void Game::remove_obj(std::vector<T*>& container, T* obj) {
	container.erase(
		std::remove(
			container.begin(), container.end(), obj
		), 
		container.end()
	);
}
