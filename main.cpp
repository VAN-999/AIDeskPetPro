#include "mainwindow.h"
#include "petwidget.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 最后一个窗口关闭时不退出程序（托盘退出用）
    a.setQuitOnLastWindowClosed(false);

    // 创建桌宠（独立悬浮窗）
    PetWidget *pet = new PetWidget();
    pet->show();

    // 创建主窗口（信息面板）
    MainWindow *mainWin = new MainWindow();
    // 不自动显示，等需要时再弹出
    mainWin->setPetWidget(pet);
    // 把桌宠的某个交互和信息面板关联起来
    // 比如双击桌宠时显示/隐藏信息面板
    QObject::connect(pet, &PetWidget::requestInfoPanel, [mainWin]() {
        if (mainWin->isVisible()) {
            mainWin->hide();
        } else {
            mainWin->show();
            mainWin->activateWindow();
        }
    });

    return a.exec();
}