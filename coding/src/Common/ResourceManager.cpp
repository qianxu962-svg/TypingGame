#include "ResourceManager.h"

QPixmap& ResourceManager::getBackgroundPixmap() {
    static QPixmap pix = []{
        QPixmap p;
        p.load(":/background.png");
        if (p.isNull()) {
            p = QPixmap(100, 100);
            p.fill(QColor(30, 30, 50));
        }
        return p;
    }();
    return pix;
}

std::unique_ptr<QSoundEffect>& ResourceManager::getHitSound() {
    static std::unique_ptr<QSoundEffect> sound = []{
        auto s = std::make_unique<QSoundEffect>();
        s->setSource(QUrl("qrc:/hit.wav"));
        if (s->status() == QSoundEffect::Error) {
            return std::unique_ptr<QSoundEffect>(nullptr);
        }
        s->setVolume(0.4f);
        return s;
    }();
    return sound;
}

std::unique_ptr<QSoundEffect>& ResourceManager::getMissSound() {
    static std::unique_ptr<QSoundEffect> sound = []{
        auto s = std::make_unique<QSoundEffect>();
        s->setSource(QUrl("qrc:/miss.wav"));
        if (s->status() == QSoundEffect::Error) {
            return std::unique_ptr<QSoundEffect>(nullptr);
        }
        s->setVolume(0.3f);
        return s;
    }();
    return sound;
}

std::unique_ptr<QSoundEffect>& ResourceManager::getSuccessSound() {
    static std::unique_ptr<QSoundEffect> sound = []{
        auto s = std::make_unique<QSoundEffect>();
        s->setSource(QUrl("qrc:/success.wav"));
        if (s->status() == QSoundEffect::Error) {
            return std::unique_ptr<QSoundEffect>(nullptr);
        }
        s->setVolume(0.5f);
        return s;
    }();
    return sound;
}

std::unique_ptr<QSoundEffect>& ResourceManager::getFailureSound() {
    static std::unique_ptr<QSoundEffect> sound = []{
        auto s = std::make_unique<QSoundEffect>();
        s->setSource(QUrl("qrc:/failure.wav"));
        if (s->status() == QSoundEffect::Error) {
            return std::unique_ptr<QSoundEffect>(nullptr);
        }
        s->setVolume(0.5f);
        return s;
    }();
    return sound;
}

QPixmap& ResourceManager::backgroundPixmap() {
    return getBackgroundPixmap();
}

QSoundEffect* ResourceManager::hitSound() {
    return getHitSound().get();
}

QSoundEffect* ResourceManager::missSound() {
    return getMissSound().get();
}

QSoundEffect* ResourceManager::successSound() {
    return getSuccessSound().get();
}

QSoundEffect* ResourceManager::failureSound() {
    return getFailureSound().get();
}

QString ResourceManager::buttonStyleSheet() {
    return
        "QPushButton {"
        "    background-color: %1;"
        "    color: #5A4535;"
        "    border: 3px solid #6B4E3D;"
        "    border-radius: 24px;"
        "    padding: 10px 18px;"
        "    font-size: 16px;"
        "    font-weight: bold;"
        "    font-family: 'Comic Sans MS', 'Chalkboard SE', 'Microsoft YaHei', sans-serif;"
        "    min-width: 100px;"
        "    min-height: 44px;"
        "}"
        "QPushButton:hover {"
        "    background-color: %2;"
        "    border-color: #8B6B4E;"
        "    margin: -2px;"
        "    padding: 12px 18px;"
        "}"
        "QPushButton:pressed {"
        "    background-color: %3;"
        "    border-color: #4B3621;"
        "    margin: 0px;"
        "    padding: 10px 18px;"
        "}";
}

QFont ResourceManager::statusFont() {
    QFont font;
    font.setFamily("Segoe UI");
    font.setPointSize(11);
    font.setBold(true);
    return font;
}

QFont ResourceManager::appleFont() {
    QFont font;
    font.setPointSize(20);
    font.setBold(true);
    return font;
}

QFont ResourceManager::hitEffectFont() {
    QFont font;
    font.setFamily("Arial");
    font.setPointSize(24);
    font.setBold(true);
    return font;
}

QFont ResourceManager::badgeFont() {
    QFont font;
    font.setFamily("Segoe UI");
    font.setPointSize(13);
    font.setBold(true);
    return font;
}