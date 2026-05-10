#ifndef SPACE_VIEW_H
#define SPACE_VIEW_H

#include "Common/GameBaseWidget.h"
#include "Games/SpaceTypingDefender/Model/SpaceModel.h"
#include "Games/SpaceTypingDefender/Model/GameState.h"
#include <QPushButton>
#include <QLabel>
#include <QTimer>

class SpaceView : public GameBaseWidget
{
    Q_OBJECT

public:
    explicit SpaceView(SpaceModel* model, QWidget* parent = nullptr);
    
    void startGame() override { emit startRequested(); }
    void pauseGame() override { emit pauseRequested(); }
    void stopGame() override { emit stopRequested(); }
    void applySettings() override { emit settingsRequested(); }
    
    void setGameMode(int mode) { game_mode_ = mode; }
    void updateStatusDisplay();
    void updateButtonStates(GameState state);

signals:
    void startRequested();
    void pauseRequested();
    void stopRequested();
    void settingsRequested();
    void keyPressed(QChar letter);
    void backToMain();
    void playerMovingLeft(bool enable);
    void playerMovingRight(bool enable);

protected:
    void paintEvent(QPaintEvent* e) override;
    void keyPressEvent(QKeyEvent* e) override;
    void keyReleaseEvent(QKeyEvent* e) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    void drawBackground(QPainter& painter);
    void drawNineSlice(QPainter& painter, const QPixmap& pixmap, const QRect& dstRect);
    void drawHealthBar(QPainter& painter);
    void drawStatusPanel(QPainter& painter);
    void drawEnemies(QPainter& painter);
    void drawBullets(QPainter& painter);
    void drawExplosions(QPainter& painter);
    void drawPlayerShip(QPainter& painter);
    void drawBonusWord(QPainter& painter);
    void drawComboEffect(QPainter& painter);
    void setupButtons();
    void updateButtonPositions();

    SpaceModel* model_;
    QPushButton* start_btn_;
    QPushButton* pause_btn_;
    QPushButton* stop_btn_;
    QPushButton* settings_btn_;
    QPushButton* exit_btn_;
    
    QLabel* life_label_;
    
    QSize old_size_;
    const QSize reference_size_{1024, 768};
    int game_mode_{0};
    
    qreal combo_scale_ = 1.0;
    QTimer* combo_effect_timer_;
    QList<QPointF> stars_;
    
    QPolygonF enemyBody_;
    QPolygonF enemyLeftWing_;
    QPolygonF enemyRightWing_;
    QFont enemyFont_;
    QFont bonusFont_;
    
    QTimer* resize_timer_;
    QPixmap bgOriginal_;
};

#endif // SPACE_VIEW_H