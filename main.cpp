#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 关键：最后一个窗口关闭时不退出程序
    a.setQuitOnLastWindowClosed(false);

    MainWindow w;
    w.resize(450, 650);
    w.show();

    return a.exec();
}