#pragma once
#include "qt_ui_obj_rect_adapter.hpp"
#include "mario.hpp"
#include "enemy.hpp"
#include "flying_enemy.hpp"
#include "jumping_enemy.hpp"
#include "box.hpp"
#include "full_box.hpp"
#include "money.hpp"
#include "ship.hpp"
#include "moving_platform.hpp"
#include "grade5.hpp"
#include "grade2.hpp"
#include "grade_box5.hpp"
#include "grade_box2.hpp"

namespace dim {
    class QtMario : public Mario, public QtUIObjectRectAdapter {
    public:
        QtMario(const Coord& c, int w, int h);
        QString get_sprite() const override;
    };
    class QtEnemy : public Enemy, public QtUIObjectRectAdapter {
    public:
        QtEnemy(const Coord& c, int w, int h);
        QString get_sprite() const override;
    };
    class QtBox : public Box, public QtUIObjectRectAdapter {
    public:
        QtBox(const Coord& c, int w, int h);
        QString get_sprite() const override;
    };
    class QtFullBox : public FullBox, public QtUIObjectRectAdapter {
    public:
        QtFullBox(const Coord& c, int w, int h, UIFactory* f);
        QString get_sprite() const override;
    };
    class QtMoney : public Money, public QtUIObjectRectAdapter {
    public:
        QtMoney(const Coord& c, int w, int h);
        QString get_sprite() const override;
    };
    class QtShip : public Ship, public QtUIObjectRectAdapter {
    public:
        QtShip(const Coord& c, int w, int h);
        QString get_sprite() const override;
    };
    class QtMovingPlatform : public MovingPlatform, public QtUIObjectRectAdapter {
    public:
        QtMovingPlatform(const Coord& c, int w, int h, float hs, float l, float r);
        QString get_sprite() const override;
    };
    
    class QtGrade5 : public Grade5, public QtUIObjectRectAdapter {
    public:
        QtGrade5(const Coord& c, int w, int h);
        QString get_sprite() const override;
    };
    class QtGrade2 : public Grade2, public QtUIObjectRectAdapter {
    public:
        QtGrade2(const Coord& c, int w, int h);
        QString get_sprite() const override;
    };
	

	class QtFlyingEnemy : public FlyingEnemy, public QtUIObjectRectAdapter {
	public:
		QtFlyingEnemy(const Coord& c, int w, int h, float hspeed);
		QString get_sprite() const override;
	};

	class QtJumpingEnemy : public JumpingEnemy, public QtUIObjectRectAdapter {
	public:
		QtJumpingEnemy(const Coord& c, int w, int h, int jump_interval);
		QString get_sprite() const override;
	};
}
