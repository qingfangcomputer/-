#ifndef SPLASHSCREEN_H
#define SPLASHSCREEN_H

#include <QDialog>
#include <QTimer>
#include <QElapsedTimer>
#include <QLabel>
#include <QVBoxLayout>
#include <QMovie>
#include <QScreen> // 新增：用于屏幕居中

class SplashScreen : public QDialog
{
    Q_OBJECT

public:
    explicit SplashScreen(QWidget *parent = nullptr);
    ~SplashScreen() override;

    // 通知加载完成
    void finishLoading();

private:
    QTimer *m_timer;               // 用于检查是否可以关闭
    QElapsedTimer *m_elapsedTimer; // 记录已经显示的时间
    bool m_loadingFinished;        // 加载是否完成的标志
    QMovie *m_loadingAnimation;    // 加载动画
};

#endif // SPLASHSCREEN_H
