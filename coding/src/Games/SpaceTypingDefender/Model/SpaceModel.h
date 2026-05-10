#ifndef SPACE_MODEL_H
#define SPACE_MODEL_H

#include <QObject>
#include <QList>
#include <QSet>
#include <QTimer>
#include <memory>
#include "Enemy.h"
#include "Bullet.h"
#include "ExplosionEffect.h"
#include "BonusWord.h"
#include "GameState.h"
#include "AiWordProvider.h"

class SpaceModel : public QObject
{
    Q_OBJECT

public:
    explicit SpaceModel(QObject *parent = nullptr);
    ~SpaceModel();

    QList<Enemy> enemies() const { return enemies_; }
    QList<Bullet> bullets() const { return bullets_; }
    QList<ExplosionEffect> explosions() const { return explosions_; }
    const BonusWord* bonusWord() const { return bonus_word_.get(); }
    
    int score() const { return score_; }
    int life() const { return life_; }
    int combo() const { return combo_; }
    int level() const { return level_; }
    int targetScore() const { return target_score_; }
    int maxLife() const { return max_life_; }
    int totalHit() const { return total_hit_; }
    int totalMiss() const { return total_miss_; }
    int totalKeyPress() const { return total_key_press_; }
    int accuracy() const;
    
    GameState gameState() const { return game_state_; }
    qreal playerX() const { return player_x_; }
    bool isBonusActive() const { return bonus_word_ && bonus_word_->active; }
    
    qreal spawnInterval() const { return spawn_interval_; }
    int maxEnemyCount() const { return max_enemy_count_; }
    int speedLevel() const { return current_speed_level_; }
    int difficultyInterval() const { return difficulty_interval_sec_; }
    bool bonusModeEnabled() const { return bonus_mode_enabled_; }
    
    void setLevel(int level);
    void applyStandardModeSettings();
    void applySettings(int initialSpeed, int maxEnemyCount, int targetScore, int maxLife, 
                       int difficultyInterval, bool bonusEnabled);
    
    void setSpeedLevel(int level);
    void setMaxEnemies(int count);
    void setDifficultyInterval(int sec);
    void setBonusModeEnabled(bool en);
    void setAIWordEnabled(bool enabled);
    bool isAIWordEnabled() const;
    
    void startNewGame();
    void nextLevel();
    void updateFrame(qreal deltaTime, qreal bottomLine, int width);
    void handleKeyPress(QChar letter);
    
    void setPlayerMovingLeft(bool enable);
    void setPlayerMovingRight(bool enable);
    
    void setGameState(GameState state);
    QSet<QChar> getCurrentLetterPool() const { return current_letter_pool_; }
    qreal getPlayerX() const { return player_x_; }

signals:
    void dataChanged();
    void gameFinished(bool success, int level, int accuracy);
    void enemyHit();
    void enemyMissed();
    void lifeLost();
    void comboChanged(int combo);
    void scoreAdded(int points);
    void gameStateChanged(GameState newState);
    void bonusWordActivated();
    void bonusWordCompleted();

private:
    void generateEnemy(int width, qreal radius);
    void checkBoundaryAndRemove(qreal bottomLine);
    void updateDynamicDifficulty();
    void updateLetterPool();
    void updatePlayerPosition(qreal deltaTime, int width);
    void updateBullets(qreal deltaTime);
    void updateBonusWord(qreal deltaTime, int width);
    void updateExplosions();
    void checkPlayerCollision(qreal bottomLine);
    
    QStringList getWordPoolForLevel() const;
    QString generateRandomWordFromPool(int maxLen = 5) const;
    QString generateBonusWord();
    
    void addScore(int basePoints);
    void resetCombo();
    void reduceLife();
    void addExplosion(const QPointF& pos, bool large = false);
    void spawnBonusWord();
    void adjustBulletIndices(int removedIndex);
    
    void onDifficultyTimerTimeout();
    void onBonusTimerTimeout();
    
    GameState game_state_ = GameState::Initial;
    
    qreal player_x_ = 0;
    qreal player_speed_ = 400;
    bool player_moving_left_ = false;
    bool player_moving_right_ = false;
    const qreal ship_half_width_ = 25;
    
    QList<Enemy> enemies_;
    QList<Bullet> bullets_;
    QList<ExplosionEffect> explosions_;
    std::unique_ptr<BonusWord> bonus_word_;
    AiWordProvider* ai_word_provider_ = nullptr;
    bool ai_words_enabled_ = false;
    
    qreal last_height_ = 768;
    qreal player_nose_y_ = 0;
    
    int score_ = 0;
    int life_ = 18;
    int max_life_ = 18;
    int combo_ = 0;
    int level_ = 1;
    int target_score_ = 100;
    
    int total_hit_ = 0;
    int total_miss_ = 0;
    int total_key_press_ = 0;
    int wrong_key_press_ = 0;
    
    qreal base_speed_ = 150.0;
    qreal spawn_interval_ = 1.2;
    int max_enemy_count_ = 5;
    int current_speed_level_ = 1;
    int difficulty_interval_sec_ = 30;
    bool bonus_mode_enabled_ = true;
    
    qreal hit_rate_ = 0.0;
    QSet<QChar> current_letter_pool_;
    QSet<QChar> active_letters_;
    
    qreal last_spawn_time_ = 0;
    
    QTimer* difficulty_timer_ = nullptr;
    QTimer* bonus_timer_ = nullptr;
    
#ifdef TESTING
public:
    void addTestEnemy(QChar letter, qreal x, qreal y, qreal speed) {
        enemies_.append(Enemy::makeLetter(letter, x, y, speed));
    }
#endif
};

#endif // SPACE_MODEL_H