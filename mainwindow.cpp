#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QCloseEvent>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("🤖 AI 桌宠 · 信息面板");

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

void MainWindow::showWindow()
{
    show();
    activateWindow();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    hide();
    QMessageBox::information(nullptr, "🤖 AI 桌宠",
                             "我在后台陪着你～\n\n💡 双击桌宠可以重新打开面板");
    event->ignore();
}