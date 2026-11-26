#pragma once
#include <QGraphicsScene>
#include <vector>
#include "game_map.hpp"
#include "qt_ui_obj.hpp"
#include "game.hpp" 

namespace dim {
    class QtGameMap : public GameMap, public QGraphicsScene {
    private:
        std::vector<QtUIObject*> objs;
        Game* game;
    public:
        QtGameMap(int height, int width, Game* g);
        void add_obj(QtUIObject* obj);
        
        void clear() noexcept override;
        void refresh() noexcept override;
        void show() const noexcept override {}
        
        void remove_obj(QtUIObject* obj);
        void remove_objs() override;
    };
}
