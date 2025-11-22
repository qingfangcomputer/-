#include "SplashScreen.h"
#include <QApplication>
#include <QGuiApplication>
#include <QMessageBox>

SplashScreen::SplashScreen(QWidget *parent)
    : QDialog(parent), m_loadingFinished(false)
{
    // 配置窗口属性：无边框、任务栏不显示
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(400, 300); // 固定窗口大小

    // 居中显示（Qt 6方式）
    QScreen *screen = QGuiApplication::primaryScreen();
    if (screen) {
        QRect screenGeometry = screen->geometry();
        int x = (screenGeometry.width() - width()) / 2;
        int y = (screenGeometry.height() - height()) / 2;
        move(x, y);
    }

    // 创建加载动画（资源文件路径）
    m_loadingAnimation = new QMovie(":/loading.gif");
    QLabel *animationLabel = new QLabel;
    animationLabel->setFixedSize(99, 99); // 匹配GIF尺寸
    animationLabel->setAlignment(Qt::AlignCenter);

    // 检查GIF是否有效
    if (!m_loadingAnimation->isValid()) {
        QMessageBox::warning(this, "加载失败", "GIF动画文件未找到或格式错误！");
    } else {
        // 使用信号槽实现无限循环
        connect(m_loadingAnimation, &QMovie::finished, m_loadingAnimation, &QMovie::start);

        m_loadingAnimation->setSpeed(100);    // 播放速度（100%为正常速度）
        animationLabel->setMovie(m_loadingAnimation);
        m_loadingAnimation->start(); // 启动动画
    }

    // 添加文字标签
    QLabel *textLabel = new QLabel("正在加载，请稍候...");
    textLabel->setStyleSheet("color: #333333; font-size: 26px; font-weight: bold;");
    textLabel->setAlignment(Qt::AlignCenter);

    // 布局（添加间距，让界面更美观）
    QVBoxLayout *layout = new QVBoxLayout;
    layout->addSpacing(50);
    layout->addWidget(animationLabel, 0, Qt::AlignCenter);
    layout->addSpacing(20);
    layout->addWidget(textLabel);
    layout->addStretch();
    setLayout(layout);

    // 计时相关：确保至少显示5秒
    m_elapsedTimer = new QElapsedTimer;
    m_elapsedTimer->start();

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, [this]() {
        // 同时满足：加载完成 + 已显示至少5秒
        if (m_loadingFinished && m_elapsedTimer->elapsed() >= 7000) {
            m_loadingAnimation->stop(); // 停止动画
            close();
        }
    });
    m_timer->start(100); // 每100ms检查一次
}

SplashScreen::~SplashScreen()
{
    delete m_timer;
    delete m_elapsedTimer;
    delete m_loadingAnimation;
}

void SplashScreen::finishLoading()
{
    m_loadingFinished = true;
}
