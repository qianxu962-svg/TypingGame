#include "SpaceSettingsDialog.h"

SpaceSettingsDialog::SpaceSettingsDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("Space Typing Defender - Settings");
    setMinimumSize(520, 680);

    setStyleSheet(
        "QDialog {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #0f0f1a, stop:1 #1a1c2e);"
        "    border-radius: 16px;"
        "}"
        "QGroupBox {"
        "    font-weight: bold;"
        "    color: #e0e0ff;"
        "    border: 2px solid #3a3f6e;"
        "    border-radius: 12px;"
        "    margin-top: 1.2em;"
        "    padding: 16px 12px 12px 12px;"
        "    background: rgba(255,255,255,0.03);"
        "}"
        "QGroupBox::title {"
        "    subcontrol-origin: margin;"
        "    subcontrol-position: top left;"
        "    left: 20px;"
        "    top: 2px;"
        "    padding: 0 12px;"
        "    color: #c0b0ff;"
        "    font-size: 15px;"
        "    background-color: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #2a2a4a, stop:1 #1f1f3a);"
        "    border-radius: 8px;"
        "    min-height: 1.6em;"
        "}"
        "QLabel {"
        "    color: #d0d0ff;"
        "    font-size: 14px;"
        "}"
        "QSlider::groove:horizontal {"
        "    height: 10px;"
        "    background: #252540;"
        "    border-radius: 5px;"
        "    border: 1px solid #4a4a7a;"
        "}"
        "QSlider::handle:horizontal {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #7a6aff, stop:1 #5e4fd9);"
        "    width: 22px;"
        "    height: 22px;"
        "    margin: -7px 0;"
        "    border-radius: 11px;"
        "    border: 2px solid #b0a0ff;"
        "}"
        "QSlider::handle:horizontal:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #9a8aff, stop:1 #7e6af9);"
        "}"
        "QComboBox, QSpinBox {"
        "    padding: 6px 10px;"
        "    border: 1px solid #5a5a8a;"
        "    border-radius: 8px;"
        "    background: #1e1e36;"
        "    color: #e0e0ff;"
        "    font-size: 14px;"
        "    selection-background-color: #6a6adf;"
        "}"
        "QComboBox QAbstractItemView {"
        "    background: #1a1a2e;"
        "    color: #e0e0ff;"
        "    selection-background-color: #5a5acf;"
        "    border: 1px solid #5a5a8a;"
        "    border-radius: 6px;"
        "    padding: 4px;"
        "}"
        "QCheckBox {"
        "    color: #d0d0ff;"
        "    font-size: 14px;"
        "    spacing: 10px;"
        "}"
        "QCheckBox::indicator {"
        "    width: 22px;"
        "    height: 22px;"
        "    border: 2px solid #5a5a8a;"
        "    border-radius: 5px;"
        "    background: #1e1e36;"
        "}"
        "QCheckBox::indicator:checked {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #6a5eff, stop:1 #4e3fd9);"
        "    border-color: #b0a0ff;"
        "}"
        "QCheckBox::indicator:disabled {"
        "    background: #2a2a3e;"
        "    border-color: #4a4a6a;"
        "}"
        "QPushButton {"
        "    padding: 12px 28px;"
        "    border: none;"
        "    border-radius: 10px;"
        "    font-weight: bold;"
        "    font-size: 15px;"
        "    color: white;"
        "    min-width: 110px;"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #3a3a7a, stop:1 #2a2a5a);"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #4a4a9a, stop:1 #3a3a7a);"
        "}"
        "QPushButton:pressed {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #2a2a5a, stop:1 #1a1a3a);"
        "}"
        "QPushButton#okButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #6a5eff, stop:1 #4e3fd9);"
        "}"
        "QPushButton#okButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #8a7eff, stop:1 #6e5ff9);"
        "}"
        "QPushButton#cancelButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #555577, stop:1 #3a3a55);"
        "}"
        "QPushButton#cancelButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #6a6a8a, stop:1 #4a4a6a);"
        "}"
    );

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(18);
    mainLayout->setContentsMargins(24, 24, 24, 24);

    QHBoxLayout* modeLayout = new QHBoxLayout();
    modeLayout->addWidget(new QLabel("Game Mode:"));
    m_gameModeComboBox = new QComboBox();
    m_gameModeComboBox->addItem("Standard Mode (Level-based)", 0);
    m_gameModeComboBox->addItem("Custom Mode", 1);
    connect(m_gameModeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SpaceSettingsDialog::onGameModeChanged);
    modeLayout->addWidget(m_gameModeComboBox);
    modeLayout->addStretch();
    mainLayout->addLayout(modeLayout);

    m_standardGroup = new QGroupBox("Standard Mode Settings");
    QHBoxLayout* levelLayout = new QHBoxLayout();
    levelLayout->addWidget(new QLabel("Level (1-20):"));
    m_levelSpinBox = new QSpinBox();
    m_levelSpinBox->setRange(1, 20);
    m_levelSpinBox->setValue(1);
    levelLayout->addWidget(m_levelSpinBox);
    levelLayout->addStretch();
    m_standardGroup->setLayout(levelLayout);
    mainLayout->addWidget(m_standardGroup);

    m_customGroup = new QGroupBox("Custom Mode Settings");
    QVBoxLayout* customLayout = new QVBoxLayout(m_customGroup);
    customLayout->setSpacing(12);

    auto addSliderRow = [&](const QString& title, QSlider* slider, QLabel* valueLabel) {
        QHBoxLayout* row = new QHBoxLayout();
        row->addWidget(new QLabel(title));
        slider->setOrientation(Qt::Horizontal);
        row->addWidget(slider);
        row->addWidget(valueLabel);
        customLayout->addLayout(row);
    };

    m_speedSlider = new QSlider(Qt::Horizontal);
    m_speedSlider->setRange(1, 10);
    m_speedValueLabel = new QLabel("1");
    addSliderRow("Speed Level (1-10):", m_speedSlider, m_speedValueLabel);

    m_maxEnemySlider = new QSlider(Qt::Horizontal);
    m_maxEnemySlider->setRange(1, 10);
    m_maxEnemyValueLabel = new QLabel("5");
    addSliderRow("Max Enemies (1-10):", m_maxEnemySlider, m_maxEnemyValueLabel);

    m_targetScoreSlider = new QSlider(Qt::Horizontal);
    m_targetScoreSlider->setRange(50, 500);
    m_targetScoreValueLabel = new QLabel("100");
    addSliderRow("Target Score:", m_targetScoreSlider, m_targetScoreValueLabel);

    m_maxLifeSlider = new QSlider(Qt::Horizontal);
    m_maxLifeSlider->setRange(3, 20);
    m_maxLifeValueLabel = new QLabel("18");
    addSliderRow("Max Life (3-20):", m_maxLifeSlider, m_maxLifeValueLabel);

    m_difficultyIntervalSlider = new QSlider(Qt::Horizontal);
    m_difficultyIntervalSlider->setRange(10, 120);
    m_difficultyIntervalValueLabel = new QLabel("30");
    addSliderRow("Difficulty Interval (s):", m_difficultyIntervalSlider, m_difficultyIntervalValueLabel);

    mainLayout->addWidget(m_customGroup);

    m_bonusCheckBox = new QCheckBox("Enable Bonus Mode");
    m_bonusCheckBox->setChecked(true);

    m_aiWordCheckBox = new QCheckBox("Enable AI-Generated Bonus Words");
    m_aiWordCheckBox->setChecked(false);

    m_soundCheckBox = new QCheckBox("Enable Sound Effects");
    m_soundCheckBox->setChecked(true);

    mainLayout->addWidget(m_bonusCheckBox);
    mainLayout->addWidget(m_aiWordCheckBox);
    mainLayout->addWidget(m_soundCheckBox);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    QPushButton* okButton = new QPushButton("OK");
    okButton->setObjectName("okButton");
    QPushButton* cancelButton = new QPushButton("Cancel");
    cancelButton->setObjectName("cancelButton");
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    mainLayout->addLayout(buttonLayout);

    connect(m_speedSlider, &QSlider::valueChanged, this, &SpaceSettingsDialog::updateSpeedLabel);
    connect(m_maxEnemySlider, &QSlider::valueChanged, this, &SpaceSettingsDialog::updateMaxEnemyLabel);
    connect(m_targetScoreSlider, &QSlider::valueChanged, this, &SpaceSettingsDialog::updateTargetScoreLabel);
    connect(m_maxLifeSlider, &QSlider::valueChanged, this, &SpaceSettingsDialog::updateMaxLifeLabel);
    connect(m_difficultyIntervalSlider, &QSlider::valueChanged, this, &SpaceSettingsDialog::updateDifficultyIntervalLabel);
    connect(okButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);

    onGameModeChanged(0);
}

SpaceSettingsDialog::~SpaceSettingsDialog() {}

void SpaceSettingsDialog::updateSpeedLabel(int v) { m_speedValueLabel->setText(QString::number(v)); }
void SpaceSettingsDialog::updateMaxEnemyLabel(int v) { m_maxEnemyValueLabel->setText(QString::number(v)); }
void SpaceSettingsDialog::updateTargetScoreLabel(int v) { m_targetScoreValueLabel->setText(QString::number(v)); }
void SpaceSettingsDialog::updateMaxLifeLabel(int v) { m_maxLifeValueLabel->setText(QString::number(v)); }
void SpaceSettingsDialog::updateDifficultyIntervalLabel(int v) { m_difficultyIntervalValueLabel->setText(QString::number(v)); }

void SpaceSettingsDialog::onGameModeChanged(int index)
{
    bool isStandard = (index == 0);
    m_standardGroup->setVisible(isStandard);
    m_customGroup->setVisible(!isStandard);
    adjustSize();
}

int SpaceSettingsDialog::getInitialSpeed() const { return m_speedSlider->value(); }
int SpaceSettingsDialog::getMaxEnemyCount() const { return m_maxEnemySlider->value(); }
int SpaceSettingsDialog::getTargetScore() const { return m_targetScoreSlider->value(); }
int SpaceSettingsDialog::getMaxLife() const { return m_maxLifeSlider->value(); }
int SpaceSettingsDialog::getDifficultyInterval() const { return m_difficultyIntervalSlider->value(); }
bool SpaceSettingsDialog::getBonusEnabled() const { return m_bonusCheckBox->isChecked(); }
bool SpaceSettingsDialog::getSoundEnabled() const { return m_soundCheckBox->isChecked(); }
bool SpaceSettingsDialog::getAIWordEnabled() const { return m_aiWordCheckBox->isChecked(); }
int SpaceSettingsDialog::getGameMode() const { return m_gameModeComboBox->currentData().toInt(); }
int SpaceSettingsDialog::getLevel() const { return m_levelSpinBox->value(); }

void SpaceSettingsDialog::setInitialSpeed(int v) { m_speedSlider->setValue(v); }
void SpaceSettingsDialog::setMaxEnemyCount(int v) { m_maxEnemySlider->setValue(v); }
void SpaceSettingsDialog::setTargetScore(int v) { m_targetScoreSlider->setValue(v); }
void SpaceSettingsDialog::setMaxLife(int v) { m_maxLifeSlider->setValue(v); }
void SpaceSettingsDialog::setDifficultyInterval(int v) { m_difficultyIntervalSlider->setValue(v); }
void SpaceSettingsDialog::setBonusEnabled(bool e) { m_bonusCheckBox->setChecked(e); }
void SpaceSettingsDialog::setSoundEnabled(bool e) { m_soundCheckBox->setChecked(e); }
void SpaceSettingsDialog::setAIWordEnabled(bool e) { m_aiWordCheckBox->setChecked(e); }
void SpaceSettingsDialog::setGameMode(int mode) { m_gameModeComboBox->setCurrentIndex(mode); }
void SpaceSettingsDialog::setLevel(int level) { m_levelSpinBox->setValue(level); }