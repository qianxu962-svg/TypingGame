#include "SettingsDialog.h"

SettingsDialog::SettingsDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Game Settings");
    setMinimumSize(550, 650);
    setStyleSheet(
        "QDialog {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #667eea, stop:0.5 #764ba2, stop:1 #f093fb);"
        "}"
        "QGroupBox {"
        "    font-weight: bold;"
        "    color: white;"
        "    border: 2px solid rgba(255,255,255,0.4);"
        "    border-radius: 15px;"
        "    margin-top: 1.5em;"
        "    padding-top: 1.2em;"
        "    padding-left: 10px;"
        "    padding-right: 10px;"
        "    padding-bottom: 10px;"
        "    background-color: rgba(255,255,255,0.1);"
        "}"
        "QGroupBox::title {"
        "    subcontrol-origin: margin;"
        "    subcontrol-position: top left;"
        "    left: 20px;"
        "    top: 0px;"
        "    padding: 0.3em 1em;"
        "    color: white;"
        "    font-size: 1.2em;"
        "    background-color: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #667eea, stop:1 #764ba2);"
        "    border-radius: 8px;"
        "    min-height: 1.8em;"
        "}"
        "QLabel {"
        "    color: white;"
        "    font-size: 15px;"
        "    font-family: 'Microsoft YaHei', sans-serif;"
        "}"
        "QSlider::groove:horizontal {"
        "    height: 12px;"
        "    background: rgba(255,255,255,0.3);"
        "    border-radius: 6px;"
        "}"
        "QSlider::handle:horizontal {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #fff, stop:1 #f0f0f0);"
        "    width: 26px;"
        "    height: 26px;"
        "    margin: -7px 0;"
        "    border-radius: 13px;"
        "    border: 2px solid rgba(255,255,255,0.8);"
        "}"
        "QSlider::handle:horizontal:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1,"
        "        stop:0 #ffffff, stop:1 #ffffff);"
        "}"
        "QComboBox {"
        "    padding: 10px 15px;"
        "    border: 2px solid rgba(255,255,255,0.5);"
        "    border-radius: 10px;"
        "    background-color: rgba(255,255,255,0.2);"
        "    color: white;"
        "    font-size: 15px;"
        "    min-height: 35px;"
        "    font-family: 'Microsoft YaHei', sans-serif;"
        "}"
        "QComboBox:hover {"
        "    border-color: rgba(255,255,255,0.8);"
        "    background-color: rgba(255,255,255,0.3);"
        "}"
        "QComboBox::drop-down {"
        "    border: none;"
        "    width: 35px;"
        "}"
        "QComboBox::down-arrow {"
        "    image: none;"
        "    border-left: 6px solid transparent;"
        "    border-right: 6px solid transparent;"
        "    border-top: 7px solid white;"
        "    margin-right: 10px;"
        "}"
        "QComboBox QAbstractItemView {"
        "    background-color: #2c3e50;"
        "    color: white;"
        "    selection-background-color: #667eea;"
        "    border: 2px solid #667eea;"
        "    border-radius: 8px;"
        "    padding: 5px;"
        "    font-size: 14px;"
        "}"
        "QCheckBox {"
        "    spacing: 12px;"
        "    color: white;"
        "    font-size: 16px;"
        "    font-family: 'Microsoft YaHei', sans-serif;"
        "}"
        "QCheckBox::indicator {"
        "    width: 26px;"
        "    height: 26px;"
        "    border: 2px solid rgba(255,255,255,0.6);"
        "    border-radius: 6px;"
        "    background-color: rgba(255,255,255,0.2);"
        "}"
        "QCheckBox::indicator:checked {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #667eea, stop:1 #764ba2);"
        "    border-color: white;"
        "}"
        "QPushButton {"
        "    padding: 10px 25px;"
        "    border: none;"
        "    border-radius: 15px;"
        "    font-weight: bold;"
        "    font-size: 16px;"
        "    font-family: 'Microsoft YaHei', sans-serif;"
        "    color: white;"
        "    min-width: 100px;"
        "    min-height: 40px;"
        "}"
        "QPushButton#okButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #4CAF50, stop:1 #45a049);"
        "}"
        "QPushButton#okButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #45a049, stop:1 #3d8b40);"
        "}"
        "QPushButton#cancelButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #f44336, stop:1 #E53935);"
        "}"
        "QPushButton#cancelButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #E53935, stop:1 #d32f2f);"
        "}"
    );

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    QGroupBox* gameplayGroup = new QGroupBox("Game Settings");
    QVBoxLayout* gameplayLayout = new QVBoxLayout(gameplayGroup);
    gameplayLayout->setSpacing(10);
    gameplayLayout->setContentsMargins(15, 20, 15, 15);

    QHBoxLayout* modeLayout = new QHBoxLayout();
    modeLayout->addWidget(new QLabel("Game Mode:"));
    m_gameModeComboBox = new QComboBox();
    m_gameModeComboBox->addItem("Standard Mode (Level-based)", 0);
    m_gameModeComboBox->addItem("Custom Mode", 1);
    modeLayout->addWidget(m_gameModeComboBox);
    gameplayLayout->addLayout(modeLayout);

    QHBoxLayout* speedLayout = new QHBoxLayout();
    speedLayout->addWidget(new QLabel("Initial Speed:"));
    m_speedSlider = new QSlider(Qt::Horizontal);
    m_speedSlider->setRange(1, 10);
    m_speedSlider->setValue(5);
    m_speedSlider->setPageStep(1);
    m_speedValueLabel = new QLabel("5");
    m_speedValueLabel->setStyleSheet("font-weight: bold; color: #3498db; min-width: 30px;");
    speedLayout->addWidget(m_speedSlider);
    speedLayout->addWidget(m_speedValueLabel);
    gameplayLayout->addLayout(speedLayout);

    QHBoxLayout* maxAppleLayout = new QHBoxLayout();
    maxAppleLayout->addWidget(new QLabel("Max Apples:"));
    m_maxAppleSlider = new QSlider(Qt::Horizontal);
    m_maxAppleSlider->setRange(1, 15);
    m_maxAppleSlider->setValue(5);
    m_maxAppleSlider->setPageStep(1);
    m_appleCountValueLabel = new QLabel("5");
    m_appleCountValueLabel->setStyleSheet("font-weight: bold; color: #3498db; min-width: 30px;");
    maxAppleLayout->addWidget(m_maxAppleSlider);
    maxAppleLayout->addWidget(m_appleCountValueLabel);
    gameplayLayout->addLayout(maxAppleLayout);

    QHBoxLayout* targetScoreLayout = new QHBoxLayout();
    targetScoreLayout->addWidget(new QLabel("Target Score:"));
    m_targetScoreSlider = new QSlider(Qt::Horizontal);
    m_targetScoreSlider->setRange(5, 100);
    m_targetScoreSlider->setValue(20);
    m_targetScoreSlider->setPageStep(1);
    m_targetScoreValueLabel = new QLabel("20");
    m_targetScoreValueLabel->setStyleSheet("font-weight: bold; color: #3498db; min-width: 30px;");
    targetScoreLayout->addWidget(m_targetScoreSlider);
    targetScoreLayout->addWidget(m_targetScoreValueLabel);
    gameplayLayout->addLayout(targetScoreLayout);

    QHBoxLayout* maxMissLayout = new QHBoxLayout();
    maxMissLayout->addWidget(new QLabel("Max Misses:"));
    m_maxMissSlider = new QSlider(Qt::Horizontal);
    m_maxMissSlider->setRange(3, 30);
    m_maxMissSlider->setValue(10);
    m_maxMissSlider->setPageStep(1);
    m_maxMissValueLabel = new QLabel("10");
    m_maxMissValueLabel->setStyleSheet("font-weight: bold; color: #3498db; min-width: 30px;");
    maxMissLayout->addWidget(m_maxMissSlider);
    maxMissLayout->addWidget(m_maxMissValueLabel);
    gameplayLayout->addLayout(maxMissLayout);

    mainLayout->addWidget(gameplayGroup);

    QGroupBox* audioGroup = new QGroupBox("Audio Settings");
    QVBoxLayout* audioLayout = new QVBoxLayout(audioGroup);
    audioLayout->setSpacing(10);
    audioLayout->setContentsMargins(15, 20, 15, 15);

    m_soundCheckBox = new QCheckBox("Enable Sound Effects");
    m_soundCheckBox->setChecked(true);
    audioLayout->addWidget(m_soundCheckBox);

    QHBoxLayout* musicLayout = new QHBoxLayout();
    musicLayout->addWidget(new QLabel("Background Music:"));
    m_musicComboBox = new QComboBox();
    m_musicComboBox->addItem("None", "none");
    m_musicComboBox->addItem("Pastoral", "pastoral");
    m_musicComboBox->addItem("Upbeat", "upbeat");
    m_musicComboBox->addItem("Forest", "forest");
    m_musicComboBox->addItem("Adventure", "adventure");
    musicLayout->addWidget(m_musicComboBox);
    audioLayout->addLayout(musicLayout);
    musicLayout->parentWidget()->setVisible(false);
    mainLayout->addWidget(audioGroup);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    QPushButton* okButton = new QPushButton("OK");
    okButton->setObjectName("okButton");
    QPushButton* cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("cancelButton");
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    mainLayout->addLayout(buttonLayout);

    connect(m_speedSlider, &QSlider::valueChanged, this, &SettingsDialog::updateSpeedLabel);
    connect(m_maxAppleSlider, &QSlider::valueChanged, this, &SettingsDialog::updateAppleCountLabel);
    connect(m_targetScoreSlider, &QSlider::valueChanged, this, &SettingsDialog::updateTargetScoreLabel);
    connect(m_maxMissSlider, &QSlider::valueChanged, this, &SettingsDialog::updateMaxMissLabel);
    connect(okButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

SettingsDialog::~SettingsDialog() {}

void SettingsDialog::updateSpeedLabel(int value) { m_speedValueLabel->setText(QString::number(value)); }
void SettingsDialog::updateAppleCountLabel(int value) { m_appleCountValueLabel->setText(QString::number(value)); }
void SettingsDialog::updateTargetScoreLabel(int value) { m_targetScoreValueLabel->setText(QString::number(value)); }
void SettingsDialog::updateMaxMissLabel(int value) { m_maxMissValueLabel->setText(QString::number(value)); }

int SettingsDialog::getInitialSpeed() const { return m_speedSlider->value(); }
int SettingsDialog::getMaxAppleCount() const { return m_maxAppleSlider->value(); }
int SettingsDialog::getTargetScore() const { return m_targetScoreSlider->value(); }
int SettingsDialog::getMaxMiss() const { return m_maxMissSlider->value(); }
bool SettingsDialog::getSoundEnabled() const { return m_soundCheckBox->isChecked(); }
QString SettingsDialog::getBackgroundMusic() const { return m_musicComboBox->currentData().toString(); }

void SettingsDialog::setInitialSpeed(int speed) { m_speedSlider->setValue(speed); }
void SettingsDialog::setMaxAppleCount(int count) { m_maxAppleSlider->setValue(count); }
void SettingsDialog::setTargetScore(int score) { m_targetScoreSlider->setValue(score); }
void SettingsDialog::setMaxMiss(int miss) { m_maxMissSlider->setValue(miss); }
void SettingsDialog::setSoundEnabled(bool enabled) { m_soundCheckBox->setChecked(enabled); }
void SettingsDialog::setBackgroundMusic(const QString& music)
{
    int index = m_musicComboBox->findData(music);
    if (index >= 0) m_musicComboBox->setCurrentIndex(index);
}

int SettingsDialog::getGameMode() const { return m_gameModeComboBox->currentData().toInt(); }
void SettingsDialog::setGameMode(int mode) { m_gameModeComboBox->setCurrentIndex(mode); }