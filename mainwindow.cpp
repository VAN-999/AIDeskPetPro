#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QCloseEvent>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("🤖 AI 桌宠");

    infoModule = new InfoModule(this);
    setCentralWidget(infoModule);
    resize(500, 600);

    // 连接信号：当 InfoModule 请求显示时，显示 MainWindow
    connect(infoModule, &InfoModule::requestShow, this, &MainWindow::showWindow);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ==================== 显示窗口 ====================
void MainWindow::showWindow()
{
    show();
    activateWindow();
}

// ==================== 关闭事件（隐藏整个窗口） ====================
void MainWindow::closeEvent(QCloseEvent *event)
{
    hide();
    QMessageBox::information(nullptr, "🤖 AI 桌宠",
                             "我在后台陪着你～\n\n💡 双击右下角小鸟图标可以重新打开窗口");
    event->ignore();
}