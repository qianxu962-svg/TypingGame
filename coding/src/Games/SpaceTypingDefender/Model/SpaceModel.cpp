#include "SpaceModel.h"
#include <QRandomGenerator>
#include <QDebug>
#include <algorithm>
#include <cmath>
#include <QtMath>

static QSet<QChar> getLetterPoolForChapter(int chapter) {
    QSet<QChar> pool;
    switch (chapter) {
        case 1:
            for (char c = 'A'; c <= 'Z'; ++c) pool.insert(c);
            break;
        case 2:
            pool = {'A','S','D','F','G','H','J','K','L',';','Q','W','E','R','T','Y','U','I','O','P'};
            break;
        case 3:
            pool = {'Q','W','E','R','T','Y','U','I','O','P','A','S','D','F','G','H','J','K','L'};
            break;
        case 4:
            pool = {'Z','X','C','V','B','N','M',',','.','/','A','S','D','F','J','K','L',';'};
            break;
        default:
            for (char c = 'A'; c <= 'Z'; ++c) pool.insert(c);
            pool.insert(';'); pool.insert(','); pool.insert('.'); pool.insert('/');
            break;
    }
    return pool;
}

SpaceModel::SpaceModel(QObject *parent)
    : QObject(parent)
{
    difficulty_timer_ = new QTimer(this);
    bonus_timer_ = new QTimer(this);
    ai_word_provider_ = new AiWordProvider(this);
    
    connect(difficulty_timer_, &QTimer::timeout, this, &SpaceModel::onDifficultyTimerTimeout);
    connect(bonus_timer_, &QTimer::timeout, this, &SpaceModel::onBonusTimerTimeout);
    
    applyStandardModeSettings();
}

SpaceModel::~SpaceModel()
{
    if (difficulty_timer_) delete difficulty_timer_;
    if (bonus_timer_) delete bonus_timer_;
}

void SpaceModel::setGameState(GameState state)
{
    game_state_ = state;
    emit gameStateChanged(state);
    
    if (state == GameState::Playing) {
        difficulty_timer_->start(difficulty_interval_sec_ * 1000);
        if (bonus_mode_enabled_) {
            bonus_timer_->start(10000);
        }
    } else {
        difficulty_timer_->stop();
        bonus_timer_->stop();
    }
}

void SpaceModel::setLevel(int level)
{
    level_ = qBound(1, level, 20);
    updateLetterPool();
}

void SpaceModel::applyStandardModeSettings()
{
    current_speed_level_ = level_;
    base_speed_ = 80.0 + level_ * 15;
    spawn_interval_ = qMax(0.5, 3.0 - (level_ - 1) * 0.15);
    max_enemy_count_ = qMin(8, 3 + level_);
    target_score_ = 1200 + (level_ - 1) * 250;
    max_life_ = 18;
    life_ = max_life_;
    difficulty_interval_sec_ = 30;
    bonus_mode_enabled_ = true;
    updateLetterPool();
}

void SpaceModel::applySettings(int initialSpeed, int maxEnemyCount, int targetScore, int maxLife,
                               int difficultyInterval, bool bonusEnabled)
{
    current_speed_level_ = qBound(1, initialSpeed, 10);
    base_speed_ = 70.0 + current_speed_level_ * 10;
    max_enemy_count_ = qBound(1, maxEnemyCount, 10);
    target_score_ = targetScore;
    max_life_ = qBound(3, maxLife, 20);
    life_ = max_life_;
    difficulty_interval_sec_ = qBound(15, difficultyInterval, 120);
    bonus_mode_enabled_ = bonusEnabled;
    updateLetterPool();
}

void SpaceModel::setSpeedLevel(int level)
{
    current_speed_level_ = qBound(1, level, 10);
    base_speed_ = 70.0 + current_speed_level_ * 10;
}

void SpaceModel::setMaxEnemies(int count)
{
    max_enemy_count_ = qBound(1, count, 10);
}

void SpaceModel::setDifficultyInterval(int sec)
{
    difficulty_interval_sec_ = qBound(10, sec, 120);
}

void SpaceModel::setBonusModeEnabled(bool en)
{
    bonus_mode_enabled_ = en;
}

void SpaceModel::updateLetterPool()
{
    int chapter = (level_ - 1) / 5 + 1;
    current_letter_pool_ = getLetterPoolForChapter(chapter);
    
    if (current_letter_pool_.isEmpty()) {
        for (char c = 'A'; c <= 'Z'; ++c) current_letter_pool_.insert(c);
    }
}

void SpaceModel::startNewGame()
{
    enemies_.clear();
    bullets_.clear();
    explosions_.clear();
    bonus_word_.reset();
    
    score_ = 0;
    life_ = max_life_;
    combo_ = 0;
    total_hit_ = 0;
    total_miss_ = 0;
    total_key_press_ = 0;
    wrong_key_press_ = 0;
    hit_rate_ = 0.0;
    active_letters_.clear();
    last_spawn_time_ = 0;
    
    player_x_ = 0;
    player_moving_left_ = false;
    player_moving_right_ = false;
    
    setGameState(GameState::Initial);
    
    emit dataChanged();
    emit comboChanged(0);
}

void SpaceModel::nextLevel()
{
    level_++;
    applyStandardModeSettings();
    startNewGame();
}

void SpaceModel::updateFrame(qreal deltaTime, qreal bottomLine, int width)
{
    if (game_state_ != GameState::Playing) return;
    
    last_height_ = bottomLine;
    player_nose_y_ = bottomLine - 90 - 45;
    
    if (player_x_ == 0) {
        player_x_ = width / 2.0;
    }
    updatePlayerPosition(deltaTime, width);
    
    for (auto& enemy : enemies_) {
        if (!enemy.is_active) continue;

        enemy.trajectory_offset += deltaTime;
        qreal t = enemy.trajectory_offset;
        qreal A = enemy.trajectory_param1;
        qreal B = enemy.trajectory_param2;
        qreal phase = enemy.trajectory_phase;

        enemy.position.ry() += enemy.speed * deltaTime;
        qreal baseY = enemy.position.y();

        qreal newX = enemy.base_x;
        switch (enemy.trajectory_type) {
        case TrajectoryType::Sine:
            newX += A * qSin(B * t * 2 * M_PI);
            break;
        case TrajectoryType::Cosine:
            newX += A * qCos(B * t * 2 * M_PI);
            break;
        case TrajectoryType::DampedSine: {
            qreal damp = qExp(-0.002 * baseY);
            newX += A * damp * qSin(B * t * 2 * M_PI);
            break;
        }
        case TrajectoryType::Lissajous:
            newX += A * qSin(B * t * 2 * M_PI + phase);
            break;
        case TrajectoryType::WavyArc: {
            qreal arc = qSin(0.0015 * baseY) * 50;
            newX += A * qSin(B * t * 2 * M_PI) + arc;
            break;
        }
        case TrajectoryType::Spiral: {
            qreal radius = A + t * 4;
            newX += radius * qCos(B * t);
            break;
        }
        case TrajectoryType::Straight:
            break;
        }
        
        const qreal minX = 10.0;
        const qreal maxX = static_cast<qreal>(width) - 10.0;
        enemy.position.rx() = qBound(minX, newX, maxX);
    }
    
    updateBullets(deltaTime);
    
    if (bonus_word_ && bonus_word_->active) {
        updateBonusWord(deltaTime, width);
    }
    
    updateExplosions();
    
    checkBoundaryAndRemove(bottomLine);
    checkPlayerCollision(bottomLine);
    
    last_spawn_time_ += deltaTime;
    if (last_spawn_time_ >= spawn_interval_ && enemies_.size() < max_enemy_count_) {
        generateEnemy(width, 25.0);
        last_spawn_time_ = 0;
    }
    
    updateDynamicDifficulty();
    
    if (score_ >= target_score_) {
        setGameState(GameState::End);
        emit gameFinished(true, level_, accuracy());
        return;
    }
    
    if (life_ <= 0) {
        setGameState(GameState::End);
        emit gameFinished(false, level_, accuracy());
        return;
    }
    
    emit dataChanged();
}

void SpaceModel::updatePlayerPosition(qreal deltaTime, int width)
{
    if (player_moving_left_) {
        player_x_ -= player_speed_ * deltaTime;
    }
    if (player_moving_right_) {
        player_x_ += player_speed_ * deltaTime;
    }
    player_x_ = qBound(ship_half_width_, player_x_, width - ship_half_width_);
}

void SpaceModel::updateBullets(qreal deltaTime)
{
    for (auto& bullet : bullets_) {
        if (!bullet.active) continue;

        if (bullet.target_enemy_index < 0 || bullet.target_enemy_index >= static_cast<int>(enemies_.size())) {
            bullet.active = false;
            continue;
        }

        Enemy& target = enemies_[bullet.target_enemy_index];
        if (!target.is_active) {
            bullet.active = false;
            continue;
        }

        QPointF toTarget = target.position - bullet.pos;
        qreal dist = std::sqrt(toTarget.x() * toTarget.x() + toTarget.y() * toTarget.y());
        qreal step = bullet.speed * deltaTime;

        if (dist <= step) {
            total_hit_++;
            active_letters_.remove(target.letter);

            int basePoints = 100;
            int comboBonus = qMin(100, combo_ * 10);
            addScore(basePoints + comboBonus);

            addExplosion(target.position);
            emit enemyHit();

            int removedIndex = bullet.target_enemy_index;
            enemies_.removeAt(removedIndex);
            bullet.active = false;
            adjustBulletIndices(removedIndex);
            continue;
        }

        QPointF velocity = toTarget / dist * step;
        bullet.pos += velocity;

        if (bullet.pos.y() < -300 || bullet.pos.y() > 3000 ||
            bullet.pos.x() < -300 || bullet.pos.x() > 3000) {
            bullet.active = false;
        }
    }
    
    bullets_.erase(std::remove_if(bullets_.begin(), bullets_.end(),
                                  [](const Bullet& b) { return !b.active; }),
                   bullets_.end());
}

void SpaceModel::updateBonusWord(qreal deltaTime, int width)
{
    if (!bonus_word_ || !bonus_word_->active) return;
    
    if (bonus_word_->moving_left) {
        bonus_word_->position.rx() -= bonus_word_->speed * deltaTime;
    } else {
        bonus_word_->position.rx() += bonus_word_->speed * deltaTime;
    }
    
    if (bonus_word_->position.x() < -100 || bonus_word_->position.x() > width + 100) {
        bonus_word_->active = false;
        bonus_word_.reset();
    }
}

void SpaceModel::updateExplosions()
{
    for (auto& exp : explosions_) {
        if (exp.finished) continue;
        
        if (exp.timer.elapsed() > exp.frameDuration) {
            exp.timer.restart();
            exp.currentFrame++;
            if (exp.currentFrame >= exp.maxFrames) {
                exp.finished = true;
            }
        }
    }
    
    explosions_.erase(std::remove_if(explosions_.begin(), explosions_.end(),
                                     [](const ExplosionEffect& e) { return e.finished; }),
                      explosions_.end());
}

void SpaceModel::adjustBulletIndices(int removedIndex)
{
    for (auto& b : bullets_) {
        if (b.active && b.target_enemy_index > removedIndex) {
            b.target_enemy_index--;
        }
    }
}

void SpaceModel::checkPlayerCollision(qreal bottomLine)
{
    const qreal shipCenterY = bottomLine - 90;
    const qreal shipTop = shipCenterY - 45;
    const qreal shipBottom = shipCenterY + 45;
    const qreal shipHalfWidth = 37.5;
    
    for (int i = enemies_.size() - 1; i >= 0; --i) {
        const Enemy& enemy = enemies_[i];
        if (!enemy.is_active) continue;
        
        const qreal enemyHalfW = 26;
        const qreal enemyHalfH = 22;
        
        qreal enemyCenterY = enemy.position.y();
        qreal enemyCenterX = enemy.position.x();
        
        if (enemyCenterY + enemyHalfH >= shipTop &&
            enemyCenterY - enemyHalfH <= shipBottom &&
            std::abs(enemyCenterX - player_x_) < shipHalfWidth + enemyHalfW) {
            total_miss_++;
            active_letters_.remove(enemy.letter);
            addExplosion(enemy.position, true);
            enemies_.removeAt(i);
            adjustBulletIndices(i);
            reduceLife();
            emit enemyMissed();
        }
    }
}

void SpaceModel::handleKeyPress(QChar letter)
{
    if (game_state_ != GameState::Playing) return;
    
    letter = letter.toUpper();
    total_key_press_++;
    
    if (bonus_word_ && bonus_word_->active) {
        QString remaining = bonus_word_->word.mid(bonus_word_->typed_so_far.length());
        if (!remaining.isEmpty() && remaining[0] == letter) {
            bonus_word_->typed_so_far += letter;
            
            if (bonus_word_->typed_so_far == bonus_word_->word) {
                life_ = max_life_;
                bonus_word_->active = false;
                emit bonusWordCompleted();
                bonus_word_.reset();
                emit dataChanged();
            }
            return;
        }
    }
    
    for (int i = 0; i < enemies_.size(); ++i) {
        const Enemy& enemy = enemies_[i];
        if (!enemy.is_active) continue;
        
        if (enemy.type == EnemyType::Letter && enemy.letter == letter) {
            Bullet bullet;
            bullet.pos = QPointF(player_x_, player_nose_y_);
            bullet.target_enemy_index = i;
            bullets_.append(bullet);
            return;
        }
    }
    
    wrong_key_press_++;
    score_ = qMax(0, score_ - 400);
    resetCombo();
    emit dataChanged();
}

void SpaceModel::setPlayerMovingLeft(bool enable)
{
    player_moving_left_ = enable;
}

void SpaceModel::setPlayerMovingRight(bool enable)
{
    player_moving_right_ = enable;
}

void SpaceModel::addScore(int points)
{
    score_ += points;
    combo_++;
    emit comboChanged(combo_);
    emit scoreAdded(points);
}

void SpaceModel::resetCombo()
{
    combo_ = 0;
    emit comboChanged(0);
}

void SpaceModel::reduceLife()
{
    life_--;
    emit lifeLost();
    resetCombo();
}

void SpaceModel::addExplosion(const QPointF& pos, bool large)
{
    ExplosionEffect exp;
    exp.position = pos;
    exp.timer.start();
    if (large) {
        exp.frameDuration = 25;
        exp.maxFrames = 15;
    } else {
        exp.frameDuration = 30;
        exp.maxFrames = 12;
    }
    explosions_.append(exp);
}

void SpaceModel::spawnBonusWord()
{
    if (bonus_word_ && bonus_word_->active) return;
    
    QString word = generateBonusWord();
    if (word.isEmpty()) return;
    
    bonus_word_ = std::make_unique<BonusWord>();
    bonus_word_->word = word.toUpper();
    bonus_word_->moving_left = QRandomGenerator::global()->bounded(2) == 0;
    
    int width = 1024;
    if (bonus_word_->moving_left) {
        bonus_word_->position = QPointF(width + 50, 150 + QRandomGenerator::global()->bounded(100));
    } else {
        bonus_word_->position = QPointF(-50, 150 + QRandomGenerator::global()->bounded(100));
    }
    
    bonus_word_->active = true;
    bonus_word_->typed_so_far = "";
    
    emit bonusWordActivated();
    emit dataChanged();
}

void SpaceModel::generateEnemy(int width, qreal radius)
{
    if (current_letter_pool_.isEmpty()) return;
    
    QList<QChar> available;
    for (QChar c : current_letter_pool_) {
        if (!active_letters_.contains(c)) {
            available.append(c);
        }
    }
    
    if (available.isEmpty()) {
        return;
    }
    
    bool isWordEnemy = false; // 永远为 false，强制只生成字母敌人
    // if (level_ >= 3 && QRandomGenerator::global()->bounded(100) < 10) {
    //     isWordEnemy = true;
    // }
    
    qreal x = radius + QRandomGenerator::global()->bounded(width - 2 * radius);
    qreal y = -radius;
    qreal speed = base_speed_ + QRandomGenerator::global()->bounded(10) - 5;
    speed = qMax(60.0, speed);
    
    const qreal maxAmplitude = (width - 40) / 2.0;
    
    int r = QRandomGenerator::global()->bounded(100);
    TrajectoryType trajType;
    if (r < 20) {
        trajType = TrajectoryType::Straight;
    } else {
        TrajectoryType types[] = {TrajectoryType::Sine, TrajectoryType::Cosine,
                                  TrajectoryType::DampedSine, TrajectoryType::Lissajous,
                                  TrajectoryType::WavyArc, TrajectoryType::Spiral};
        trajType = types[QRandomGenerator::global()->bounded(6)];
    }
    
    qreal param1 = 0, param2 = 0, phase = 0;
    switch (trajType) {
    case TrajectoryType::Sine:
    case TrajectoryType::Cosine:
        param1 = 20 + QRandomGenerator::global()->bounded(60);
        param2 = 0.3 + QRandomGenerator::global()->bounded(0.7);
        break;
    case TrajectoryType::DampedSine:
        param1 = 30 + QRandomGenerator::global()->bounded(70);
        param2 = 0.4 + QRandomGenerator::global()->bounded(0.8);
        break;
    case TrajectoryType::Lissajous:
        param1 = 25 + QRandomGenerator::global()->bounded(55);
        param2 = 0.3 + QRandomGenerator::global()->bounded(0.7);
        phase = QRandomGenerator::global()->bounded(100) / 100.0 * 2 * M_PI;
        break;
    case TrajectoryType::WavyArc:
        param1 = 30 + QRandomGenerator::global()->bounded(50);
        param2 = 0.3 + QRandomGenerator::global()->bounded(0.6);
        break;
    case TrajectoryType::Spiral:
        param1 = 10 + QRandomGenerator::global()->bounded(30);
        param2 = 0.4 + QRandomGenerator::global()->bounded(0.8);
        break;
    case TrajectoryType::Straight:
        param1 = 0;
        break;
    }
    
    param1 = qMin(param1, maxAmplitude);
    
    Enemy enemy;
    if (isWordEnemy) {
        QString word = generateRandomWordFromPool();
        if (!word.isEmpty()) {
            enemy = Enemy::makeWord(word, x, y, speed);
        } else {
            QChar letter = available[QRandomGenerator::global()->bounded(available.size())];
            enemy = Enemy::makeLetter(letter, x, y, speed);
            active_letters_.insert(letter);
        }
    } else {
        QChar letter = available[QRandomGenerator::global()->bounded(available.size())];
        enemy = Enemy::makeLetter(letter, x, y, speed);
        active_letters_.insert(letter);
    }
    
    enemy.trajectory_type = trajType;
    enemy.trajectory_param1 = param1;
    enemy.trajectory_param2 = param2;
    enemy.trajectory_phase = phase;
    enemy.trajectory_offset = 0;
    enemy.base_x = x;
    enemies_.append(enemy);
}

void SpaceModel::checkBoundaryAndRemove(qreal bottomLine)
{
    for (int i = enemies_.size() - 1; i >= 0; --i) {
        if (enemies_[i].is_active && enemies_[i].position.y() >= bottomLine) {
            total_miss_++;
            active_letters_.remove(enemies_[i].letter);
            
            for (auto& bullet : bullets_) {
                if (bullet.target_enemy_index == i) {
                    bullet.active = false;
                }
            }
            
            enemies_.removeAt(i);
            adjustBulletIndices(i);
            reduceLife();
            emit enemyMissed();
        }
    }
}

void SpaceModel::updateDynamicDifficulty()
{
    return;
}

void SpaceModel::onDifficultyTimerTimeout()
{
    return;
}

void SpaceModel::onBonusTimerTimeout()
{
    if (bonus_mode_enabled_) {
        spawnBonusWord();
    }
}

int SpaceModel::accuracy() const
{
    int total = total_hit_ + total_miss_;
    if (total == 0) return 100;
    return (total_hit_ * 100) / total;
}

QStringList SpaceModel::getWordPoolForLevel() const
{
    QStringList words;
    QList<QChar> letters = current_letter_pool_.values();
    
    QList<QString> commonWords = {
        "AS", "SA", "AD", "FA", "SAD", "DAD", "FAD", "LAD", "HAD",
        "HAS", "HIS", "HER", "MAN", "CAN", "AND", "THE", "FOR",
        "YOU", "ARE", "WAS", "HIM", "SHE", "WAR", "STAR", "SHIP"
    };
    
    for (const QString& word : commonWords) {
        bool allInPool = true;
        for (QChar ch : word) {
            if (!current_letter_pool_.contains(ch.toUpper())) {
                allInPool = false;
                break;
            }
        }
        if (allInPool && word.length() <= 5) {
            words.append(word.toUpper());
        }
    }
    
    return words;
}

QString SpaceModel::generateRandomWordFromPool(int maxLen) const
{
    QStringList pool = getWordPoolForLevel();
    if (pool.isEmpty()) return QString();
    
    int idx = QRandomGenerator::global()->bounded(pool.size());
    return pool[idx];
}

QString SpaceModel::generateBonusWord()
{
    if (ai_words_enabled_ && ai_word_provider_) {
        QString aiWord = ai_word_provider_->getWord();
        if (!aiWord.isEmpty()) {
            qDebug() << "[SpaceModel] Using AI bonus word:" << aiWord;
            return aiWord;
        } else {
            qDebug() << "[SpaceModel] AI word empty, falling back to local list";
        }
    }
    
    QStringList bonusWords = {
        "APPLE", "BANANA", "CHERRY", "DATE", "ELDERBERRY",
        "FIG", "GRAPE", "HONEYDEW", "KIWI", "LEMON",
        "MANGO", "NECTARINE", "ORANGE", "PEACH", "QUINCE",
        "RASPBERRY", "STRAWBERRY", "TANGERINE", "WATERMELON", "YOGURT"
    };
    
    int idx = QRandomGenerator::global()->bounded(bonusWords.size());
    return bonusWords[idx];
}

void SpaceModel::setAIWordEnabled(bool enabled) {
    ai_words_enabled_ = enabled;
    if (ai_word_provider_)
        ai_word_provider_->setEnabled(enabled);
}

bool SpaceModel::isAIWordEnabled() const {
    return ai_words_enabled_;
}