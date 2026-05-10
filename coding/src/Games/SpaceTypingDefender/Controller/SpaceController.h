#ifndef SPACE_CONTROLLER_H
#define SPACE_CONTROLLER_H

#include <QObject>
#include <QTimer>
#include <QElapsedTimer>
#include "Games/SpaceTypingDefender/Model/SpaceModel.h"
#include "Games/SpaceTypingDefender/View/SpaceView.h"
#include "Games/SpaceTypingDefender/SpaceSettingsDialog.h"

class SpaceController : public QObject
{
    Q_OBJECT

public:
    explicit SpaceController(SpaceModel* model, SpaceView* view, QObject* parent = nullptr);

public slots:
    void onStartGame();
    void onPauseGame();
    void onStopGame();
    void onOpenSettings();
    void onKeyPressed(QChar letter);
    void onGameLoop();
    void onContinueGame();
    void onNextLevel();
    void onEndGame();

private:
    SpaceModel* model_;
    SpaceView* view_;
    QTimer* game_timer_;
    QElapsedTimer frame_timer_;
    bool sound_enabled_ = true;
    int game_mode_ = 0;
    bool is_paused_ = false;
};

#endif // SPACE_CONTROLLER_H