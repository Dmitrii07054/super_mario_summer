#pragma once

#include "console_box.hpp"
#include "console_enemy.hpp"
#include "console_full_box.hpp"
#include "console_game_map.hpp"
#include "console_mario.hpp"
#include "console_money.hpp"
#include "console_ship.hpp"
#include "ui_factory.hpp"
#include "flying_enemy.hpp"
#include "jumping_enemy.hpp"
#include "moving_platform.hpp"

#include "grade5.hpp"
#include "grade2.hpp"
#include "grade_box5.hpp"
#include "grade_box2.hpp"

#include "console_grade5.hpp"
#include "console_grade2.hpp"
#include "console_grade_box5.hpp"
#include "console_grade_box2.hpp"

#include <functional>

namespace dim {
	class ConsoleUIFactory : public UIFactory {
		private:
			ConsoleGameMap* game_map = nullptr;
			std::vector<ConsoleBox*> boxes;
			std::vector<ConsoleFullBox*> full_boxes;
			std::vector<ConsoleShip*> ships;
			ConsoleMario* mario = nullptr;
			std::vector<ConsoleEnemy*> enemies;
			std::vector<ConsoleMoney*> moneys;
			std::vector<FlyingEnemy*> flying_enemies_;
			std::vector<JumpingEnemy*> jumping_enemies_;
			std::vector<MovingPlatform*> moving_platforms_;
			
			std::vector<Grade5*> grades5_;
			std::vector<Grade2*> grades2_;
			std::vector<GradeBox5*> grade_boxes5_;
			std::vector<GradeBox2*> grade_boxes2_;
			
			std::function<void()> on_grade2_collect_;

		public:
			ConsoleUIFactory(Game* game);
			
			void clear_data() override;
			void create_box(
				const Coord& top_left, const int width, const int height
			) override;
			void create_enemy(
				const Coord& top_left, const int width, const int height
			) override;
			void create_full_box(
				const Coord& top_left, const int width, const int height
			) override;
			void create_mario(
				const Coord& top_left, const int width, const int height
			) override;
			void create_money(
				const Coord& top_left, const int width, const int height
			) override;
			void create_ship(
				const Coord& top_left, const int width, const int height
			) override;
			
			void set_grade2_callback(std::function<void()> cb) { on_grade2_collect_ = cb; }
			
			GameMap* get_game_map(const int height, const int width) override;
			Mario* get_mario() override;
			FlyingEnemy* create_flying_enemy(const Coord& top_left, int width, int height, float hspeed) override;
			JumpingEnemy* create_jumping_enemy(const Coord& top_left, int width, int height, int jump_interval) override;
			MovingPlatform* create_moving_platform(const Coord& pos, int w, int h, float hspeed, float left_bound, float right_bound) override;
			
			Grade5* create_grade5(const Coord& pos, int w, int h) override;
			Grade2* create_grade2(const Coord& pos, int w, int h) override;
			void create_grade_box5(const Coord& pos, int w, int h) override;
			void create_grade_box2(const Coord& pos, int w, int h) override;
			
	};
}
