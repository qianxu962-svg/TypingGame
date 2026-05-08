#ifndef APPLE_H
#define APPLE_H

#include <QPointF>

/// Represents an apple object in the Save Apple game
/// Contains position, letter, speed, and active state information
struct Apple {
    /// Position of the apple on screen
    QPointF position{};
    /// The letter displayed on the apple (A-Z)
    QChar letter{};
    /// Vertical falling speed
    qreal speed = 0.0;
    /// Whether the apple is currently active (falling)
    bool is_active = true;
};

#endif // APPLE_H
