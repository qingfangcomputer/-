#include "downloadprogress.h"
#include "qtimer.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGuiApplication>
#include <QScreen>

// 构造函数实现（重点修改窗口属性）
DownloadProgress::DownloadProgress(QWidget *parent) : QDialog(parent)
{
    // 关键窗口属性设置：
    // 1. 无边框（去除所有标题栏按钮）
    // 2. Tool窗口类型（不在任务栏显示）
    // 3. 固定大小（禁止调整窗口大小）
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
    setFixedSize(400, 180); // 固定尺寸，无法拉伸
    setAttribute(Qt::WA_TranslucentBackground, false); // 可选：是否透明背景

    // 居中显示
    QScreen *screen = QGuiApplication::primaryScreen();
    if (screen) {
        QRect screenGeometry = screen->geometry();
        int x = (screenGeometry.width() - width()) / 2;
        int y = (screenGeometry.height() - height()) / 2;
        move(x, y);
    }

    // 初始化UI组件
    statusLabel = new QLabel("准备下载...", this);
    statusLabel->setStyleSheet("color: #333; font-size: 14px;");
    statusLabel->setAlignment(Qt::AlignCenter);

    speedLabel = new QLabel("速度: 0 B/s", this);
    speedLabel->setStyleSheet("color: #666; font-size: 12px;");
    speedLabel->setAlignment(Qt::AlignCenter);

    progressBar = new QProgressBar(this);
    progressBar->setRange(0, 100);
    progressBar->setValue(0);
    progressBar->setStyleSheet(R"(
        QProgressBar {
            background-color: #f0f0f0;
            border: 1px solid #ddd;
            border-radius: 5px;
            height: 8px;
            text-align: center;
        }
        QProgressBar::chunk {
            background-color: #4285f4;
            border-radius: 4px;
        }
    )");

    finishLabel = new QLabel("下载完成", this);
    finishLabel->setStyleSheet("color: #2ecc71; font-size: 16px; font-weight: bold;");
    finishLabel->setAlignment(Qt::AlignCenter);
    finishLabel->hide(); // 初始隐藏

    // 设置布局
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addSpacing(20);
    layout->addWidget(statusLabel);
    layout->addSpacing(15);
    layout->addWidget(progressBar);
    layout->addSpacing(10);
    layout->addWidget(speedLabel);
    layout->addStretch();
    layout->addWidget(finishLabel);
    layout->addSpacing(20);
    setLayout(layout);

    setWindowTitle("下载进度"); // 标题仅在任务管理器中可见（窗口本身无标题栏）
    elapsedTimer = new QElapsedTimer();
}

// 析构函数实现
DownloadProgress::~DownloadProgress()
{
    delete elapsedTimer;
    // 其他组件由Qt父对象自动管理，无需手动删除
}

// 设置总文件数实现
void DownloadProgress::setTotalFiles(int total)
{
    progressBar->setRange(0, total);
    elapsedTimer->start();
}

// 更新进度实现
void DownloadProgress::updateProgress(int downloaded, qint64 bytesPerSecond)
{
    progressBar->setValue(downloaded);
    int total = progressBar->maximum();
    statusLabel->setText(QString("共计 %1 个文件，已下载 %2 个，还剩 %3 个")
                             .arg(total)
                             .arg(downloaded)
                             .arg(total - downloaded));

    // 格式化速度显示
    QString speedStr;
    if (bytesPerSecond < 1024)
        speedStr = QString("%1 B/s").arg(bytesPerSecond);
    else if (bytesPerSecond < 1024 * 1024)
        speedStr = QString("%1 KB/s").arg(bytesPerSecond / 1024.0, 0, 'f', 1);
    else
        speedStr = QString("%1 MB/s").arg(bytesPerSecond / (1024.0 * 1024), 0, 'f', 1);

    speedLabel->setText("速度: " + speedStr);
}

// 下载完成实现
void DownloadProgress::downloadFinished()
{
    statusLabel->hide();
    progressBar->hide();
    speedLabel->hide();
    finishLabel->show();

    // 3秒后关闭窗口
    QTimer::singleShot(3000, this, &DownloadProgress::close);
}
