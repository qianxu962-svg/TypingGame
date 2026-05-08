#pragma once

#include <QtWidgets/QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

class TypingGame : public QMainWindow
{
    Q_OBJECT

public:
    TypingGame(QWidget* parent = nullptr);
    ~TypingGame();

private slots:
    void onSaveAppleClicked();
    void onSpaceWarClicked();

private:
    void setupUI();
    QWidget* createGameCard(const QString& imagePath, const QString& title,
        const QString& subtitle = QString());

    QPushButton* m_appleCard;
    QPushButton* m_spaceCard;
};
