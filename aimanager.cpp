#include "AIManager.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QFile>
#include <QTextStream>

AIManager::AIManager(QObject *parent)
    : QObject(parent)
{
    manager = new QNetworkAccessManager(this);
    connect(manager, &QNetworkAccessManager::finished,
            this, &AIManager::onReplyFinished);

    apiKey = loadApiKey();
}

QString AIManager::loadApiKey()
{
    QFile file("apikey.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString key = in.readAll().trimmed();
        file.close();
        return key;
    }
    return "";
}

void AIManager::sendRequest(const QString &userMessage)
{
    QUrl url("https://api.deepseek.com/chat/completions");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // 认证头
    QByteArray authHeaderValue = "Bearer " + apiKey.toUtf8();
    request.setRawHeader("Authorization", authHeaderValue);

    QJsonObject body;
    body["model"] = "deepseek-chat";
    body["temperature"] = 0.7;
    body["max_tokens"] = 1000;

    QJsonArray messages;

    QJsonObject systemMsg;
    systemMsg["role"] = "system";
    systemMsg["content"] = QString(
                               "你是一个学习助手。%1"
                               "回答要简洁、具体、可直接执行。").arg(loadUserPrefs());

    QJsonObject userMsg;
    userMsg["role"] = "user";
    userMsg["content"] = userMessage;

    messages.append(systemMsg);
    messages.append(userMsg);
    body["messages"] = messages;

    QJsonDocument doc(body);
    manager->post(request, doc.toJson());
}

void AIManager::onReplyFinished(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        QString errorMsg = "AI error: " + reply->errorString();
        if (pendingRequestType == "breakdown")
            emit taskBreakdownReady({errorMsg});
        else if (pendingRequestType == "question")
            emit answerReady(errorMsg);
        else if (pendingRequestType == "plan")
            emit planReady(errorMsg);
        reply->deleteLater();
        return;
    }

    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonObject root = doc.object();
    QJsonArray choices = root["choices"].toArray();

    QString content;
    if (!choices.isEmpty()) {
        content = choices[0].toObject()["message"].toObject()["content"].toString();
    }

    if (pendingRequestType == "breakdown") {
        QStringList steps;
        QStringList lines = content.split('\n');
        for (const QString &line : lines) {
            QString trimmed = line.trimmed();
            if (!trimmed.isEmpty() && (trimmed.startsWith('-') ||
                                       trimmed.startsWith('1') || trimmed.startsWith('2') ||
                                       trimmed.startsWith('3'))) {
                QString step = trimmed;
                step.remove(QRegularExpression("^[0-9\\-\\.\\s]+"));
                if (!step.isEmpty()) steps.append(step);
            }
        }
        if (steps.isEmpty()) steps.append(content);
        emit taskBreakdownReady(steps);
    }
    else if (pendingRequestType == "question") {
        emit answerReady(content);
    }
    else if (pendingRequestType == "plan") {
        emit planReady(content);
    }

    reply->deleteLater();
}

void AIManager::breakDownTask(const QString &task)
{
    pendingRequestType = "breakdown";
    QString prompt = QString(
                         "请把以下学习任务拆解成 3-5 个具体可执行的小步骤，"
                         "每步骤用一行列出，前面加编号。每个步骤 30-40 分钟。\n\n任务：%1").arg(task);
    sendRequest(prompt);
}

void AIManager::askQuestion(const QString &question)
{
    pendingRequestType = "question";
    QString prompt = QString(
                         "你是一个耐心的大学课程辅导老师。请用通俗易懂的语言回答下面的问题。\n\n问题：%1").arg(question);
    sendRequest(prompt);
}

void AIManager::generatePlan(const QStringList &tasks)
{
    pendingRequestType = "plan";
    QString taskList = tasks.join("\n- ");
    QString prompt = QString(
                         "现在是晚上，用户有以下任务：\n- %1\n\n"
                         "请规划明天的学习计划：每40分钟学习后休息10分钟，"
                         "难的任务放晚上，给出具体时间安排。").arg(taskList);
    sendRequest(prompt);
}
QString AIManager::loadUserPrefs()
{
    QFile prefsFile("prefs.txt");
    if (prefsFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return "用户偏好：" + prefsFile.readAll();
    }
    return "";
}
void AIManager::replanDelay(const QStringList &tasks)
{
    pendingRequestType = "plan";
    QString taskList = tasks.join("\n- ");
    QString prompt = QString(
                         "用户有拖延的任务：\n- %1\n\n"
                         "请强制重新规划，拆成更小的步骤（每个5-10分钟），并给鼓励的话。").arg(taskList);
    sendRequest(prompt);
}