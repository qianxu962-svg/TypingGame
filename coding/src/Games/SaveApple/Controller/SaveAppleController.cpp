#include "SaveAppleController.h"
#include "Common/ResourceManager.h"
#include "Games/SaveApple/SettingsDialog.h"
#include "Games/SaveApple/LevelResultDialog.h"
#include <QSettings>
#include <QElapsedTimer>

/// Constructor
/// @param model The game model
/// @param view The game view
/// @param parent Parent QObject
SaveAppleController::SaveAppleController(SaveAppleModel *model, SaveAppleView *view, QObject *parent)
    : QObject(parent), model_(model), view_(view), sound_enabled_(true)
{
    game_timer_ = new QTimer(this);
    game_timer_->setTimerType(Qt::PreciseTimer);
    connect(game_timer_, &QTimer::timeout, this, &SaveAppleController::onGameLoop);

    connect(view_, &SaveAppleView::startRequested, this, &SaveAppleController::onStartGame);
    connect(view_, &SaveAppleView::pauseRequested, this, &SaveAppleController::onPauseGame);
    connect(view_, &SaveAppleView::stopRequested, this, &SaveAppleController::onStopGame);
    connect(view_, &SaveAppleView::settingsRequested, this, &SaveAppleController::onOpenSettings);
    connect(view_, &SaveAppleView::keyPressed, this, &SaveAppleController::onKeyPressed);
    connect(view_, &SaveAppleView::backToMain, this, &SaveAppleController::onStopGame);

    connect(model_, &SaveAppleModel::dataChanged, view_, QOverload<>::of(&QWidget::update));
    connect(model_, &SaveAppleModel::appleHit, this, [this]() {
        if (sound_enabled_) {
            ResourceManager::hitSound()->play();
        }
    });
    connect(model_, &SaveAppleModel::appleMissed, this, [this]() {
        if (sound_enabled_) {
            ResourceManager::missSound()->play();
        }
    });
    connect(model_, &SaveAppleModel::gameFinished, this, [this](bool success, int level, int accuracy) {
        game_timer_->stop();
        game_started_ = false;
        
        if (success) {
            if (sound_enabled_) {
                ResourceManager::successSound()->play();
            }
        } else {
            if (sound_enabled_) {
                ResourceManager::failureSound()->play();
            }
        }

        LevelResult result = success ? LevelResult::Success : LevelResult::Failure;
        LevelResultDialog dialog(result, level, accuracy, view_);
        connect(&dialog, &LevelResultDialog::continueGame, this, &SaveAppleController::onContinueGame);
        connect(&dialog, &LevelResultDialog::nextLevel, this, &SaveAppleController::onNextLevel);
        connect(&dialog, &LevelResultDialog::endGame, this, &SaveAppleController::onEndGame);
        dialog.exec();
    });

    QSettings settings("MyCompany", "TypingGame");
    sound_enabled_ = settings.value("soundEnabled", true).toBool();
}

/// Handles start game request
void SaveAppleController::onStartGame()
{
    if (game_started_) {
        frame_timer_.restart();
        game_timer_->start(16);
        return;
    }

    if (game_mode_ == 0) {
        model_->setLevel(1);
        model_->applyStandardModeSettings();
    }
    model_->startNewGame();
    frame_timer_.restart();
    game_timer_->start(16);
    game_started_ = true;
}

/// Handles pause game request
void SaveAppleController::onPauseGame()
{
    if (game_timer_->isActive()) {
        game_timer_->stop();
    } else {
        frame_timer_.restart();
        game_timer_->start(16);
    }
}

/// Handles stop game request
void SaveAppleController::onStopGame()
{
    game_timer_->stop();
    game_started_ = false;
    view_->close();
}

/// Handles open settings request
void SaveAppleController::onOpenSettings()
{
    const bool was_active = game_timer_->isActive();
    game_timer_->stop();   // 暂停游戏，避免后台状态变化

    SettingsDialog dialog(view_);
    dialog.setInitialSpeed(static_cast<int>(2.0 * 2));
    dialog.setMaxAppleCount(5);
    dialog.setTargetScore(20);
    dialog.setMaxMiss(10);
    dialog.setSoundEnabled(sound_enabled_);
    dialog.setBackgroundMusic("none");
    dialog.setGameMode(0);

    if (dialog.exec() == QDialog::Accepted) {
        int gameMode = dialog.getGameMode();
        game_mode_ = gameMode;                    // Record mode
        view_->setGameMode(gameMode);            // Sync to View

        if (gameMode == 0) {                      // Standard Mode
            model_->setLevel(1);                 // Force reset to Level 1
            model_->applyStandardModeSettings();
        } else {                                  // Custom Mode
            model_->applySettings(
                dialog.getInitialSpeed(),
                dialog.getMaxAppleCount(),
                dialog.getTargetScore(),
                dialog.getMaxMiss()
            );
        }

        sound_enabled_ = dialog.getSoundEnabled();
        QSettings settings("MyCompany", "TypingGame");
        settings.setValue("soundEnabled", sound_enabled_);
    }

    if (was_active) {
        frame_timer_.restart();
        game_timer_->start(16);
    }
}

/// Handles key press event
/// @param letter The character that was pressed
void SaveAppleController::onKeyPressed(QChar letter)
{
    model_->handleKeyPress(letter);
}

/// Main game loop
void SaveAppleController::onGameLoop()
{
    qreal deltaTime = frame_timer_.elapsed() / 1000.0;
    frame_timer_.restart();
    
    // Clamp deltaTime to prevent large jumps (e.g., when game is paused)
    deltaTime = std::min(deltaTime, 0.1);
    
    qreal bottomLine = view_->height() * 0.7;
    qreal radius = 20.0 * (static_cast<qreal>(view_->width()) / 1024.0);
    model_->updateFrame(deltaTime, bottomLine, radius, view_->width());
}

/// Handles continue game request (after level completion)
void SaveAppleController::onContinueGame()
{
    model_->startNewGame();
    frame_timer_.restart();
    game_timer_->start(16);
}

/// Handles next level request
void SaveAppleController::onNextLevel()
{
    model_->nextLevel();
    frame_timer_.restart();
    game_timer_->start(16);
}

/// Handles end game request
void SaveAppleController::onEndGame()
{
    onStopGame();
}
