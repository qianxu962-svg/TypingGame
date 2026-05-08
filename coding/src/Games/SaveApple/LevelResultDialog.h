
#ifndef LEVELRESULTDIALOG_H
#define LEVELRESULTDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>

enum class LevelResult {
    Success,
    Failure
};

class LevelResultDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LevelResultDialog(LevelResult result, int level, int accuracy, QWidget* parent = nullptr);
    ~LevelResultDialog();

signals:
    void continueGame();
    void nextLevel();
    void endGame();

private slots:
    void onContinueClicked();
    void onNextLevelClicked();
    void onEndClicked();

private:
    void setupUI(LevelResult result, int level, int accuracy);
    QLabel* m_titleLabel;
    QLabel* m_accuracyLabel;
    QLabel* m_imageLabel;
    QPushButton* m_continueBtn;
    QPushButton* m_nextLevelBtn;
    QPushButton* m_endBtn;
};

#endif // LEVELRESULTDIALOG_H
