#ifndef SAVEAPPLECONTROLLER_H
#define SAVEAPPLECONTROLLER_H

#include <QObject>
#include <QElapsedTimer>
#include "Games/SaveApple/Model/SaveAppleModel.h"
#include "Games/SaveApple/View/SaveAppleView.h"
#include "Games/SaveApple/SettingsDialog.h"
#include "Games/SaveApple/LevelResultDialog.h"
#include <QTimer>

/// Controller for the Save Apple game
/// Handles user interactions, game loop, and coordinates between Model and View
class SaveAppleController : public QObject
{
    Q_OBJECT

public:
    /// Constructor
    /// @param model The game model
    /// @param view The game view
    /// @param parent Parent QObject
    explicit SaveAppleController(SaveAppleModel *model, SaveAppleView *view, QObject *parent = nullptr);

public slots:
    /// Handles start game request
    void onStartGame();
    
    /// Handles pause game request
    void onPauseGame();
    
    /// Handles stop game request
    void onStopGame();
    
    /// Handles open settings request
    void onOpenSettings();
    
    /// Handles key press event
    /// @param letter The character that was pressed
    void onKeyPressed(QChar letter);
    
    /// Main game loop
    void onGameLoop();
    
    /// Handles continue game request (after level completion)
    void onContinueGame();
    
    /// Handles next level request
    void onNextLevel();
    
    /// Handles end game request
    void onEndGame();

private:
    SaveAppleModel* model_;         ///< The game model
    SaveAppleView* view_;           ///< The game view
    QTimer* game_timer_;            ///< Game loop timer
    QElapsedTimer frame_timer_;     ///< Timer for measuring frame intervals
    bool sound_enabled_ = true;     ///< Whether sound is enabled
    int game_mode_ = 0;             ///< Game mode: 0 = Standard, 1 = Custom
    bool game_started_ = false;     ///< Whether game has started
};

#endif // SAVEAPPLECONTROLLER_H
