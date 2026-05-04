#ifndef AIMANAGER_H
#define AIMANAGER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QRegularExpression>

class AIManager : public QObject
{
    Q_OBJECT

public:
    explicit AIManager(QObject *parent = nullptr);

    void breakDownTask(const QString &task);
    void askQuestion(const QString &question);
    void generatePlan(const QStringList &tasks);
    void replanDelay(const QStringList &tasks);

signals:
    void taskBreakdownReady(const QStringList &steps);
    void answerReady(const QString &answer);
    void planReady(const QString &plan);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *manager;
    QString apiKey;
    QString pendingRequestType;

    void sendRequest(const QString &userMessage);
    QString loadApiKey();
    QString loadUserPrefs();
};

#endif // AIMANAGER_H