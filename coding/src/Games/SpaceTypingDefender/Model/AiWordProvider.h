#ifndef AIWORDPROVIDER_H
#define AIWORDPROVIDER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QStringList>
#include <QTimer>

class AiWordProvider : public QObject
{
    Q_OBJECT
public:
    explicit AiWordProvider(QObject *parent = nullptr);
    ~AiWordProvider();

    QString getWord();
    void setEnabled(bool enabled);
    bool isEnabled() const;
    void setCacheDuration(int minutes);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    void requestWordsFromAI();
    void loadWordsFromCache();
    void saveWordsToCache();
    QString readLocalFallbackWord();

    QNetworkAccessManager *m_networkManager;
    QStringList m_wordCache;
    bool m_enabled = false;
    int m_cacheDurationMinutes = 60;
    QDateTime m_lastFetchTime;
    QString m_cacheFilePath;
};

#endif