#include "SaveAppleModel.h"
#include <QRandomGenerator>

/// Constructor: Initializes the model with standard mode settings
/// @param parent Parent QObject
SaveAppleModel::SaveAppleModel(QObject *parent)
    : QObject(parent)
{
    applyStandardModeSettings();   // Ensure default parameters are for Level 1
}

/// Starts a new game round
/// Resets score, miss count, apples, and active letters
void SaveAppleModel::startNewGame()
{
    score_ = 0;
    miss_ = 0;
    apples_.clear();
    active_letters_.clear();
    frame_counter_ = generate_interval_ - 1;
    emit dataChanged();
}

/// Updates the game state for one frame
/// @param deltaTime Time elapsed since last frame in seconds
/// @param bottomLine Y-coordinate of the bottom boundary
/// @param radius Radius of apples
/// @param width Width of the game area
void SaveAppleModel::updateFrame(qreal deltaTime, qreal bottomLine, qreal radius, int width)
{
    frame_counter_++;
    
    // Generate new apple at intervals
    if (frame_counter_ % generate_interval_ == 0) {
        generateApple(width, radius);
    }

    // Move active apples down
    for (auto& apple : apples_) {
        if (apple.is_active) {
            apple.position.ry() += apple.speed * 70.0 * deltaTime;
        }
    }

    // Check for apples that have fallen below the boundary
    checkBoundaryAndRemove(bottomLine);

    // Check for game completion (win condition)
    if (score_ >= target_score_) {
        int totalAttempts = score_ + miss_;
        int accuracy = totalAttempts > 0 ? (score_ * 100) / totalAttempts : 0;
        emit gameFinished(true, level_, accuracy);
        return;  // Prevent checking lose condition
    }

    // Check for game over (lose condition)
    if (miss_ >= max_miss_) {
        int totalAttempts = score_ + miss_;
        int accuracy = totalAttempts > 0 ? (score_ * 100) / totalAttempts : 0;
        emit gameFinished(false, level_, accuracy);
    }

    emit dataChanged();
}

/// Handles a key press event
/// @param letter The character that was pressed (uppercase)
void SaveAppleModel::handleKeyPress(QChar letter)
{
    if (!active_letters_.contains(letter))
        return;

    // Find and remove the matching apple
    for (int i = static_cast<int>(apples_.size()) - 1; i >= 0; --i) {
        if (apples_[i].is_active && apples_[i].letter == letter) {
            score_++;
            active_letters_.remove(letter);
            apples_.removeAt(i);
            emit appleHit();
            emit dataChanged();
            return;
        }
    }
}

/// Applies custom game settings
/// @param initialSpeed Initial falling speed
/// @param maxAppleCount Maximum number of apples allowed on screen
/// @param targetScore Score needed to win
/// @param maxMiss Maximum allowed misses before game over
void SaveAppleModel::applySettings(int initialSpeed, int maxAppleCount, int targetScore, int maxMiss)
{
    base_speed_ = initialSpeed / 4.5;
    max_apple_count_ = maxAppleCount;
    target_score_ = targetScore;
    max_miss_ = maxMiss;
    generate_interval_ = 30;
}

/// Applies standard mode settings based on current level
/// Difficulty increases linearly from Level 1 to Level 10
void SaveAppleModel::applyStandardModeSettings()
{
    if (level_ > 10) level_ = 10;

    base_speed_ = 0.40 + (level_ - 1) * 0.08;
    generate_interval_ = std::max(50, 120 - (level_ - 1) * 7);
    max_apple_count_ = std::min(5, 2 + (level_ - 1) / 2);
    target_score_ = 10 + (level_ - 1) * 5;
    max_miss_ = std::max(6, static_cast<int>(12 - (level_ - 1) * 0.6));
}

/// Advances to the next level
/// Increases level and applies new difficulty settings
void SaveAppleModel::nextLevel()
{
    level_++;
    applyStandardModeSettings();
    startNewGame();
}

/// Checks if the game is over
/// @return True if game is over (either won or lost)
bool SaveAppleModel::isGameOver() const
{
    return miss_ >= max_miss_ || score_ >= target_score_;
}

/// Generates a new apple at a random x position
/// @param width Width of the game area
/// @param radius Radius of the apple
void SaveAppleModel::generateApple(int width, qreal radius)
{
    // Check if maximum apple count has been reached
    if (static_cast<int>(apples_.size()) >= max_apple_count_)
        return;

    // Find available letters (not currently active)
    QList<QChar> available;
    for (char c = 'A'; c <= 'Z'; ++c) {
        if (!active_letters_.contains(c))
            available.append(c);
    }
    if (available.isEmpty()) return;

    // Select random letter
    QChar letter = available[QRandomGenerator::global()->bounded(available.size())];

    // Create apple with initial properties
    Apple apple;
    apple.letter = letter;
    apple.speed = base_speed_;
    apple.is_active = true;

    // Set random x position within game area
    apple.position = QPointF(
        radius + QRandomGenerator::global()->bounded(width - 2 * radius),
        -radius
    );

    apples_.append(apple);
    active_letters_.insert(letter);
}

/// Checks for apples that have fallen below the boundary and removes them
/// @param bottomLine Y-coordinate of the bottom boundary
void SaveAppleModel::checkBoundaryAndRemove(qreal bottomLine)
{
    for (int i = static_cast<int>(apples_.size()) - 1; i >= 0; --i) {
        if (apples_[i].is_active && apples_[i].position.y() >= bottomLine) {
            miss_++;
            active_letters_.remove(apples_[i].letter);
            apples_.removeAt(i);
            emit appleMissed();
        }
    }
}
