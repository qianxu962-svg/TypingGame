#ifndef SPACE_SETTINGS_DIALOG_H
#define SPACE_SETTINGS_DIALOG_H

#include <QDialog>
#include <QSlider>
#include <QCheckBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QGroupBox>
#include <QSpinBox>

class SpaceSettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SpaceSettingsDialog(QWidget* parent = nullptr);
    ~SpaceSettingsDialog();
    
    int getInitialSpeed() const;
    int getMaxEnemyCount() const;
    int getTargetScore() const;
    int getMaxLife() const;
    int getDifficultyInterval() const;
    bool getBonusEnabled() const;
    bool getSoundEnabled() const;
    bool getAIWordEnabled() const;
    int getGameMode() const;
    int getLevel() const;
    
    void setInitialSpeed(int speed);
    void setMaxEnemyCount(int count);
    void setTargetScore(int score);
    void setMaxLife(int life);
    void setDifficultyInterval(int sec);
    void setBonusEnabled(bool enabled);
    void setSoundEnabled(bool enabled);
    void setAIWordEnabled(bool enabled);
    void setGameMode(int mode);
    void setLevel(int level);

private slots:
    void updateSpeedLabel(int value);
    void updateMaxEnemyLabel(int value);
    void updateTargetScoreLabel(int value);
    void updateMaxLifeLabel(int value);
    void updateDifficultyIntervalLabel(int value);
    void onGameModeChanged(int index);

private:
    QSlider* m_speedSlider;
    QSlider* m_maxEnemySlider;
    QSlider* m_targetScoreSlider;
    QSlider* m_maxLifeSlider;
    QSlider* m_difficultyIntervalSlider;
    
    QLabel* m_speedValueLabel;
    QLabel* m_maxEnemyValueLabel;
    QLabel* m_targetScoreValueLabel;
    QLabel* m_maxLifeValueLabel;
    QLabel* m_difficultyIntervalValueLabel;
    
    QCheckBox* m_soundCheckBox;
    QCheckBox* m_bonusCheckBox;
    QCheckBox* m_aiWordCheckBox;
    QComboBox* m_gameModeComboBox;
    
    QGroupBox* m_standardGroup;
    QGroupBox* m_customGroup;
    QSpinBox* m_levelSpinBox;
};

#endif // SPACE_SETTINGS_DIALOG_H