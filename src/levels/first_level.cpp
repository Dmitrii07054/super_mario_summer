#include "first_level.hpp"

#include "second_level.hpp"

using dim::FirstLevel;

FirstLevel::FirstLevel(UIFactory* ui_factory) : GameLevel(ui_factory) {
	init_data();
}

dim::GameLevel* FirstLevel::get_next() {
	if (!next) {
		clear_data();
		next = new dim::SecondLevel(ui_factory);
	}
	return next;
}

void FirstLevel::init_data() {
	ui_factory->create_mario({39, 19}, 3, 3);
	
	ui_factory->create_ship({20, 25}, 40, 2);
	
	ui_factory->create_full_box({30, 15}, 5, 3);
	ui_factory->create_full_box({50, 15}, 5, 3);
	
	ui_factory->create_ship({60, 20}, 40, 2);
	
	ui_factory->create_box({60, 10}, 10, 3);
	ui_factory->create_full_box({70, 10}, 5, 3);
	ui_factory->create_box({75, 10}, 5, 3);
	ui_factory->create_full_box({80, 10}, 5, 3);
	ui_factory->create_box({85, 10}, 10, 3);
	
	ui_factory->create_grade_box2({40, 15}, 5, 3);

	ui_factory->create_grade_box5({110, 18}, 5, 3);

	ui_factory->create_grade_box2({135, 15}, 5, 3);

	ui_factory->create_grade_box5({165, 15}, 5, 3);
	
	ui_factory->create_ship({100, 25}, 20, 2);
	ui_factory->create_ship({120, 20}, 10, 7);
	ui_factory->create_ship({150, 25}, 40, 2);
	ui_factory->create_ship({210, 20}, 15, 7);
	
	ui_factory->create_enemy({20, 5}, 3, 2);
	
	ui_factory->create_enemy({70, 15}, 3, 2);
	ui_factory->create_enemy({80, 5}, 3, 2);
	ui_factory->create_enemy({120, 18}, 3, 2);
	ui_factory->create_enemy({160, 5}, 3, 2);
	
	ui_factory->create_flying_enemy({20, 5}, 3, 2, 0.1f);
}
