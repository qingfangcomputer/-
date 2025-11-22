#ifndef DOWNLOADMANAGER_H
#define DOWNLOADMANAGER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QList>
#include <QUrl>
#include <QFile>
#include <QElapsedTimer>

class DownloadManager : public QObject
{
    Q_OBJECT

public:
    explicit DownloadManager(QObject *parent = nullptr);
    ~DownloadManager() override;

    void downloadFiles(const QList<QUrl> &urls, const QString &saveDir);

signals:
    void progress(int downloaded, int total, qint64 bytesPerSecond);
    void finished();
    void downloadError(const QString &message);

private slots:
    void startNextDownload();
    void onDownloadProgress(qint64 bytesReceived, qint64 bytesTotal);
    void onDownloadFinished();
    void onDownloadError(QNetworkReply::NetworkError error);

private:
    QNetworkAccessManager *manager;
    QList<QUrl> downloadQueue;
    QNetworkReply *currentReply;
    int downloadedCount;
    int totalCount;
    QElapsedTimer *elapsedTimer;
    qint64 lastBytesReceived;
    QString saveDir; // 添加saveDir成员变量
};

#endif // DOWNLOADMANAGER_H
