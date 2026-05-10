#include "TypingGame.h"
#include "Games/SaveApple/Model/SaveAppleModel.h"
#include "Games/SaveApple/View/SaveAppleView.h"
#include "Games/SaveApple/Controller/SaveAppleController.h"
#include "Games/SpaceTypingDefender/Model/SpaceModel.h"
#include "Games/SpaceTypingDefender/View/SpaceView.h"
#include "Games/SpaceTypingDefender/Controller/SpaceController.h"
#include <QApplication>
#include <QScreen>
#include <QPainter>
#include <QFile>
#include <QDir>

TypingGame::TypingGame(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Typing Master 2026");
    resize(1100, 750);
    QRect screenGeometry = QApplication::primaryScreen()->geometry();
    int x = (screenGeometry.width() - width()) / 2;
    int y = (screenGeometry.height() - height()) / 2;
    move(x, y);

    setupUI();
}

TypingGame::~TypingGame() {}

void TypingGame::setupUI()
{
    // Cream background
    setStyleSheet("QMainWindow { background-color: #F5F3F0; }");

    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(40, 30, 40, 50);
    mainLayout->setSpacing(0);

    // ---------- Top-left title (no border) ----------
    QLabel* titleLabel = new QLabel("Typing Master 2026", this);
    titleLabel->setStyleSheet(
        "font-family: 'Segoe UI', 'Arial', sans-serif;"
        "font-size: 36px;"
        "font-weight: 600;"
        "color: #2E3A46;"
        "background: transparent;"
    );
    titleLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    mainLayout->addWidget(titleLabel, 0, Qt::AlignLeft);

    mainLayout->addSpacing(70);

    // ---------- Card area (side by side) ----------
    QHBoxLayout* cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(60);
    cardsLayout->setContentsMargins(60, 0, 60, 0);

    //// Build absolute paths for images (adjust to your actual location)
    //QString basePath = QCoreApplication::applicationDirPath() + "/../../src/Resources/...";
    //// Or use a direct absolute path:
    //// QString basePath = "D:/your/project/path/src/Resources/images/";

    //QString applePath = basePath + "saveapple.png";
    //QString spacePath = basePath + "spaceshooter.png";


    // 改为资源路径
    QString applePath = ":/saveapple.png";
    QString spacePath = ":/space1.png";

    // Save Apple card (clickable)
    m_appleCard = qobject_cast<QPushButton*>(createGameCard(
        applePath,
        "Save the Apple",
        ""
    ));
    connect(m_appleCard, &QPushButton::clicked, this, &TypingGame::onSaveAppleClicked);
    cardsLayout->addWidget(m_appleCard, 1);

    // Space Battle card
    m_spaceCard = qobject_cast<QPushButton*>(createGameCard(
        spacePath,
        "Space Battle",
        ""
    ));
    m_spaceCard->setEnabled(true);
    connect(m_spaceCard, &QPushButton::clicked, this, &TypingGame::onSpaceWarClicked);
    cardsLayout->addWidget(m_spaceCard, 1);

    mainLayout->addLayout(cardsLayout, 1);
    mainLayout->addSpacing(60);
}

QWidget* TypingGame::createGameCard(const QString& imagePath, const QString& title, const QString& subtitle)
{
    QPushButton* card = new QPushButton(this);
    card->setCursor(Qt::PointingHandCursor);
    card->setMinimumSize(280, 380);
    card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Card styling
    card->setStyleSheet(
        "QPushButton {"
        "    background-color: #FFFFFF;"
        "    border: 1px solid #E6DFD3;"
        "    border-radius: 28px;"
        "}"
        "QPushButton:hover {"
        "    background-color: #FDFCFA;"
        "    border-color: #C6BCAE;"
        "    margin-top: -4px;"
        "    margin-bottom: 4px;"
        "}"
        "QPushButton:pressed {"
        "    background-color: #F2EDE6;"
        "    margin-top: 0px;"
        "    margin-bottom: 0px;"
        "}"
        "QPushButton:disabled {"
        "    background-color: #F0EDE8;"
        "    border-color: #D6CFC4;"
        "}"
    );

    QVBoxLayout* layout = new QVBoxLayout(card);
    layout->setSpacing(15);
    layout->setContentsMargins(20, 35, 20, 25);

    // ---------- Image area ----------
    QLabel* imageLabel = new QLabel(card);
    imageLabel->setFixedSize(200, 200);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setStyleSheet("background: transparent; border: none;");

    QPixmap pixmap(imagePath);
    if (pixmap.isNull()) {
        // Fallback placeholder if image not found
        QPixmap placeholder(200, 200);
        placeholder.fill(Qt::transparent);
        QPainter painter(&placeholder);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setBrush(QColor("#E8E2D8"));
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(0, 0, 200, 200, 20, 20);
        painter.setPen(QColor("#9B8E7C"));
        painter.setFont(QFont("Arial", 12));
        painter.drawText(placeholder.rect(), Qt::AlignCenter, title + "\n(Image missing)");
        imageLabel->setPixmap(placeholder);
    }
    else {
        pixmap = pixmap.scaled(180, 180, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        imageLabel->setPixmap(pixmap);
    }
    layout->addWidget(imageLabel, 0, Qt::AlignHCenter);

    // ---------- Title ----------
    QLabel* titleLabel = new QLabel(title, card);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(
        "font-family: 'Segoe UI', 'Arial', sans-serif;"
        "font-size: 26px;"
        "font-weight: 600;"
        "color: #3A4A5A;"
        "background: transparent;"
    );
    layout->addWidget(titleLabel);

    // ---------- Subtitle (e.g., "In Development") ----------
    if (!subtitle.isEmpty()) {
        QLabel* subLabel = new QLabel(subtitle, card);
        subLabel->setAlignment(Qt::AlignCenter);
        subLabel->setStyleSheet(
            "font-family: 'Segoe UI', 'Arial', sans-serif;"
            "font-size: 15px;"
            "color: #9B8E7C;"
            "background: transparent;"
            "padding: 6px 18px;"
            "border-radius: 30px;"
            "background-color: #E8E2D8;"
        );
        layout->addWidget(subLabel);
    }
    else {
        layout->addSpacing(15);
    }

    layout->addStretch();
    return card;
}

void TypingGame::onSaveAppleClicked()
{
    auto *model = new SaveAppleModel;
    auto *view = new SaveAppleView(model);
    auto *controller = new SaveAppleController(model, view);

    view->setAttribute(Qt::WA_DeleteOnClose);
    connect(view, &QObject::destroyed, model, &QObject::deleteLater);
    connect(view, &QObject::destroyed, controller, &QObject::deleteLater);
    connect(view, &SaveAppleView::backToMain, this, [view, this]() {
        view->close();
        this->show();
    });

    view->show();
    this->hide();
}

void TypingGame::onSpaceWarClicked()
{
    auto* model = new SpaceModel;
    auto* view = new SpaceView(model);
    auto* controller = new SpaceController(model, view);
    
    view->setAttribute(Qt::WA_DeleteOnClose);
    connect(view, &QObject::destroyed, model, &QObject::deleteLater);
    connect(view, &QObject::destroyed, controller, &QObject::deleteLater);
    connect(view, &SpaceView::backToMain, this, [view, this]() {
        view->close();
        this->show();
    });
    
    view->show();
    this->hide();
}
















