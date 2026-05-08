#ifndef GAMEBASEWIDGET_H
#define GAMEBASEWIDGET_H

#include <QWidget>

class GameBaseWidget : public QWidget
{
    Q_OBJECT
public:
    explicit GameBaseWidget(QWidget* parent = nullptr);
    ~GameBaseWidget() override;

    virtual void startGame() = 0;
    virtual void pauseGame() = 0;
    virtual void stopGame() = 0;
    virtual void applySettings() = 0;

signals:
    void backToMain();
};

#endif // GAMEBASEWIDGET_H
