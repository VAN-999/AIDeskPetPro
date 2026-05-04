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

    connect(infoModule, &InfoModule::requestShow, this, &MainWindow::showWindow);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setPetWidget(PetWidget *pet)
{
    m_petWidget = pet;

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
                             "我在后台陪着你～\\n\\n💡 双击桌宠可以重新打开面板");
    event->ignore();
}