#include "SpaceController.h"
#include "Common/ResourceManager.h"
#include <QSettings>
#include <QDebug>
#include <QMessageBox>

SpaceController::SpaceController(SpaceModel* model, SpaceView* view, QObject* parent)
    : QObject(parent), model_(model), view_(view)
{
    game_timer_ = new QTimer(this);
    game_timer_->setTimerType(Qt::PreciseTimer);
    connect(game_timer_, &QTimer::timeout, this, &SpaceController::onGameLoop);
    
    connect(view_, &SpaceView::startRequested, this, &SpaceController::onStartGame);
    connect(view_, &SpaceView::pauseRequested, this, &SpaceController::onPauseGame);
    connect(view_, &SpaceView::stopRequested, this, &SpaceController::onStopGame);
    connect(view_, &SpaceView::settingsRequested, this, &SpaceController::onOpenSettings);
    connect(view_, &SpaceView::keyPressed, this, &SpaceController::onKeyPressed);
    connect(view_, &SpaceView::backToMain, this, &SpaceController::onStopGame);
    connect(view_, &SpaceView::playerMovingLeft, model_, &SpaceModel::setPlayerMovingLeft);
    connect(view_, &SpaceView::playerMovingRight, model_, &SpaceModel::setPlayerMovingRight);
    
    connect(model_, &SpaceModel::dataChanged, view_, QOverload<>::of(&QWidget::update));
    connect(model_, &SpaceModel::enemyHit, this, [this]() {
        if (sound_enabled_ && ResourceManager::hitSound()) {
            ResourceManager::hitSound()->play();
        }
    });
    connect(model_, &SpaceModel::enemyMissed, this, [this]() {
        if (sound_enabled_ && ResourceManager::missSound()) {
            ResourceManager::missSound()->play();
        }
    });
    connect(model_, &SpaceModel::lifeLost, this, [this]() {
        if (sound_enabled_ && ResourceManager::failureSound()) {
            ResourceManager::failureSound()->play();
        }
    });
    connect(model_, &SpaceModel::gameFinished, this, [this](bool success, int level, int accuracy) {
        game_timer_->stop();
        
        if (sound_enabled_) {
            if (success) {
                ResourceManager::successSound()->play();
            } else {
                ResourceManager::failureSound()->play();
            }
        }
        
        QMessageBox msgBox(view_);
        if (success) {
            msgBox.setWindowTitle("Level Complete!");
            msgBox.setText(QString("Congratulations!\nLevel %1 Complete!\nAccuracy: %2%").arg(level).arg(accuracy));
            msgBox.setIcon(QMessageBox::Information);
            
            QPushButton* nextBtn = msgBox.addButton("Next Level", QMessageBox::AcceptRole);
            QPushButton* exitBtn = msgBox.addButton("Exit", QMessageBox::RejectRole);
            msgBox.setDefaultButton(nextBtn);
            
            msgBox.exec();
            
            if (msgBox.clickedButton() == nextBtn) {
                onNextLevel();
            } else {
                onEndGame();
            }
        } else {
            msgBox.setWindowTitle("Game Over");
            msgBox.setText(QString("You lost at Level %1!\nAccuracy: %2%").arg(level).arg(accuracy));
            msgBox.setIcon(QMessageBox::Critical);
            msgBox.setStandardButtons(QMessageBox::Retry | QMessageBox::Close);
            
            int ret = msgBox.exec();
            if (ret == QMessageBox::Retry) {
                onContinueGame();
            } else {
                onEndGame();
            }
        }
    });
    
    QSettings settings("MyCompany", "TypingGame");
    sound_enabled_ = settings.value("soundEnabled", true).toBool();
}

void SpaceController::onStartGame()
{
    if (model_->gameState() == GameState::Playing || model_->gameState() == GameState::Paused) {
        if (model_->gameState() == GameState::Paused) {
            model_->setGameState(GameState::Playing);
            is_paused_ = false;
            frame_timer_.restart();
            game_timer_->start(16);
        }
        view_->setFocus();
        return;
    }

    if (game_mode_ == 0) {
        model_->setLevel(1);
        model_->applyStandardModeSettings();
    }
    model_->startNewGame();
    model_->setGameState(GameState::Playing);
    is_paused_ = false;
    frame_timer_.restart();
    game_timer_->start(16);

    view_->setFocus();
}

void SpaceController::onPauseGame()
{
    if (model_->gameState() == GameState::Playing) {
        model_->setGameState(GameState::Paused);
        game_timer_->stop();
        is_paused_ = true;
    } else if (model_->gameState() == GameState::Paused) {
        model_->setGameState(GameState::Playing);
        frame_timer_.restart();
        game_timer_->start(16);
        is_paused_ = false;
    }
}

void SpaceController::onStopGame()
{
    game_timer_->stop();
    model_->setGameState(GameState::End);
    view_->close();
}

void SpaceController::onOpenSettings()
{
    bool was_active = game_timer_->isActive();
    game_timer_->stop();
    
    SpaceSettingsDialog dialog(view_);
    dialog.setInitialSpeed(model_->speedLevel());
    dialog.setMaxEnemyCount(model_->maxEnemyCount());
    dialog.setTargetScore(100);
    dialog.setMaxLife(18);
    dialog.setDifficultyInterval(model_->difficultyInterval());
    dialog.setBonusEnabled(model_->bonusModeEnabled());
    dialog.setSoundEnabled(sound_enabled_);
    dialog.setAIWordEnabled(model_->isAIWordEnabled());
    dialog.setGameMode(game_mode_);
    dialog.setLevel(model_->level());
    
    if (dialog.exec() == QDialog::Accepted) {
        game_mode_ = dialog.getGameMode();
        view_->setGameMode(game_mode_);
        
        if (game_mode_ == 0) {
            model_->setLevel(dialog.getLevel());
            model_->applyStandardModeSettings();
        } else {
            model_->applySettings(
                dialog.getInitialSpeed(),
                dialog.getMaxEnemyCount(),
                dialog.getTargetScore(),
                dialog.getMaxLife(),
                dialog.getDifficultyInterval(),
                dialog.getBonusEnabled()
            );
        }
        
        sound_enabled_ = dialog.getSoundEnabled();
        model_->setAIWordEnabled(dialog.getAIWordEnabled());
        QSettings settings("MyCompany", "TypingGame");
        settings.setValue("soundEnabled", sound_enabled_);
    }
    
    if (was_active) {
        model_->setGameState(GameState::Playing);
        frame_timer_.restart();
        game_timer_->start(16);
    }
}

void SpaceController::onKeyPressed(QChar letter)
{
    model_->handleKeyPress(letter);
}

void SpaceController::onGameLoop()
{
    qreal deltaTime = frame_timer_.elapsed() / 1000.0;
    frame_timer_.restart();
    deltaTime = std::min(deltaTime, 0.033);
    
    qreal bottomLine = view_->height();
    model_->updateFrame(deltaTime, bottomLine, view_->width());
}

void SpaceController::onContinueGame()
{
    model_->startNewGame();
    model_->setGameState(GameState::Playing);
    is_paused_ = false;
    frame_timer_.restart();
    game_timer_->start(16);
    
    view_->setFocus();
}

void SpaceController::onNextLevel()
{
    model_->nextLevel();
    model_->setGameState(GameState::Playing);
    is_paused_ = false;
    frame_timer_.restart();
    game_timer_->start(16);
    
    view_->setFocus();
}

void SpaceController::onEndGame()
{
    onStopGame();
}