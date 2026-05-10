#include "AiWordProvider.h"
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QProcessEnvironment>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QDebug>
#include <QRandomGenerator>

AiWordProvider::AiWordProvider(QObject *parent)
    : QObject(parent)
{
    m_networkManager = new QNetworkAccessManager(this);
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &AiWordProvider::onReplyFinished);

    m_cacheFilePath = QDir::tempPath() + "/ai_word_cache.json";
    loadWordsFromCache();
}

AiWordProvider::~AiWordProvider() {}

void AiWordProvider::setEnabled(bool enabled) {
    m_enabled = enabled;
    if (enabled && m_wordCache.isEmpty()) {
        requestWordsFromAI();
    }
}

bool AiWordProvider::isEnabled() const {
    return m_enabled;
}

void AiWordProvider::setCacheDuration(int minutes) {
    m_cacheDurationMinutes = minutes;
}

QString AiWordProvider::getWord() {
    if (!m_wordCache.isEmpty()) {
        QString word = m_wordCache.takeFirst();
        if (m_wordCache.size() < 5) {
            requestWordsFromAI();
        }
        return word.toUpper();
    }

    requestWordsFromAI();
    return readLocalFallbackWord();
}

void AiWordProvider::requestWordsFromAI() {
    if (m_lastFetchTime.isValid() &&
        m_lastFetchTime.secsTo(QDateTime::currentDateTime()) < 60) {
        return;
    }

    QString apiKey = QProcessEnvironment::systemEnvironment().value("AI_API_KEY");
    if (apiKey.isEmpty()) {
        qWarning() << "[AiWordProvider] API key not found in environment variable AI_API_KEY";
        return;
    }

    QNetworkRequest request(QUrl("https://api.hunyuan.cloud.tencent.com/v1/chat/completions"));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", ("Bearer " + apiKey).toUtf8());

    QJsonObject body;
    body["model"] = "hunyuan-lite";
    QJsonArray messages;
    QJsonObject msg;
    msg["role"] = "user";
    msg["content"] = "Generate 20 short English words (3-8 letters) related to space, fruit, or animals. Return only a JSON array of strings, nothing else.";
    messages.append(msg);
    body["messages"] = messages;
    body["temperature"] = 0.8;

    QNetworkReply *reply = m_networkManager->post(request, QJsonDocument(body).toJson());
    connect(reply, &QNetworkReply::errorOccurred, [this, reply](QNetworkReply::NetworkError) {
        qWarning() << "[AiWordProvider] Network error:" << reply->errorString();
    });
}

void AiWordProvider::onReplyFinished(QNetworkReply *reply) {
    reply->deleteLater();
    if (reply->error() != QNetworkReply::NoError) {
        qWarning() << "[AiWordProvider] Request failed:" << reply->errorString();
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
    QJsonObject obj = doc.object();

    QJsonArray choices;
    if (obj.contains("choices"))
        choices = obj["choices"].toArray();
    else if (obj.contains("Choices"))
        choices = obj["Choices"].toArray();

    if (choices.isEmpty()) {
        qWarning() << "[AiWordProvider] No choices in response";
        return;
    }

    QJsonObject firstChoice = choices.first().toObject();
    QJsonObject messageObj;
    if (firstChoice.contains("message"))
        messageObj = firstChoice["message"].toObject();
    else if (firstChoice.contains("Message"))
        messageObj = firstChoice["Message"].toObject();

    QString content;
    if (messageObj.contains("content"))
        content = messageObj["content"].toString();
    else if (messageObj.contains("Content"))
        content = messageObj["Content"].toString();

    if (content.isEmpty()) {
        qWarning() << "[AiWordProvider] Content is empty";
        return;
    }

    if (content.startsWith("```")) {
        content = content.mid(content.indexOf('\n') + 1);
        if (content.endsWith("```")) {
            content = content.left(content.lastIndexOf("```"));
        }
        content = content.trimmed();
    }

    QJsonDocument wordsDoc = QJsonDocument::fromJson(content.toUtf8());
    if (wordsDoc.isArray()) {
        QJsonArray arr = wordsDoc.array();
        for (const QJsonValue &val : arr) {
            m_wordCache.append(val.toString().trimmed());
        }
        m_lastFetchTime = QDateTime::currentDateTime();
        saveWordsToCache();
        qDebug() << "[AiWordProvider] Successfully cached" << arr.size() << "words from API.";
    } else {
        qWarning() << "[AiWordProvider] Unexpected AI response format. Raw content:" << content;
    }
}

void AiWordProvider::loadWordsFromCache() {
    QFile file(m_cacheFilePath);
    if (!file.open(QIODevice::ReadOnly)) return;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (doc.isObject()) {
        QJsonObject obj = doc.object();
        QDateTime fetchTime = QDateTime::fromString(obj["fetch_time"].toString(), Qt::ISODate);
        if (fetchTime.isValid() && fetchTime.secsTo(QDateTime::currentDateTime()) < m_cacheDurationMinutes * 60) {
            QJsonArray arr = obj["words"].toArray();
            for (const QJsonValue &val : arr) {
                m_wordCache.append(val.toString());
            }
            m_lastFetchTime = fetchTime;
        }
    }
    file.close();
}

void AiWordProvider::saveWordsToCache() {
    QFile file(m_cacheFilePath);
    if (!file.open(QIODevice::WriteOnly)) return;
    QJsonObject obj;
    obj["fetch_time"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    QJsonArray arr;
    for (const QString &w : m_wordCache) {
        arr.append(w);
    }
    obj["words"] = arr;
    file.write(QJsonDocument(obj).toJson());
    file.close();
}

QString AiWordProvider::readLocalFallbackWord() {
    QStringList fallback = {"APPLE", "BANANA", "CHERRY", "DATE", "ELDERBERRY",
                           "FIG", "GRAPE", "HONEYDEW", "KIWI", "LEMON",
                           "MANGO", "NECTARINE", "ORANGE", "PEACH", "QUINCE",
                           "RASPBERRY", "STRAWBERRY", "TANGERINE", "WATERMELON", "YOGURT"};
    int idx = QRandomGenerator::global()->bounded(fallback.size());
    return fallback[idx];
}