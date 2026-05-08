#include "SaveAppleView.h"
#include "Common/ResourceManager.h"
#include "Games/SaveApple/SettingsDialog.h"
#include "Games/SaveApple/LevelResultDialog.h"
#include <QPainter>
#include <QKeyEvent>
#include <QMessageBox>
#include <QCoreApplication>

/// Clamps a value between min and max
static qreal clamp(qreal val, qreal min, qreal max) {
    return qMax(min, qMin(max, val));
}

/// Constructor
/// @param model The game model
/// @param parent Parent widget
SaveAppleView::SaveAppleView(SaveAppleModel *model, QWidget *parent)
    : GameBaseWidget(parent), model_(model), old_size_(1024, 768)
{
    setFocusPolicy(Qt::StrongFocus);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setAttribute(Qt::WA_NoSystemBackground);

    QString buttonStyle = ResourceManager::buttonStyleSheet();

    start_btn_ = new QPushButton("Start", this);
    start_btn_->setStyleSheet(buttonStyle.arg("#6AB04C").arg("#5A9A3C").arg("#4E8A32").arg("#3E7A22"));
    connect(start_btn_, &QPushButton::clicked, this, &SaveAppleView::startGame);

    pause_btn_ = new QPushButton("Pause", this);
    pause_btn_->setStyleSheet(buttonStyle.arg("#F0932B").arg("#E0821B").arg("#D0720B").arg("#C06200"));
    connect(pause_btn_, &QPushButton::clicked, this, &SaveAppleView::pauseGame);

    stop_btn_ = new QPushButton("Stop", this);
    stop_btn_->setStyleSheet(buttonStyle.arg("#EB4D4B").arg("#DB3D3B").arg("#CB2D2B").arg("#BB1D1B"));
    connect(stop_btn_, &QPushButton::clicked, this, &SaveAppleView::stopGame);

    settings_btn_ = new QPushButton("Settings", this);
    settings_btn_->setStyleSheet(buttonStyle.arg("#686DE0").arg("#585DC0").arg("#484DA0").arg("#383D80"));
    connect(settings_btn_, &QPushButton::clicked, this, &SaveAppleView::applySettings);

    exit_btn_ = new QPushButton("Exit", this);
    exit_btn_->setStyleSheet(buttonStyle.arg("#95A5A6").arg("#859596").arg("#758586").arg("#657576"));
    connect(exit_btn_, &QPushButton::clicked, this, [this]() {
        if (QMessageBox::question(this, "Exit Game", "Are you sure?",
            QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
            emit backToMain();
        }
    });

    resize(reference_size_);
    old_size_ = reference_size_;
}

/// Handles paint event
void SaveAppleView::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    QRect updateRect = event->rect();

    drawBackground(painter);
    drawStatusPanel(painter);
    drawModeBadge(painter);

    qreal radius = 20.0 * (static_cast<qreal>(width()) / reference_size_.width());
    qreal shadowOffset = radius * 0.1;
    qreal highlightRadius = radius * 0.4;
    qreal leafSize = radius * 0.4;

    painter.setFont(ResourceManager::appleFont());
    for (const auto& apple : model_->apples()) {
        if (!apple.is_active) continue;
        QRectF targetRect(apple.position.x() - radius, apple.position.y() - radius, 2 * radius, 2 * radius);
        if (!updateRect.intersects(targetRect.toRect())) continue;

        painter.setBrush(QColor(0, 0, 0, 30));
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(targetRect.translated(shadowOffset, shadowOffset * 1.5));

        QRadialGradient appleGrad(apple.position.x() - radius * 0.25, apple.position.y() - radius * 0.25, radius);
        appleGrad.setColorAt(0.0, QColor(255, 120, 120));
        appleGrad.setColorAt(1.0, QColor(200, 20, 20));
        painter.setBrush(appleGrad);
        painter.drawEllipse(targetRect);

        painter.setBrush(QColor(255, 255, 255, 120));
        painter.drawEllipse(apple.position.x() - radius * 0.6, apple.position.y() - radius * 0.6, highlightRadius, highlightRadius * 0.75);

        painter.setBrush(QColor(50, 180, 50));
        painter.drawEllipse(apple.position.x() + radius * 0.25, apple.position.y() - radius * 0.9, leafSize, leafSize * 0.625);

        painter.setPen(Qt::white);
        painter.drawText(targetRect, Qt::AlignCenter, QString(apple.letter));
    }
}

/// Handles key press event
void SaveAppleView::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Space) {
        if (isEnabled())
            emit pauseRequested();
        return;
    }

    char keyChar = event->key();
    QChar pressed;
    if (keyChar >= 'A' && keyChar <= 'Z')
        pressed = static_cast<QChar>(keyChar);
    else if (keyChar >= 'a' && keyChar <= 'z')
        pressed = static_cast<QChar>(keyChar - 32);
    else
        return QWidget::keyPressEvent(event);

    emit keyPressed(pressed);
}

/// Handles resize event
void SaveAppleView::resizeEvent(QResizeEvent* event)
{
    QSize newSize = event->size();

    int btnWidth = 110;
    int btnHeight = 42;
    int spacing = 12;
    int leftMargin = 25;
    int bottomMargin = 25;
    int rightMargin = 25;

    int gridLeft = leftMargin;
    int gridTop = height() - bottomMargin - 2 * btnHeight - spacing;

    if (start_btn_)
        start_btn_->setGeometry(gridLeft, gridTop, btnWidth, btnHeight);
    if (pause_btn_)
        pause_btn_->setGeometry(gridLeft + btnWidth + spacing, gridTop, btnWidth, btnHeight);

    if (stop_btn_)
        stop_btn_->setGeometry(gridLeft, gridTop + btnHeight + spacing, btnWidth, btnHeight);
    if (settings_btn_)
        settings_btn_->setGeometry(gridLeft + btnWidth + spacing, gridTop + btnHeight + spacing, btnWidth, btnHeight);

    if (exit_btn_) {
        int exitWidth = 120;
        int exitHeight = 42;
        int exitX = width() - rightMargin - exitWidth;
        int exitY = height() - bottomMargin - exitHeight;
        exit_btn_->setGeometry(exitX, exitY, exitWidth, exitHeight);
    }

    old_size_ = newSize;
    QWidget::resizeEvent(event);
}

/// Draws the background using 9-slice scaling
void SaveAppleView::drawBackground(QPainter &painter)
{
    QPixmap bgPixmap = ResourceManager::backgroundPixmap();
    if (bgPixmap.isNull()) {
        painter.fillRect(rect(), QColor(30, 30, 50));
        return;
    }

    int srcW = bgPixmap.width();
    int srcH = bgPixmap.height();

    const int left = 1064;
    const int top = 577;
    const int right = 10;
    const int bottom = 469;

    if (left + right > srcW || top + bottom > srcH) {
        painter.drawPixmap(rect(), bgPixmap);
        return;
    }

    int dstW = width();
    int dstH = height();
    if (dstW < left + right || dstH < top + bottom) {
        painter.drawPixmap(rect(), bgPixmap);
        return;
    }

    QRect srcRects[3][3] = {
        {{0, 0, left, top}, {left, 0, srcW - left - right, top}, {srcW - right, 0, right, top}},
        {{0, top, left, srcH - top - bottom}, {left, top, srcW - left - right, srcH - top - bottom}, {srcW - right, top, right, srcH - top - bottom}},
        {{0, srcH - bottom, left, bottom}, {left, srcH - bottom, srcW - left - right, bottom}, {srcW - right, srcH - bottom, right, bottom}}
    };

    QRect dstRects[3][3] = {
        {{0, 0, left, top}, {left, 0, dstW - left - right, top}, {dstW - right, 0, right, top}},
        {{0, top, left, dstH - top - bottom}, {left, top, dstW - left - right, dstH - top - bottom}, {dstW - right, top, right, dstH - top - bottom}},
        {{0, dstH - bottom, left, bottom}, {left, dstH - bottom, dstW - left - right, bottom}, {dstW - right, dstH - bottom, right, bottom}}
    };

    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (srcRects[i][j].isValid() && dstRects[i][j].isValid())
                painter.drawPixmap(dstRects[i][j], bgPixmap, srcRects[i][j]);
}

/// Draws the status panel showing level, score, miss, and accuracy
void SaveAppleView::drawStatusPanel(QPainter &painter)
{
    int panelX = 20;
    int panelY = 20;
    int panelW = 280;
    int panelH = 160;

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(255, 255, 255, 200));
    painter.drawRoundedRect(panelX, panelY, panelW, panelH, 15, 15);

    painter.setPen(QPen(QColor(200, 200, 220), 2));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(panelX + 1, panelY + 1, panelW - 2, panelH - 2, 14, 14);

    painter.setFont(QFont("Segoe UI", 12, QFont::Bold));
    painter.setPen(QColor(60, 60, 90));
    painter.drawText(panelX + 15, panelY + 25, "GAME STATUS");

    painter.setPen(QPen(QColor(180, 180, 200), 1));
    painter.drawLine(panelX + 15, panelY + 33, panelX + panelW - 15, panelY + 33);

    painter.setFont(ResourceManager::statusFont());
    painter.setPen(QColor(40, 40, 60));

    int rowY = panelY + 55;
    int col1X = panelX + 20;
    int col2X = panelX + 150;

    painter.drawText(col1X, rowY, QString("Level: %1").arg(model_->level()));
    painter.drawText(col2X, rowY, QString("Score: %1 / %2").arg(model_->score()).arg(model_->targetScore()));

    rowY += 25;
    painter.drawText(col1X, rowY, QString("Miss: %1 / %2").arg(model_->miss()).arg(model_->maxMiss()));

    int totalAttempts = model_->score() + model_->miss();
    int accuracy = (totalAttempts > 0) ? qRound((model_->score() * 100.0) / totalAttempts) : 0;

    rowY += 25;
    painter.drawText(col1X, rowY, QString("Accuracy: %1%").arg(accuracy));
}

/// Sets the game mode
/// @param mode Game mode: 0 = Standard, 1 = Custom
void SaveAppleView::setGameMode(int mode)
{
    game_mode_ = mode;
    update();
}

/// Draws the mode badge in the top-right corner
void SaveAppleView::drawModeBadge(QPainter &painter)
{
    QString modeText = game_mode_ == 0 ? "STANDARD MODE" : "CUSTOM MODE";
    QColor bgColor = game_mode_ == 0 ? QColor(70, 130, 200, 210) : QColor(230, 140, 60, 210);

    QFontMetrics fm(ResourceManager::badgeFont());
    int textWidth = fm.horizontalAdvance(modeText);
    int badgeW = textWidth + 40;
    int badgeH = 36;
    int badgeX = width() - badgeW - 20;
    int badgeY = 20;

    painter.setPen(Qt::NoPen);
    painter.setBrush(bgColor);
    painter.drawRoundedRect(badgeX, badgeY, badgeW, badgeH, 18, 18);

    painter.setPen(QPen(Qt::white, 2));
    painter.setBrush(Qt::NoBrush);
    painter.drawRoundedRect(badgeX + 1, badgeY + 1, badgeW - 2, badgeH - 2, 16, 16);

    painter.setFont(ResourceManager::badgeFont());
    painter.setPen(Qt::white);
    painter.drawText(QRect(badgeX, badgeY, badgeW, badgeH), Qt::AlignCenter, modeText);
}
