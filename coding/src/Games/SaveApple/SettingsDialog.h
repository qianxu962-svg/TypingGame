#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QSlider>
#include <QSpinBox>
#include <QCheckBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QGroupBox>

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget* parent = nullptr);
    ~SettingsDialog();

    // Getters
    int getInitialSpeed() const;
    int getMaxAppleCount() const;
    int getTargetScore() const;
    int getMaxMiss() const;
    bool getSoundEnabled() const;
    QString getBackgroundMusic() const;

    // Setters
    void setInitialSpeed(int speed);
    void setMaxAppleCount(int count);
    void setTargetScore(int score);
    void setMaxMiss(int miss);
    void setSoundEnabled(bool enabled);
    void setBackgroundMusic(const QString& music);
    int getGameMode() const;
    void setGameMode(int mode);

private slots:
    void updateSpeedLabel(int value);
    void updateAppleCountLabel(int value);
    void updateTargetScoreLabel(int value);
    void updateMaxMissLabel(int value);

private:
    // UI Components
    QSlider* m_speedSlider;
    QSlider* m_maxAppleSlider;
    QSlider* m_targetScoreSlider;
    QSlider* m_maxMissSlider;

    QLabel* m_speedValueLabel;
    QLabel* m_appleCountValueLabel;
    QLabel* m_targetScoreValueLabel;
    QLabel* m_maxMissValueLabel;

    QCheckBox* m_soundCheckBox;
    QComboBox* m_musicComboBox;
    QComboBox* m_gameModeComboBox;
};

#endif // SETTINGSDIALOG_H
