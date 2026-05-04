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
#include "AIManager.h"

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
    void on_btnAiBreakdown_clicked();
    void on_btnAiAsk_clicked();
    void on_btnAiPlan_clicked();
    void onAiBreakdownReady(const QStringList &steps);
    void onAiAnswerReady(const QString &answer);
    void onAiPlanReady(const QString &plan);
    void on_btnSavePrefs_clicked();
    void on_btnCheckDelay_clicked();

private:
    Ui::InfoModule *ui;
    QNetworkAccessManager *networkManager;
    AIManager *aiManager;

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
    void savePrefs();
    void loadPrefs();
    void checkDelay();
    int delayCount = 0;
};

#endif // INFOMODULE_H