#include "downloadmanager.h"
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QUrl>

DownloadManager::DownloadManager(QObject *parent)
    : QObject(parent), manager(new QNetworkAccessManager(this)),
    currentReply(nullptr), downloadedCount(0), totalCount(0),
    elapsedTimer(new QElapsedTimer), lastBytesReceived(0)
{
    connect(manager, &QNetworkAccessManager::finished,
            this, &DownloadManager::onDownloadFinished);
}

DownloadManager::~DownloadManager()
{
    delete manager;
    delete elapsedTimer;
}

void DownloadManager::downloadFiles(const QList<QUrl> &urls, const QString &saveDir)
{
    this->saveDir = saveDir; // 保存目录路径
    downloadQueue = urls;
    totalCount = urls.size();
    downloadedCount = 0;

    // 创建保存目录
    QDir dir(saveDir);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    startNextDownload();
}

void DownloadManager::startNextDownload()
{
    if (downloadQueue.isEmpty()) {
        emit finished();
        return;
    }

    QUrl url = downloadQueue.takeFirst();
    QNetworkRequest request(url);
    currentReply = manager->get(request);

    // 连接信号槽
    connect(currentReply, &QNetworkReply::downloadProgress,
            this, &DownloadManager::onDownloadProgress);
    connect(currentReply, &QNetworkReply::errorOccurred,
            this, &DownloadManager::onDownloadError);

    elapsedTimer->start();
    lastBytesReceived = 0;
}

void DownloadManager::onDownloadProgress(qint64 bytesReceived, qint64 bytesTotal)
{
    // 消除未使用参数警告
    (void)bytesTotal;

    qint64 elapsed = elapsedTimer->elapsed();
    if (elapsed > 1000) { // 每1秒计算一次速度
        qint64 bytesPerSecond = (bytesReceived - lastBytesReceived) * 1000 / elapsed;
        emit progress(downloadedCount + 1, totalCount, bytesPerSecond);
        lastBytesReceived = bytesReceived;
        elapsedTimer->restart();
    }
}

void DownloadManager::onDownloadFinished()
{
    if (currentReply->error() == QNetworkReply::NoError) {
        // 保存文件
        QString fileName = currentReply->url().fileName();
        QString savePath = QDir(saveDir).filePath(fileName);
        QFile file(savePath);
        if (file.open(QIODevice::WriteOnly)) {
            file.write(currentReply->readAll());
            file.close();
        }
        downloadedCount++;
        emit progress(downloadedCount, totalCount, 0);
    }

    currentReply->deleteLater();
    startNextDownload();
}

void DownloadManager::onDownloadError(QNetworkReply::NetworkError error)
{
    // 消除未使用参数警告
    (void)error;

    emit downloadError(currentReply->errorString());
    currentReply->deleteLater();
}
