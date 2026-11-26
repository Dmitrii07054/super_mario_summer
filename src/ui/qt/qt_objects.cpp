#include "qt_objects.hpp"
using namespace dim;

QtMario::QtMario(const Coord& c, int w, int h) : Mario(c, w, h), QtUIObjectRectAdapter(c, w, h) {}
QString QtMario::get_sprite() const { return ":/images/mario.png"; } 

QtEnemy::QtEnemy(const Coord& c, int w, int h) : Enemy(c, w, h), QtUIObjectRectAdapter(c, w, h) {}
QString QtEnemy::get_sprite() const { return ":/images/enemy.png"; }

QtBox::QtBox(const Coord& c, int w, int h) : Box(c, w, h), QtUIObjectRectAdapter(c, w, h) {}
QString QtBox::get_sprite() const { return ""; }

QtFullBox::QtFullBox(const Coord& c, int w, int h, UIFactory* f) : FullBox(c, w, h, f), QtUIObjectRectAdapter(c, w, h) {}
QString QtFullBox::get_sprite() const { return ":/images/box.png"; }

QtMoney::QtMoney(const Coord& c, int w, int h) : Money(c, w, h), QtUIObjectRectAdapter(c, w, h) {}
QString QtMoney::get_sprite() const { return ":/images/box.png"; }

QtShip::QtShip(const Coord& c, int w, int h) : Ship(c, w, h), QtUIObjectRectAdapter(c, w, h) {}
QString QtShip::get_sprite() const { return ""; }

QtMovingPlatform::QtMovingPlatform(const Coord& c, int w, int h, float hs, float l, float r) : MovingPlatform(c, w, h, hs, l, r), QtUIObjectRectAdapter(c, w, h) {}
QString QtMovingPlatform::get_sprite() const { return ""; }

QtGrade5::QtGrade5(const Coord& c, int w, int h) : Grade5(c, w, h), QtUIObjectRectAdapter(c, w, h) {}
QString QtGrade5::get_sprite() const { return ":/images/box.png"; }

QtGrade2::QtGrade2(const Coord& c, int w, int h) : Grade2(c, w, h, [](){}), QtUIObjectRectAdapter(c, w, h) {}
QString QtGrade2::get_sprite() const { return ":/images/box.png"; }

QtFlyingEnemy::QtFlyingEnemy(const Coord& c, int w, int h, float hs) 
    : FlyingEnemy(c, w, h, hs), QtUIObjectRectAdapter(c, w, h) {}
QString QtFlyingEnemy::get_sprite() const { return ":/images/enemy.png"; }

QtJumpingEnemy::QtJumpingEnemy(const Coord& c, int w, int h, int ji) 
    : JumpingEnemy(c, w, h, ji), QtUIObjectRectAdapter(c, w, h) {}
QString QtJumpingEnemy::get_sprite() const { return ":/images/enemy.png"; }
