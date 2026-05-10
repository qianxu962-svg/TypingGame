#ifndef EXPLOSION_EFFECT_H
#define EXPLOSION_EFFECT_H

#include <QPointF>
#include <QElapsedTimer>
#include <QPixmap>
#include <QList>

struct ExplosionEffect {
    QPointF position;
    int currentFrame = 0;
    int maxFrames = 12;
    int frameDuration = 30;
    QElapsedTimer timer;
    bool finished = false;
    
    static QList<QPixmap> frames;
    static void loadFrames();
};

#endif // EXPLOSION_EFFECT_H