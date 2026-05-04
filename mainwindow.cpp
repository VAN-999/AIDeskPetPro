#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "petwidget.h"
#include <QCloseEvent>
#include <QMessageBox>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_petWidget(nullptr)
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

void MainWindow::setPetWidget(PetWidget *pet)
{
    m_petWidget = pet;

    // 拿到 InfoModule 里的添加任务按钮
    QPushButton *btnAddTask = infoModule->findChild<QPushButton*>("btnAddTask");
    if (btnAddTask && m_petWidget) {
        connect(btnAddTask, &QPushButton::clicked, [this]() {
            m_petWidget->playTaskFeedback();
        });
    }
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
                             "我在后台陪着你～\n\n💡 双击右下角小鸟图标可以重新打开窗口");
    event->ignore();
}