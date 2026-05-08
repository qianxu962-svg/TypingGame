#include "LevelResultDialog.h"

LevelResultDialog::LevelResultDialog(LevelResult result, int level, int accuracy, QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(result == LevelResult::Success ? "Level Complete!" : "Game Over");
    setFixedSize(600, 450);
    
    QString bgColorStart, bgColorMid, bgColorEnd;
    if (result == LevelResult::Success) {
        bgColorStart = "#4CAF50";
        bgColorMid = "#8BC34A";
        bgColorEnd = "#CDDC39";
    } else {
        bgColorStart = "#F44336";
        bgColorMid = "#E53935";
        bgColorEnd = "#D32F2F";
    }
    
    setStyleSheet(
        "QDialog {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 " + bgColorStart + ", stop:0.5 " + bgColorMid + ", stop:1 " + bgColorEnd + ");"
        "    border: 3px solid rgba(255,255,255,0.5);"
        "    border-radius: 25px;"
        "}"
        "QLabel#titleLabel {"
        "    font-size: 28px;"
        "    font-weight: bold;"
        "    color: white;"
        "    font-family: 'Microsoft YaHei', sans-serif;"
        "}"
        "QPushButton {"
        "    padding: 15px 40px;"
        "    border: none;"
        "    border-radius: 18px;"
        "    font-weight: bold;"
        "    font-size: 18px;"
        "    font-family: 'Microsoft YaHei', sans-serif;"
        "    color: white;"
        "    min-width: 140px;"
        "    min-height: 55px;"
        "}"
        "QPushButton:hover {"
        "}"
        "QPushButton:pressed {"
        "}"
    );

    setupUI(result, level, accuracy);
}

LevelResultDialog::~LevelResultDialog()
{
}

void LevelResultDialog::setupUI(LevelResult result, int level, int accuracy)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(25);
    mainLayout->setContentsMargins(40, 40, 40, 40);

    // 表情符号标签
    m_imageLabel = new QLabel();
    m_imageLabel->setAlignment(Qt::AlignCenter);
    m_imageLabel->setFixedSize(150, 150);
    m_imageLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 80px;"
        "    background-color: rgba(255,255,255,0.2);"
        "    border-radius: 75px;"
        "    color: white;"
        "}"
    );
    if (result == LevelResult::Success) {
        m_imageLabel->setText(":)");
    } else {
        m_imageLabel->setText(":(");
    }
    mainLayout->addWidget(m_imageLabel);

    // 标题标签
    m_titleLabel = new QLabel();
    m_titleLabel->setObjectName("titleLabel");
    m_titleLabel->setAlignment(Qt::AlignCenter);
    m_titleLabel->setWordWrap(true);
    if (result == LevelResult::Success) {
        m_titleLabel->setText(QString("Congratulations!\nLevel %1 Complete!").arg(level));
    } else {
        m_titleLabel->setText(QString("Game Over!\nYou Lost at Level %1").arg(level));
    }
    mainLayout->addWidget(m_titleLabel);

    // 星级评价
    QLabel* starLabel = new QLabel("* * * *");
    starLabel->setAlignment(Qt::AlignCenter);
    starLabel->setStyleSheet("font-size: 36px; color: rgba(255,255,255,0.8);");
    mainLayout->addWidget(starLabel);

    m_accuracyLabel = new QLabel(QString("Accuracy: %1%").arg(accuracy), this);
    m_accuracyLabel->setAlignment(Qt::AlignCenter);
    m_accuracyLabel->setStyleSheet(
        "font-size: 20px;"
        "font-weight: bold;"
        "color: white;"
        "background: rgba(255,255,255,0.2);"
        "border-radius: 15px;"
        "padding: 8px 20px;"
    );
    mainLayout->addWidget(m_accuracyLabel);

    // 按钮布局
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(20);
    buttonLayout->setContentsMargins(20, 10, 20, 10);

    m_continueBtn = new QPushButton("Continue");
    m_continueBtn->setStyleSheet(
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #2196F3, stop:1 #1E88E5);"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #1E88E5, stop:1 #1976D2);"
        "}"
    );
    connect(m_continueBtn, &QPushButton::clicked, this, &LevelResultDialog::onContinueClicked);
    buttonLayout->addWidget(m_continueBtn);

    if (result == LevelResult::Success) {
        m_nextLevelBtn = new QPushButton("Next Level");
        m_nextLevelBtn->setStyleSheet(
            "QPushButton {"
            "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
            "        stop:0 #FF9800, stop:1 #F57C00);"
            "}"
            "QPushButton:hover {"
            "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
            "        stop:0 #F57C00, stop:1 #E65100);"
            "}"
        );
        connect(m_nextLevelBtn, &QPushButton::clicked, this, &LevelResultDialog::onNextLevelClicked);
        buttonLayout->addWidget(m_nextLevelBtn);
    }

    m_endBtn = new QPushButton("End");
    m_endBtn->setStyleSheet(
        "QPushButton {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #9E9E9E, stop:1 #757575);"
        "}"
        "QPushButton:hover {"
        "    background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
        "        stop:0 #757575, stop:1 #616161);"
        "}"
    );
    connect(m_endBtn, &QPushButton::clicked, this, &LevelResultDialog::onEndClicked);
    buttonLayout->addWidget(m_endBtn);

    mainLayout->addLayout(buttonLayout);
    mainLayout->addStretch();


}

void LevelResultDialog::onContinueClicked()
{
    emit continueGame();
    accept();
}

void LevelResultDialog::onNextLevelClicked()
{
    emit nextLevel();
    accept();
}

void LevelResultDialog::onEndClicked()
{
    emit endGame();
    accept();
}
