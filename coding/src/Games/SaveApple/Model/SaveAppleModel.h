#ifndef SAVEAPPLEMODEL_H
#define SAVEAPPLEMODEL_H

#include <QObject>
#include <QList>
#include <QSet>
#include "Apple.h"

/// Model for the Save Apple typing game
/// Manages game state, apple generation, scoring, and difficulty progression
class SaveAppleModel : public QObject
{
    Q_OBJECT

public:
    /// Constructor
    /// @param parent Parent QObject
    explicit SaveAppleModel(QObject *parent = nullptr);

    /// Gets the current list of apples
    /// @return List of Apple objects
    QList<Apple> apples() const { return apples_; }
    
    /// Gets the current score
    /// @return Number of apples successfully hit
    int score() const { return score_; }
    
    /// Gets the number of missed apples
    /// @return Number of apples that fell off screen
    int miss() const { return miss_; }
    
    /// Gets the current level
    /// @return Current game level (1-10)
    int level() const { return level_; }
    
    /// Gets the maximum allowed misses
    /// @return Maximum misses before game over
    int maxMiss() const { return max_miss_; }
    
    /// Gets the target score for the current level
    /// @return Score needed to advance to next level
    int targetScore() const { return target_score_; }
    
    /// Checks if the game is over
    /// @return True if game is over (won or lost)
    bool isGameOver() const;
    
    /// Sets the current level
    /// @param level New level (1-10)
    void setLevel(int level) { level_ = level; }

    /// Starts a new game round
    void startNewGame();
    
    /// Updates the game state for one frame
    /// @param deltaTime Time elapsed since last frame in seconds
    /// @param bottomLine Y-coordinate of the bottom boundary
    /// @param radius Radius of apples
    /// @param width Width of the game area
    void updateFrame(qreal deltaTime, qreal bottomLine, qreal radius, int width);
    
    /// Handles a key press event
    /// @param letter The character that was pressed (uppercase)
    void handleKeyPress(QChar letter);
    
    /// Applies custom game settings
    /// @param initialSpeed Initial falling speed
    /// @param maxAppleCount Maximum number of apples allowed on screen
    /// @param targetScore Score needed to win
    /// @param maxMiss Maximum allowed misses before game over
    void applySettings(int initialSpeed, int maxAppleCount, int targetScore, int maxMiss);
    
    /// Applies standard mode settings based on current level
    void applyStandardModeSettings();
    
    /// Advances to the next level
    void nextLevel();

signals:
    /// Emitted when game data changes (score, apples, etc.)
    void dataChanged();
    
    /// Emitted when the game finishes
    /// @param success True if player won, false if lost
    /// @param level Current level
    /// @param accuracy Percentage of successful hits
    void gameFinished(bool success, int level, int accuracy);
    
    /// Emitted when an apple falls off the screen
    void appleMissed();
    
    /// Emitted when an apple is successfully hit
    void appleHit();

private:
    /// Generates a new apple at a random x position
    /// @param width Width of the game area
    /// @param radius Radius of the apple
    void generateApple(int width, qreal radius);
    
    /// Checks for apples that have fallen below the boundary and removes them
    /// @param bottomLine Y-coordinate of the bottom boundary
    void checkBoundaryAndRemove(qreal bottomLine);

    QList<Apple> apples_;           ///< List of current apples in the game
    QSet<QChar> active_letters_;   ///< Set of letters currently on screen
    int score_ = 0;                ///< Current score
    int miss_ = 0;                 ///< Number of missed apples
    int level_ = 1;                ///< Current level (1-10)
    int max_miss_ = 10;            ///< Maximum allowed misses
    int target_score_ = 20;        ///< Target score to advance
    int max_apple_count_ = 5;      ///< Maximum apples on screen
    qreal base_speed_ = 2.0;       ///< Base falling speed
    int generate_interval_ = 30;   ///< Frames between apple generation
    int frame_counter_ = 0;        ///< Frame counter for generation timing

#ifdef TESTING
public:
    void addTestApple(QChar letter, qreal x, qreal y, qreal speed) {
        Apple a;
        a.letter = letter;
        a.position = QPointF(x, y);
        a.speed = speed;
        a.is_active = true;
        apples_.append(a);
        active_letters_.insert(letter);
    }
#endif
};

#endif // SAVEAPPLEMODEL_H
