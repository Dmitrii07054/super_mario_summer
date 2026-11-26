#pragma once
#include <vector>
#include "ui_factory.hpp"
#include "qt_game_map.hpp"
#include "qt_objects.hpp"

namespace dim {
    class QtUIFactory : public UIFactory {
    private:
        QtGameMap* game_map = nullptr;
        QtMario* mario = nullptr;
        std::vector<QtBox*> boxes;
        std::vector<QtFullBox*> full_boxes;
        std::vector<QtShip*> ships;
        std::vector<QtEnemy*> enemies;
        
        std::vector<QtFlyingEnemy*> flying_enemies;
        std::vector<QtJumpingEnemy*> jumping_enemies;
        
        std::vector<QtMoney*> moneys;
        std::vector<QtMovingPlatform*> moving_platforms;

    public:
        QtUIFactory(Game* game);
        void clear_data() override;
        void create_box(const Coord&, int, int) override;
        void create_enemy(const Coord&, int, int) override;
        void create_full_box(const Coord&, int, int) override;
        void create_mario(const Coord&, int, int) override;
        void create_money(const Coord&, int, int) override;
        void create_ship(const Coord&, int, int) override;
        
        FlyingEnemy* create_flying_enemy(const Coord&, int, int, float) override;
        JumpingEnemy* create_jumping_enemy(const Coord&, int, int, int) override;
        
        MovingPlatform* create_moving_platform(const Coord&, int, int, float, float, float) override;
        Grade5* create_grade5(const Coord&, int, int) override;
        Grade2* create_grade2(const Coord&, int, int) override;
        void create_grade_box5(const Coord&, int, int) override;
        void create_grade_box2(const Coord&, int, int) override;

        GameMap* get_game_map(int height, int width) override;
        Mario* get_mario() override;
    };
}
