#include "qt_ui_factory.hpp"

using namespace dim;

QtUIFactory::QtUIFactory(Game* g) : UIFactory(g) {}

void QtUIFactory::clear_data() {
    game->remove_objs(); 
    if(game_map) game_map->remove_objs(); 
    delete mario; mario = nullptr;
    boxes.clear(); full_boxes.clear(); ships.clear(); enemies.clear(); moneys.clear(); moving_platforms.clear();
    flying_enemies.clear(); jumping_enemies.clear(); 
}

void QtUIFactory::create_box(const Coord& c, int w, int h) {
    auto* b = new QtBox(c, w, h); boxes.push_back(b); game->add_map_movable(b); game->add_static_obj(b); game_map->add_obj(b);
}
void QtUIFactory::create_enemy(const Coord& c, int w, int h) {
    auto* e = new QtEnemy(c, w, h); enemies.push_back(e); game->add_map_movable(e); game->add_movable(e); game->add_collisionable(e); game_map->add_obj(e);
}

FlyingEnemy* QtUIFactory::create_flying_enemy(const Coord& c, int w, int h, float hs) {
    auto* e = new QtFlyingEnemy(c, w, h, hs); 
    flying_enemies.push_back(e); 
    game->add_map_movable(e); 
    game->add_movable(e); 
    game->add_collisionable(e); 
    game_map->add_obj(e); 
    return e;
}

JumpingEnemy* QtUIFactory::create_jumping_enemy(const Coord& c, int w, int h, int ji) {
    auto* e = new QtJumpingEnemy(c, w, h, ji); 
    jumping_enemies.push_back(e); 
    game->add_map_movable(e); 
    game->add_movable(e); 
    game->add_collisionable(e); 
    game_map->add_obj(e); 
    return e;
}

void QtUIFactory::create_full_box(const Coord& c, int w, int h) {
    auto* b = new QtFullBox(c, w, h, this); full_boxes.push_back(b); game->add_collisionable(b); game->add_map_movable(b); game->add_static_obj(b); game_map->add_obj(b);
}
void QtUIFactory::create_mario(const Coord& c, int w, int h) {
    if (mario) { delete mario; }
    mario = new QtMario(c, w, h); game->add_collisionable(mario); game->add_movable(mario); game->add_mario(mario); game_map->add_obj(mario);
}
void QtUIFactory::create_money(const Coord& c, int w, int h) {
    auto* m = new QtMoney(c, w, h); moneys.push_back(m); game->add_map_movable(m); game->add_movable(m); game->add_collisionable(m); game_map->add_obj(m);
}
void QtUIFactory::create_ship(const Coord& c, int w, int h) {
    auto* s = new QtShip(c, w, h); ships.push_back(s); game->add_map_movable(s); game->add_static_obj(s); game_map->add_obj(s);
}
MovingPlatform* QtUIFactory::create_moving_platform(const Coord& c, int w, int h, float hs, float l, float r) {
    auto* p = new QtMovingPlatform(c, w, h, hs, l, r); moving_platforms.push_back(p); game->add_map_movable(p); game->add_movable(p); game->add_static_obj(p); game->add_collisionable(p); game_map->add_obj(p); return p;
}
Grade5* QtUIFactory::create_grade5(const Coord& c, int w, int h) {
    auto* g = new QtGrade5(c, w, h); game->add_movable(g); game->add_collisionable(g); game_map->add_obj(g); return g;
}
Grade2* QtUIFactory::create_grade2(const Coord& c, int w, int h) {
    auto* g = new QtGrade2(c, w, h); game->add_movable(g); game->add_collisionable(g); game_map->add_obj(g); return g;
}
void QtUIFactory::create_grade_box5(const Coord& c, int w, int h) {}
void QtUIFactory::create_grade_box2(const Coord& c, int w, int h) {}

GameMap* QtUIFactory::get_game_map(int h, int w) {
    if (!game_map) game_map = new QtGameMap(h, w, game);
    return game_map;
}
Mario* QtUIFactory::get_mario() { return mario; }
