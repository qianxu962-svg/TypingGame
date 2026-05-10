#ifndef BULLET_H
#define BULLET_H

#include <QPointF>

struct Bullet {
    QPointF pos;
    qreal speed = 1000;
    int target_enemy_index = -1;
    bool active = true;
};

#endif // BULLET_H