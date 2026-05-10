#ifndef BONUS_WORD_H
#define BONUS_WORD_H

#include <QPointF>
#include <QString>

struct BonusWord {
    QString word;
    QPointF position;
    qreal speed = 100;
    bool active = true;
    QString typed_so_far;
    bool moving_left = false;
};

#endif // BONUS_WORD_H