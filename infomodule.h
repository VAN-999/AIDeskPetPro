#ifndef INFOMODULE_H
#define INFOMODULE_H

#include <QWidget>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QMenu>
#include <QAction>
#include <QListWidgetItem>
#include <QSystemTrayIcon>
#include <QTimer>
#include <QCloseEvent>

namespace Ui {
class InfoModule;
}

class InfoModule : public QWidget
{
    Q_OBJECT

public:
    explicit InfoModule(QWidget *parent = nullptr);
    ~InfoModule();

signals:
    void requestShow();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private slots:
    void on_btnReadNews_clicked();
    void on_btnReceiveLetter_clicked();
    void on_btnAddTask_clicked();
    void onNewsReplyFinished(QNetworkReply *reply);
    void onFetchHitokoto();
    void onFetchNews();
    void onTrayIconActivated(QSystemTrayIcon::ActivationReason reason);
    void onAutoRefreshNews();

private:
    Ui::InfoModule *ui;
    QNetworkAccessManager *networkManager;

    QMenu *contextMenu;
    QAction *actionHitokoto;
    QAction *actionNews;

    enum FetchMode { MODE_HITOKOTO, MODE_NEWS };
    FetchMode currentMode;

    QPoint dragPosition;

    QSystemTrayIcon *trayIcon;
    QMenu *trayMenu;
    QAction *trayShowAction;
    QAction *trayQuitAction;

    QTimer *autoRefreshTimer;

    void setupContextMenu();
    void setupTrayIcon();
    void setupAutoRefresh();
    void fetchHitokoto();
    void fetchNews();
    void parseHitokotoJson(const QByteArray &data);
    void parseNewsRss(const QByteArray &data);
    void saveTasksToFile();
    void loadTasksFromFile();
};

#endif // INFOMODULE_H