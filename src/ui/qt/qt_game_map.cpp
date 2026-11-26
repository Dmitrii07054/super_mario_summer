#include "qt_game_map.hpp"
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QPen>
#include <QBrush>
#include <algorithm>

using namespace dim;

QtGameMap::QtGameMap(int h, int w, Game* g) : GameMap(h, w), game(g) {}
void QtGameMap::add_obj(QtUIObject* obj) { objs.push_back(obj); }
void QtGameMap::clear() noexcept { QGraphicsScene::clear(); }
void QtGameMap::remove_obj(QtUIObject* obj) { objs.erase(std::remove(objs.begin(), objs.end(), obj), objs.end()); }
void QtGameMap::remove_objs() { objs.clear(); QGraphicsScene::clear(); }

void QtGameMap::refresh() noexcept {
    clear();
    
    QPixmap bg(":/images/background.png");
    if (!bg.isNull()) {
        bg = bg.scaled(200 * 32, 30 * 32);
        addPixmap(bg)->setPos(0, 0);
    }
    
    for (auto* obj : objs) {
        int w = obj->get_width() * 32;
        int h = obj->get_height() * 32;
        QPixmap pix(obj->get_sprite());
        
        if (pix.isNull()) {
            addRect(obj->get_x() * 32, obj->get_y() * 32, w, h, QPen(Qt::black), QBrush(Qt::red));
        } else {
            pix = pix.scaled(w, h); 
            auto* item = addPixmap(pix);
            item->setPos(obj->get_x() * 32, obj->get_y() * 32);
        }
    }
}
