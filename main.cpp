#include "SplashScreen.h"
#include "DownloadProgress.h"
#include "DownloadManager.h"
#include <QApplication>
#include <QThread>
#include <QFile>
#include <QTextStream>
#include <QUrl>
#include <QList>
#include <QMessageBox>
#include <QDir>

// 读取 uptime 文件内容
bool readUptimeFile(const QString &path, QString &uploadId, QString &uploadTime)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream in(&file);
    uploadId = in.readLine().trimmed();
    uploadTime = in.readLine().trimmed();
    file.close();
    return true;
}

// 下载远程 uptime 文件并比较
bool checkAndDownloadUptime(const QString &localPath, QString &remoteUploadId)
{
    QUrl url("https://www.qingfangcomputer.com/file/uptime.txt");
    QNetworkAccessManager manager;
    QNetworkReply *reply = manager.get(QNetworkRequest(url));

    // 等待下载完成（同步操作，简化逻辑）
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << "下载远程 uptime 文件失败:" << reply->errorString();
        reply->deleteLater();
        return false;
    }

    QTextStream in(reply);
    remoteUploadId = in.readLine().trimmed();
    reply->deleteLater();

    // 读取本地 uptime 文件
    QString localUploadId, localUploadTime;
    if (!readUptimeFile(localPath, localUploadId, localUploadTime)) {
        qDebug() << "本地 uptime 文件不存在或无法读取";
        return true; // 本地文件不存在，需要下载
    }

    // 比较上传编号
    return localUploadId != remoteUploadId;
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 1. 显示加载窗口
    SplashScreen splash;
    splash.show();
    a.processEvents();
    QThread::sleep(3); // 模拟加载
    splash.finishLoading();
    splash.close();

    // 2. 检查是否需要下载
    QString localUptimePath = QDir::currentPath() + "/file/uptime.txt";
    QString remoteUploadId;
    if (!checkAndDownloadUptime(localUptimePath, remoteUploadId)) {
        qDebug() << "无需下载，程序退出";
        return 0;
    }

    // 3. 显示进度窗口并开始下载
    DownloadProgress progressWindow;
    progressWindow.setTotalFiles(6); // 5个MP3 + 1个txt文件
    progressWindow.show();
    a.processEvents();

    // 准备下载文件列表
    QList<QUrl> urls;
    urls << QUrl("https://www.qingfangcomputer.com/file/001.mp3")
         << QUrl("https://www.qingfangcomputer.com/file/002.mp3")
         << QUrl("https://www.qingfangcomputer.com/file/003.mp3")
         << QUrl("https://www.qingfangcomputer.com/file/004.mp3")
         << QUrl("https://www.qingfangcomputer.com/file/007.mp3")
         << QUrl("https://www.qingfangcomputer.com/file/uptime.txt");

    // 4. 下载管理器
    DownloadManager downloader;
    QObject::connect(&downloader, &DownloadManager::progress,
                     &progressWindow, &DownloadProgress::updateProgress);
    QObject::connect(&downloader, &DownloadManager::finished,
                     &progressWindow, &DownloadProgress::downloadFinished);
    QObject::connect(&downloader, &DownloadManager::finished,
                     &a, &QApplication::quit); // 下载完成后退出
    QObject::connect(&downloader, &DownloadManager::downloadError,
                     [&](const QString &message) {
                         QMessageBox::warning(nullptr, "Download Error", message);
                         a.quit(); // 出错时退出程序
                     });

    downloader.downloadFiles(urls, QDir::currentPath() + "/file/");

    // 5. 进入事件循环
    return a.exec();
}
