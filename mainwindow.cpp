#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QThread> // 仅用于模拟加载延迟

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// 模拟加载过程，可以替换为实际的文件拉取逻辑
bool MainWindow::loadApplicationData()
{
    // 这里添加实际的加载逻辑（从网站拉取文件等）
    // 模拟网络请求延迟，实际使用时替换为真实代码
    QThread::sleep(7); // 模拟3秒加载时间
    return true;
}
