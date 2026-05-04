#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QCloseEvent>
#include "infomodule.h"

class PetWidget;  // 前向声明

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void setPetWidget(PetWidget *pet);

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void showWindow();

private:
    Ui::MainWindow *ui;
    InfoModule *infoModule;
    PetWidget *m_petWidget;
};

#endif // MAINWINDOW_H