#ifndef SPACE_ENEMY_H
#define SPACE_ENEMY_H

#include <QPointF>
#include <QString>
#include <QChar>

enum class EnemyType {
    Letter,
    Word
};

enum class TrajectoryType {
    Sine,
    Cosine,
    DampedSine,
    Lissajous,
    WavyArc,
    Spiral,
    Straight
};

struct Enemy {
    EnemyType type;
    QPointF position;
    qreal speed;
    bool is_active;
    
    QChar letter;
    
    QString word;
    int current_match_idx;
    
    TrajectoryType trajectory_type = TrajectoryType::Sine;
    qreal trajectory_param1 = 0;
    qreal trajectory_param2 = 0;
    qreal trajectory_phase = 0;
    qreal trajectory_offset = 0;
    qreal base_x = 0;
    
    Enemy() : type(EnemyType::Letter), speed(0), is_active(true), current_match_idx(0) {}
    
    static Enemy makeLetter(QChar ch, qreal x, qreal y, qreal spd) {
        Enemy e;
        e.type = EnemyType::Letter;
        e.position = QPointF(x, y);
        e.speed = spd;
        e.letter = ch.toUpper();
        e.is_active = true;
        return e;
    }
    
    static Enemy makeWord(const QString& word, qreal x, qreal y, qreal spd) {
        Enemy e;
        e.type = EnemyType::Word;
        e.position = QPointF(x, y);
        e.speed = spd;
        e.word = word.toUpper();
        e.current_match_idx = 0;
        e.is_active = true;
        return e;
    }
    
    QString getDisplayText() const {
        if (type == EnemyType::Letter) {
            return QString(letter);
        } else {
            return word;
        }
    }
    
    QString getRemainingText() const {
        if (type == EnemyType::Word) {
            return word.mid(current_match_idx);
        }
        return QString(letter);
    }
    
    bool isFullyMatched() const {
        if (type == EnemyType::Word) {
            return current_match_idx >= word.length();
        }
        return false;
    }
    
    bool processKeyPress(QChar key) {
        key = key.toUpper();
        if (type == EnemyType::Letter) {
            if (letter == key) {
                return true;
            }
            return false;
        } else {
            if (current_match_idx < word.length() && 
                word[current_match_idx] == key) {
                current_match_idx++;
                return current_match_idx >= word.length();
            }
            return false;
        }
    }
    
    qreal getMatchProgress() const {
        if (type == EnemyType::Word && word.length() > 0) {
            return static_cast<qreal>(current_match_idx) / word.length();
        }
        return 1.0;
    }
};

#endif // SPACE_ENEMY_H