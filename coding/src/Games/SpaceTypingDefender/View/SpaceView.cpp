#include "SpaceView.h"
#include "Common/ResourceManager.h"
#include "Games/SpaceTypingDefender/Model/ExplosionEffect.h"
#include <QPainter>
#include <QKeyEvent>
#include <QMessageBox>
#include <QFontDatabase>
#include <QRandomGenerator>
#include <QGraphicsDropShadowEffect>
#include <QPainterPath>

static const QString kSciFiButtonStyle = R"(
    QPushButton {
        background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
            stop:0 #2a2d35, stop:0.5 #1a1c23, stop:1 #111318);
        color: #b0e0e6;
        border: 1px solid #4a5060;
        border-radius: 4px;
        padding: 8px 10px;
        font-family: 'Segoe UI', 'Orbitron', 'Microsoft YaHei', sans-serif;
        font-size: 12px;
        font-weight: 700;
        letter-spacing: 1.5px;
        text-align: center;
    }
    QPushButton:hover {
        background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
            stop:0 #3b404b, stop:0.5 #252832, stop:1 #1c1e24);
        border-color: #80d8ff;
        color: #e0f7fa;
    }
    QPushButton:pressed {
        background: qlineargradient(x1:0, y1:0, x2:0, y2:1,
            stop:0 #181a20, stop:0.5 #101215, stop:1 #0a0b0f);
        border-color: #40c4ff;
        color: #b0bec5;
        padding-top: 9px;
        padding-bottom: 7px;
    }
    QPushButton:disabled {
        background: #18191b;
        color: #556;
        border-color: #2a2d35;
    }
)";

QList<QPixmap> ExplosionEffect::frames;

void ExplosionEffect::loadFrames() {
    if (!frames.isEmpty()) return;
    
    for (int i = 0; i <= 11; ++i) {
        QPixmap pix(60, 60);
        pix.fill(Qt::transparent);
        QPainter p(&pix);
        p.setRenderHint(QPainter::Antialiasing);
        
        qreal progress = i / 11.0;
        qreal radius = 5 + progress * 25;
        int alpha = static_cast<int>(255 * (1 - progress));
        
        QRadialGradient grad(30, 30, radius);
        grad.setColorAt(0, QColor(255, 255, 200, alpha));
        grad.setColorAt(0.4, QColor(255, 150, 50, alpha * 0.9));
        grad.setColorAt(0.7, QColor(255, 50, 0, alpha * 0.5));
        grad.setColorAt(1, QColor(255, 0, 0, 0));
        
        p.setBrush(grad);
        p.setPen(Qt::NoPen);
        p.drawEllipse(15, 15, radius * 2, radius * 2);
        
        if (progress < 0.4) {
            p.setBrush(QColor(255, 255, 255, alpha));
            p.drawEllipse(25, 25, 10, 10);
        }
        
        frames.append(pix);
    }
}

QPolygonF createEnemyBody(float w, float h) {
    QPolygonF p;
    p << QPointF(0, -h/2) << QPointF(-w/3, -h/4) << QPointF(-w/2, h/4)
      << QPointF(-w/3, h/2) << QPointF(w/3, h/2) << QPointF(w/2, h/4)
      << QPointF(w/3, -h/4);
    return p;
}

QPolygonF createEnemyLeftWing(float w, float h) {
    QPolygonF p;
    p << QPointF(-w/3, -h/4) << QPointF(-w, 0) << QPointF(-w/2, h/4);
    return p;
}

QPolygonF createEnemyRightWing(float w, float h) {
    QPolygonF p;
    p << QPointF(w/3, -h/4) << QPointF(w, 0) << QPointF(w/2, h/4);
    return p;
}

SpaceView::SpaceView(SpaceModel* model, QWidget* parent)
    : GameBaseWidget(parent), model_(model), old_size_(1024, 768)
{
    setFocusPolicy(Qt::StrongFocus);
    setAttribute(Qt::WA_OpaquePaintEvent);
    setMinimumSize(800, 600);
    
    for (int i = 0; i < 150; ++i) {
        stars_.append(QPointF(QRandomGenerator::global()->bounded(1200),
                              QRandomGenerator::global()->bounded(800)));
    }
    
    const float enemyW = 52, enemyH = 44;
    enemyBody_ = createEnemyBody(enemyW, enemyH);
    enemyLeftWing_ = createEnemyLeftWing(enemyW, enemyH);
    enemyRightWing_ = createEnemyRightWing(enemyW, enemyH);
    enemyFont_ = QFont("Arial", 14, QFont::Bold);
    bonusFont_ = ResourceManager::appleFont();
    bonusFont_.setPointSize(24);
    bonusFont_.setBold(true);
    
    setupButtons();
    updateStatusDisplay();
    
    combo_effect_timer_ = new QTimer(this);
    combo_effect_timer_->setSingleShot(true);
    connect(combo_effect_timer_, &QTimer::timeout, [this]() {
        combo_scale_ = 1.0;
        update();
    });
    
    resize_timer_ = new QTimer(this);
    resize_timer_->setSingleShot(true);
    connect(resize_timer_, &QTimer::timeout, this, [this]() {
        updateButtonPositions();
        update();
    });
    
    bgOriginal_.load(":/space1.png");
    
    connect(model_, &SpaceModel::dataChanged, this, QOverload<>::of(&QWidget::update));
    connect(model_, &SpaceModel::comboChanged, this, [this](int combo) {
        combo_scale_ = 1.5;
        combo_effect_timer_->start(200);
        updateStatusDisplay();
        update();
    });
    connect(model_, &SpaceModel::scoreAdded, this, [this](int points) {
        updateStatusDisplay();
    });
    connect(model_, &SpaceModel::lifeLost, this, [this]() {
        updateStatusDisplay();
    });
    connect(model_, &SpaceModel::gameStateChanged, this, [this](GameState state) {
        updateButtonStates(state);
        update();
    });
    
    resize(reference_size_);
    old_size_ = reference_size_;
    
    ExplosionEffect::loadFrames();
}

void SpaceView::setupButtons()
{
    QString buttonStyle = kSciFiButtonStyle;
    
    start_btn_ = new QPushButton("START", this);
    start_btn_->setStyleSheet(buttonStyle);
    connect(start_btn_, &QPushButton::clicked, this, &SpaceView::startGame);
    
    pause_btn_ = new QPushButton("PAUSE", this);
    pause_btn_->setStyleSheet(buttonStyle);
    connect(pause_btn_, &QPushButton::clicked, this, &SpaceView::pauseGame);
    
    stop_btn_ = new QPushButton("STOP", this);
    stop_btn_->setStyleSheet(buttonStyle);
    connect(stop_btn_, &QPushButton::clicked, this, &SpaceView::stopGame);
    
    settings_btn_ = new QPushButton("MENU", this);
    settings_btn_->setStyleSheet(buttonStyle);
    connect(settings_btn_, &QPushButton::clicked, this, &SpaceView::applySettings);
    
    exit_btn_ = new QPushButton("EXIT", this);
    exit_btn_->setStyleSheet(buttonStyle);
    connect(exit_btn_, &QPushButton::clicked, this, [this]() {
        if (QMessageBox::question(this, "Exit Game", "Are you sure?",
            QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
            emit backToMain();
        }
    });
    
    life_label_ = new QLabel(this);
    life_label_->hide();
    life_label_->setStyleSheet("color: white; background: qlineargradient(x1:0, y1:0, x2:1, y2:1,"
                              "stop:0 rgba(80, 30, 50, 0.85), stop:1 rgba(60, 20, 40, 0.85));"
                              "border: 1px solid rgba(255, 100, 150, 0.5); border-radius: 10px; padding: 5px 10px;");
    
    updateButtonPositions();
}

void SpaceView::updateButtonPositions()
{
    int btnWidth = 100;
    int btnHeight = 42;
    int spacing = 8;
    int bottomMargin = 20;
    int leftMargin = 20;
    
    int gridLeft = leftMargin;
    int gridTop = height() - bottomMargin - 2 * btnHeight - spacing;
    
    start_btn_->setGeometry(gridLeft, gridTop, btnWidth, btnHeight);
    pause_btn_->setGeometry(gridLeft + btnWidth + spacing, gridTop, btnWidth, btnHeight);
    stop_btn_->setGeometry(gridLeft, gridTop + btnHeight + spacing, btnWidth, btnHeight);
    settings_btn_->setGeometry(gridLeft + btnWidth + spacing, gridTop + btnHeight + spacing, btnWidth, btnHeight);
    
    int exitWidth = 110;
    int exitHeight = btnHeight;
    int exitRightMargin = 20;
    int exitX = width() - exitRightMargin - exitWidth;
    int exitY = height() - bottomMargin - exitHeight;
    exit_btn_->setGeometry(exitX, exitY, exitWidth, exitHeight);
    
    life_label_->hide();
}

void SpaceView::updateButtonStates(GameState state)
{
    bool running = (state == GameState::Playing || state == GameState::Paused);
    start_btn_->setEnabled(true);
    pause_btn_->setEnabled(running);
    stop_btn_->setEnabled(running);
}

void SpaceView::updateStatusDisplay()
{
    life_label_->setText(QString("❤️ Life: %1").arg(model_->life()));
}

void SpaceView::paintEvent(QPaintEvent* event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    
    drawBackground(painter);
    drawHealthBar(painter);
    drawStatusPanel(painter);
    drawEnemies(painter);
    drawBullets(painter);
    drawExplosions(painter);
    drawPlayerShip(painter);
    drawBonusWord(painter);
    drawComboEffect(painter);
}

void SpaceView::drawHealthBar(QPainter& painter) {
    int barWidth = width() * 0.6;
    int barHeight = 22;
    int x = (width() - barWidth) / 2;
    int y = 15;
    qreal ratio = qBound(0.0, model_->life() / (qreal)model_->maxLife(), 1.0);

    painter.setBrush(QColor(40, 40, 40, 180));
    painter.setPen(QPen(QColor(200, 200, 200), 2));
    painter.drawRoundedRect(x, y, barWidth, barHeight, 10, 10);

    QLinearGradient grad(x, 0, x + barWidth, 0);
    grad.setColorAt(0, QColor(0, 180, 255));
    grad.setColorAt(0.5, QColor(80, 100, 255));
    grad.setColorAt(1, QColor(160, 80, 255));
    painter.setBrush(grad);
    painter.drawRoundedRect(x, y, barWidth * ratio, barHeight, 10, 10);

    painter.setFont(QFont("Arial", 12, QFont::Bold));
    painter.setPen(Qt::white);
    QString text = QString("HP %1 / %2").arg(model_->life()).arg(model_->maxLife());
    painter.drawText(QRectF(x, y, barWidth, barHeight), Qt::AlignCenter, text);
}

void SpaceView::drawBackground(QPainter& painter)
{
    if (!bgOriginal_.isNull()) {
        drawNineSlice(painter, bgOriginal_, rect());
    } else {
        QLinearGradient gradient(0, 0, 0, height());
        gradient.setColorAt(0, QColor(10, 10, 30));
        gradient.setColorAt(1, QColor(30, 20, 50));
        painter.fillRect(rect(), gradient);

        painter.setPen(Qt::white);
        for (int i = 0; i < 150; ++i) {
            int x = QRandomGenerator::global()->bounded(width());
            int y = QRandomGenerator::global()->bounded(height());
            painter.drawPoint(x, y);
        }
    }
}

void SpaceView::drawNineSlice(QPainter& painter, const QPixmap& pixmap, const QRect& dstRect)
{
    int srcW = pixmap.width();
    int srcH = pixmap.height();

    int left = srcW * 0.1;
    int top = srcH * 0.1;
    int right = srcW * 0.1;
    int bottom = srcH * 0.1;

    if (left + right > srcW) { left = srcW/2; right = srcW - left; }
    if (top + bottom > srcH) { top = srcH/2; bottom = srcH - top; }

    int dstW = dstRect.width();
    int dstH = dstRect.height();

    if (dstW < left + right || dstH < top + bottom) {
        painter.drawPixmap(dstRect, pixmap);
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
                painter.drawPixmap(dstRects[i][j], pixmap, srcRects[i][j]);
}

void SpaceView::drawStatusPanel(QPainter& painter)
{
    const int panelX = 15, panelY = 45, panelW = 180, panelH = 180;
    
    painter.setBrush(QColor(20, 30, 60, 210));
    painter.setPen(QPen(QColor(100, 150, 255, 120), 2));
    painter.drawRoundedRect(panelX, panelY, panelW, panelH, 16, 16);

    QFont titleFont("Segoe UI", 14, QFont::Bold);
    QFont valueFont("Segoe UI", 12);
    
    painter.setFont(titleFont);
    painter.setPen(QColor(150, 200, 255));
    painter.drawText(panelX + 15, panelY + 30, "STATUS");

    painter.setPen(QPen(QColor(100, 150, 255, 80), 1));
    painter.drawLine(panelX + 15, panelY + 38, panelX + panelW - 15, panelY + 38);

    painter.setFont(valueFont);
    painter.setPen(Qt::white);
    const int startY = panelY + 60;
    const int lineH = 26;
    
    painter.drawText(panelX + 20, startY, QString("Level: %1").arg(model_->level()));
    painter.drawText(panelX + 20, startY + lineH, QString("Score: %1 / %2").arg(model_->score()).arg(model_->targetScore()));
    painter.drawText(panelX + 20, startY + lineH*2, QString("Combo: x%1").arg(model_->combo()));
    painter.drawText(panelX + 20, startY + lineH*3, QString("Accuracy: %1%").arg(model_->accuracy()));
}

void SpaceView::drawEnemies(QPainter& painter)
{
    const float w = 52, h = 44;
    for (const auto& enemy : model_->enemies()) {
        if (!enemy.is_active) continue;
        QPointF pos = enemy.position;

        QColor bodyColor = (enemy.type == EnemyType::Word) ? QColor(255, 90, 30) : QColor(200, 50, 70);
        QColor wingColor = bodyColor.darker(130);
        QColor cockpitColor = QColor(200, 230, 255, 200);

        painter.save();
        painter.translate(pos);

        painter.setBrush(bodyColor);
        painter.setPen(QPen(Qt::white, 2));
        painter.drawPolygon(enemyBody_);

        painter.setBrush(wingColor);
        painter.drawPolygon(enemyLeftWing_);
        painter.drawPolygon(enemyRightWing_);

        painter.setBrush(cockpitColor);
        painter.drawEllipse(QPointF(0, -h/6), w/6, h/5);

        painter.setFont(enemyFont_);
        painter.setPen(Qt::white);
        QString text = enemy.getDisplayText();
        QRectF textRect(-w/3, h/8, 2*w/3, h/3);
        painter.drawText(textRect, Qt::AlignCenter, text);

        if (enemy.type == EnemyType::Word) {
            qreal progress = enemy.getMatchProgress();
            int barWidth = static_cast<int>(w * progress);
            painter.setBrush(QColor(50, 200, 50, 180));
            painter.setPen(Qt::NoPen);
            painter.drawRoundedRect(-w/2, h/2 + 5, barWidth, 8, 4, 4);
        }
        painter.restore();
    }
}

void SpaceView::drawBullets(QPainter& painter)
{
    for (const auto& bullet : model_->bullets()) {
        if (!bullet.active) continue;
        
        painter.setBrush(QColor(255, 255, 0));
        painter.setPen(QPen(Qt::yellow, 2));
        
        QPolygonF missile;
        missile << QPointF(bullet.pos.x(), bullet.pos.y() - 8)
                << QPointF(bullet.pos.x() - 4, bullet.pos.y() + 8)
                << QPointF(bullet.pos.x() + 4, bullet.pos.y() + 8);
        painter.drawPolygon(missile);
        
        painter.setBrush(QColor(255, 200, 0, 100));
        painter.drawEllipse(bullet.pos.x() - 6, bullet.pos.y() + 4, 12, 8);
    }
}

void SpaceView::drawExplosions(QPainter& painter)
{
    for (const auto& exp : model_->explosions()) {
        if (exp.finished || exp.currentFrame >= ExplosionEffect::frames.size()) continue;
        
        const QPixmap& frame = ExplosionEffect::frames.at(exp.currentFrame);
        QPointF pos = exp.position - QPointF(frame.width() / 2, frame.height() / 2);
        painter.drawPixmap(pos, frame);
    }
}

void SpaceView::drawPlayerShip(QPainter& painter)
{
    int shipY = height() - 90;
    int shipX = static_cast<int>(model_->getPlayerX());
    const qreal w = 75, h = 90;

    painter.setRenderHint(QPainter::Antialiasing, true);

    QPolygonF hull;
    hull << QPointF(shipX, shipY - h/2)
         << QPointF(shipX - w/4, shipY - h/3)
         << QPointF(shipX - w/2, shipY)
         << QPointF(shipX - w/3, shipY + h/4)
         << QPointF(shipX - w/5, shipY + h/2)
         << QPointF(shipX + w/5, shipY + h/2)
         << QPointF(shipX + w/3, shipY + h/4)
         << QPointF(shipX + w/2, shipY)
         << QPointF(shipX + w/4, shipY - h/3);

    QLinearGradient bodyGrad(shipX - w/2, shipY, shipX + w/2, shipY);
    bodyGrad.setColorAt(0, QColor(30, 60, 180));
    bodyGrad.setColorAt(0.5, QColor(70, 130, 230));
    bodyGrad.setColorAt(1, QColor(20, 50, 150));
    painter.setBrush(bodyGrad);
    painter.setPen(QPen(QColor(200, 220, 255), 2));
    painter.drawPolygon(hull);

    QPolygonF leftWing, rightWing;
    leftWing << QPointF(shipX - w/2, shipY)
             << QPointF(shipX - w, shipY - h/6)
             << QPointF(shipX - w*0.7, shipY + h/6)
             << QPointF(shipX - w/2, shipY + h/5);
    rightWing << QPointF(shipX + w/2, shipY)
              << QPointF(shipX + w, shipY - h/6)
              << QPointF(shipX + w*0.7, shipY + h/6)
              << QPointF(shipX + w/2, shipY + h/5);

    QLinearGradient wingGrad(shipX - w, shipY, shipX + w, shipY);
    wingGrad.setColorAt(0, QColor(40, 70, 180));
    wingGrad.setColorAt(1, QColor(30, 50, 160));
    painter.setBrush(wingGrad);
    painter.setPen(QPen(QColor(180, 200, 255), 1.5));
    painter.drawPolygon(leftWing);
    painter.drawPolygon(rightWing);

    painter.setBrush(QColor(180, 220, 255, 230));
    painter.setPen(QPen(Qt::white, 2));
    QRectF cockpitRect(shipX - w/6, shipY - h/3, w/3, h/3);
    painter.drawEllipse(cockpitRect);

    painter.setBrush(QColor(255, 255, 255, 100));
    painter.drawEllipse(cockpitRect.adjusted(2, 2, -2, -2));

    QPolygonF flame;
    int flameH = 15 + QRandomGenerator::global()->bounded(15);
    flame << QPointF(shipX - w/4, shipY + h/2)
          << QPointF(shipX, shipY + h/2 + flameH)
          << QPointF(shipX + w/4, shipY + h/2);
    QLinearGradient flameGrad(shipX, shipY + h/2, shipX, shipY + h/2 + flameH);
    flameGrad.setColorAt(0, QColor(255, 200, 0, 200));
    flameGrad.setColorAt(0.5, QColor(255, 100, 0, 180));
    flameGrad.setColorAt(1, QColor(255, 50, 0, 0));
    painter.setBrush(flameGrad);
    painter.setPen(Qt::NoPen);
    painter.drawPolygon(flame);

    painter.setPen(QPen(Qt::white, 1));
    painter.drawLine(shipX - w/4, shipY - h/4, shipX, shipY - h/2);
    painter.drawLine(shipX + w/4, shipY - h/4, shipX, shipY - h/2);
}

void SpaceView::drawBonusWord(QPainter& painter)
{
    const BonusWord* bonus = model_->bonusWord();
    if (!bonus || !bonus->active) return;
    
    QFont font = ResourceManager::appleFont();
    font.setPointSize(24);
    font.setBold(true);
    painter.setFont(font);
    
    QRectF textRect(bonus->position.x() - 100, bonus->position.y() - 20, 200, 40);
    
    painter.setBrush(QColor(0, 0, 0, 150));
    painter.setPen(QPen(QColor(100, 200, 255), 2));
    painter.drawRoundedRect(textRect, 10, 10);
    
    QString fullWord = bonus->word;
    QString typed = bonus->typed_so_far;
    
    painter.setPen(QColor(100, 255, 100));
    painter.drawText(textRect.left(), textRect.top(), textRect.width() * typed.length() / fullWord.length(), textRect.height(), 
                     Qt::AlignCenter, typed);
    
    painter.setPen(QColor(255, 255, 255));
    QString remaining = fullWord.mid(typed.length());
    painter.drawText(textRect.left() + textRect.width() * typed.length() / fullWord.length(), 
                     textRect.top(), textRect.width() * remaining.length() / fullWord.length(), 
                     textRect.height(), Qt::AlignLeft | Qt::AlignVCenter, remaining);
}

void SpaceView::drawComboEffect(QPainter& painter)
{
    if (model_->combo() >= 3) {
        QString comboText = QString("x%1 COMBO!").arg(model_->combo());
        QFont font = ResourceManager::hitEffectFont();
        font.setPointSize(static_cast<int>(28 * combo_scale_));
        painter.setFont(font);
        
        int alpha = static_cast<int>(200 * qMax(0.0, 1.0 - (combo_scale_ - 1.0) / 0.5));
        painter.setPen(QColor(255, 200, 0, alpha));
        painter.drawText(width() / 2 - 80, height() / 3, comboText);
    }
    
    if (model_->gameState() == GameState::Initial) {
        QFont font = ResourceManager::appleFont();
        font.setPointSize(32);
        font.setBold(true);
        painter.setFont(font);
        painter.setPen(Qt::white);
        painter.drawText(rect(), Qt::AlignCenter, "Press START to begin");
    }
}

void SpaceView::keyPressEvent(QKeyEvent* event)
{
    if (event->key() == Qt::Key_Space) {
        emit pauseRequested();
        return;
    }
    
    int key = event->key();
    
    if (key == Qt::Key_Left) {
        emit playerMovingLeft(true);
        return;
    }
    
    if (key == Qt::Key_Right) {
        emit playerMovingRight(true);
        return;
    }
    
    if (key >= Qt::Key_A && key <= Qt::Key_Z) {
        QChar pressed = static_cast<QChar>(key);
        emit keyPressed(pressed);
    }
}

void SpaceView::keyReleaseEvent(QKeyEvent* event)
{
    int key = event->key();
    
    if (key == Qt::Key_Left) {
        emit playerMovingLeft(false);
    }
    
    if (key == Qt::Key_Right) {
        emit playerMovingRight(false);
    }
}

void SpaceView::resizeEvent(QResizeEvent* event)
{
    old_size_ = event->size();
    resize_timer_->start(50);
    QWidget::resizeEvent(event);
}