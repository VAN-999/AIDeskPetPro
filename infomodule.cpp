#include "infomodule.h"
#include "ui_infomodule.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrl>
#include <QXmlStreamReader>
#include <QDesktopServices>
#include <QMouseEvent>
#include <QApplication>
#include <QCloseEvent>
#include <QPainter>
#include <QStyle>

// ==================== 构造函数 ====================
InfoModule::InfoModule(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::InfoModule)
    , currentMode(MODE_HITOKOTO)
{
    ui->setupUi(this);

    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground, false);

    ui->textNews->setOpenExternalLinks(true);

    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished,
            this, &InfoModule::onNewsReplyFinished);

    setupContextMenu();
    setupTrayIcon();
    setupAutoRefresh();

    connect(ui->listTasks, &QListWidget::itemDoubleClicked,
            this, [this](QListWidgetItem *item) {
                int row = ui->listTasks->row(item);
                QString taskText = item->text();
                QMessageBox::StandardButton reply;
                reply = QMessageBox::question(this, "删除任务",
                                              "确定要删除吗？\n\n" + taskText,
                                              QMessageBox::Yes | QMessageBox::No);
                if (reply == QMessageBox::Yes) {
                    delete ui->listTasks->takeItem(row);
                    saveTasksToFile();
                }
            });

    loadTasksFromFile();
    loadPrefs();

    // 创建 AI 管理器
    aiManager = new AIManager(this);
    connect(aiManager, &AIManager::taskBreakdownReady, this, &InfoModule::onAiBreakdownReady);
    connect(aiManager, &AIManager::answerReady, this, &InfoModule::onAiAnswerReady);
    connect(aiManager, &AIManager::planReady, this, &InfoModule::onAiPlanReady);
}

// ==================== 析构函数 ====================
InfoModule::~InfoModule()
{
    saveTasksToFile();
    delete ui;
}

// ==================== 关闭事件 ====================
void InfoModule::closeEvent(QCloseEvent *event)
{
    event->accept();
}

// ==================== 无边框拖动 ====================
void InfoModule::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        dragPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
        event->accept();
    }
}

void InfoModule::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton) {
        move(event->globalPosition().toPoint() - dragPosition);
        event->accept();
    }
}

// ==================== 右键菜单 ====================
void InfoModule::setupContextMenu()
{
    ui->textNews->setContextMenuPolicy(Qt::CustomContextMenu);
    contextMenu = new QMenu(this);
    actionHitokoto = new QAction("一言", this);
    actionNews = new QAction("新闻", this);
    contextMenu->addAction(actionHitokoto);
    contextMenu->addAction(actionNews);
    connect(actionHitokoto, &QAction::triggered, this, &InfoModule::onFetchHitokoto);
    connect(actionNews, &QAction::triggered, this, &InfoModule::onFetchNews);
    connect(ui->textNews, &QWidget::customContextMenuRequested,
            this, [this](const QPoint &pos) {
                contextMenu->exec(ui->textNews->mapToGlobal(pos));
            });
}

// ==================== 系统托盘 ====================
void InfoModule::setupTrayIcon()
{
    trayIcon = new QSystemTrayIcon(this);
    QPixmap pixmap("icon.png");
    if (!pixmap.isNull()) {
        trayIcon->setIcon(QIcon(pixmap));
    } else {
        trayIcon->setIcon(style()->standardIcon(QStyle::SP_ComputerIcon));
    }
    trayIcon->setToolTip("AI Desk Pet");
    trayMenu = new QMenu(this);
    trayShowAction = new QAction("Show", this);
    trayQuitAction = new QAction("Quit", this);
    trayMenu->addAction(trayShowAction);
    trayMenu->addSeparator();
    trayMenu->addAction(trayQuitAction);
    trayIcon->setContextMenu(trayMenu);
    connect(trayShowAction, &QAction::triggered, this, [this]() { emit requestShow(); });
    connect(trayQuitAction, &QAction::triggered, qApp, &QApplication::quit);
    connect(trayIcon, &QSystemTrayIcon::activated, this, &InfoModule::onTrayIconActivated);
    trayIcon->show();
}

void InfoModule::onTrayIconActivated(QSystemTrayIcon::ActivationReason reason)
{
    if (reason == QSystemTrayIcon::DoubleClick) emit requestShow();
}

// ========定时刷新 ====================
void InfoModule::setupAutoRefresh()
{
    autoRefreshTimer = new QTimer(this);
    connect(autoRefreshTimer, &QTimer::timeout, this, &InfoModule::onAutoRefreshNews);
    autoRefreshTimer->start(10 * 60 * 1000);
}

void InfoModule::onAutoRefreshNews()
{
    if (currentMode == MODE_NEWS) fetchNews();
}

// ==================== 按钮 ====================
void InfoModule::on_btnReadNews_clicked()
{
    if (currentMode == MODE_HITOKOTO) fetchHitokoto();
    else fetchNews();
}

void InfoModule::on_btnReceiveLetter_clicked()
{
    QString currentTime = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString message = QString("[%1] New message from partner!").arg(currentTime);
    ui->textNews->setPlainText(message);
}

void InfoModule::on_btnAddTask_clicked()
{
    QString task = ui->lineEditTask->text().trimmed();
    if (task.isEmpty()) { QMessageBox::information(this, "提示", "请输入任务"); return; }
    QString timeStamp = QDateTime::currentDateTime().toString("MM-dd hh:mm");
    ui->listTasks->addItem(QString("[%1] %2").arg(timeStamp, task));
    ui->lineEditTask->clear();
    ui->lineEditTask->setFocus();
    saveTasksToFile();
}

// ==================== 网络 ====================
void InfoModule::onFetchHitokoto() { currentMode = MODE_HITOKOTO; fetchHitokoto(); }
void InfoModule::onFetchNews() { currentMode = MODE_NEWS; fetchNews(); }

void InfoModule::fetchHitokoto()
{
    ui->textNews->setPlainText("Loading...");
    QUrl url("https://v1.hitokoto.cn/");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0");
    networkManager->get(request);
}

void InfoModule::fetchNews()
{
    ui->textNews->setPlainText("Loading news...");
    QUrl url("http://www.xinhuanet.com/politics/news_politics.xml");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0");
    networkManager->get(request);
}

void InfoModule::onNewsReplyFinished(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        ui->textNews->setPlainText("Network error: " + reply->errorString());
        reply->deleteLater();
        return;
    }

    QByteArray data = reply->readAll();
    if (data.startsWith('{')) parseHitokotoJson(data);
    else if (data.startsWith('<') || data.startsWith("<?xml")) parseNewsRss(data);
    reply->deleteLater();
}

void InfoModule::parseHitokotoJson(const QByteArray &data)
{
    QJsonDocument doc = QJsonDocument::fromJson(data);
    QJsonObject root = doc.object();
    QString hitokoto = root["hitokoto"].toString();
    QString from = root["from"].toString();
    QString displayText = hitokoto;
    if (!from.isEmpty()) displayText += "\n-- " + from;
    ui->textNews->setPlainText(displayText);
}

void InfoModule::parseNewsRss(const QByteArray &data)
{
    QXmlStreamReader xml(data);
    struct NewsItem { QString title; QString link; };
    QList<NewsItem> newsItems;
    QString currentTitle, currentLink;
    bool inItem = false;

    while (!xml.atEnd() && newsItems.size() < 8) {
        xml.readNext();
        if (xml.isStartElement()) {
            if (xml.name() == QStringLiteral("item")) { inItem = true; currentTitle.clear(); currentLink.clear(); }
            else if (inItem && xml.name() == QStringLiteral("title")) currentTitle = xml.readElementText().trimmed();
            else if (inItem && xml.name() == QStringLiteral("link")) currentLink = xml.readElementText().trimmed();
        } else if (xml.isEndElement() && xml.name() == QStringLiteral("item")) {
            inItem = false;
            if (!currentTitle.isEmpty() && !currentTitle.contains("rss", Qt::CaseInsensitive) && !currentTitle.contains("新华网", Qt::CaseInsensitive)) {
                NewsItem item; item.title = currentTitle; item.link = currentLink; newsItems.append(item);
            }
        }
    }

    QString displayText;
    if (newsItems.isEmpty()) {
        displayText = "No news";
        ui->textNews->setPlainText(displayText);
    } else {
        displayText = "<h3>News</h3><br>";
        for (int i = 0; i < newsItems.size(); ++i) {
            if (!newsItems[i].link.isEmpty())
                displayText += QString("<p><b>%1.</b> <a href=\"%2\">%3</a></p><br>").arg(i+1).arg(newsItems[i].link).arg(newsItems[i].title);
            else
                displayText += QString("<p><b>%1.</b> %2</p><br>").arg(i+1).arg(newsItems[i].title);
        }
        ui->textNews->setHtml(displayText);
    }
}

// ==================== 文件读写 ====================
void InfoModule::saveTasksToFile()
{
    QFile file("tasks.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        for (int i = 0; i < ui->listTasks->count(); ++i)
            out << ui->listTasks->item(i)->text() << "\n";
        file.close();
    }
}

void InfoModule::loadTasksFromFile()
{
    QFile file("tasks.txt");
    if (file.exists() && file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine();
            if (!line.isEmpty()) ui->listTasks->addItem(line);
        }
        file.close();
    }
}

// ==================== AI 功能 ====================
void InfoModule::on_btnAiBreakdown_clicked()
{
    QString task = ui->lineEditTask->text().trimmed();
    if (task.isEmpty()) { QMessageBox::information(this, "提示", "请先输入任务"); return; }
    ui->textNews->setPlainText("AI working...");
    aiManager->breakDownTask(task);
}

void InfoModule::onAiBreakdownReady(const QStringList &steps)
{
    for (const QString &step : steps) {
        QString timeStamp = QDateTime::currentDateTime().toString("MM-dd hh:mm");
        ui->listTasks->addItem(QString("[%1] %2").arg(timeStamp, step));
    }
    saveTasksToFile();
    ui->textNews->setPlainText("Done!");
}

void InfoModule::on_btnAiAsk_clicked()
{
    QString question = ui->lineEditTask->text().trimmed();
    if (question.isEmpty()) { QMessageBox::information(this, "提示", "请先输入问题"); return; }
    ui->textNews->setPlainText("AI thinking...");
    aiManager->askQuestion(question);
}

void InfoModule::onAiAnswerReady(const QString &answer)
{
    ui->textNews->setPlainText("AI: " + answer);
}

void InfoModule::on_btnAiPlan_clicked()
{
    QStringList tasks;
    for (int i = 0; i < ui->listTasks->count(); ++i)
        tasks.append(ui->listTasks->item(i)->text());
    if (tasks.isEmpty()) { QMessageBox::information(this, "提示", "No tasks"); return; }
    ui->textNews->setPlainText("AI planning...");
    aiManager->generatePlan(tasks);
}

void InfoModule::onAiPlanReady(const QString &plan)
{
    ui->textNews->setPlainText("Plan:\n" + plan);
}
// ==================== 保存偏好 ====================
void InfoModule::on_btnSavePrefs_clicked()
{
    savePrefs();
    QMessageBox::information(this, "OK", "Preferences saved!");
}

void InfoModule::savePrefs()
{
    QFile file("prefs.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        out << "学习时段:" << ui->editStudyTime->text() << "\n";
        out << "专注时长:" << ui->editFocusTime->text() << "\n";
        out << "薄弱科目:" << ui->editWeakSubject->text() << "\n";
        file.close();
    }
}

void InfoModule::loadPrefs()
{
    QFile file("prefs.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine();
            if (line.startsWith("学习时段:")) ui->editStudyTime->setText(line.mid(5));
            else if (line.startsWith("专注时长:")) ui->editFocusTime->setText(line.mid(5));
            else if (line.startsWith("薄弱科目:")) ui->editWeakSubject->setText(line.mid(5));
        }
        file.close();
    }
}
// ==================== 拖延检测 ====================
void InfoModule::on_btnCheckDelay_clicked()
{
    delayCount = 0;
    checkDelay();
    if (delayCount > 0) {
        QMessageBox::StandardButton reply;
        reply = QMessageBox::warning(this, "拖延提醒",
                                     QString("你有 %1 个任务超过 2 天！\n要 AI 重新规划吗？").arg(delayCount),
                                     QMessageBox::Yes | QMessageBox::No);
        if (reply == QMessageBox::Yes) {
            QStringList delayTasks;
            for (int i = 0; i < ui->listTasks->count(); ++i) {
                if (ui->listTasks->item(i)->foreground() == Qt::red) {
                    delayTasks.append(ui->listTasks->item(i)->text());
                }
            }
            aiManager->replanDelay(delayTasks);
        }
    } else {
        QMessageBox::information(this, "OK", "没有拖延任务！");
    }
}

void InfoModule::checkDelay()
{
    delayCount = 0;
    QDateTime now = QDateTime::currentDateTime();

    for (int i = 0; i < ui->listTasks->count(); ++i) {
        QString text = ui->listTasks->item(i)->text();

        // 解析日期：取 [MM-dd 开头的内容
        if (text.startsWith('[')) {
            QString dateStr = text.mid(1, 5);  // 取 "04-02"
            QDateTime taskDate = QDateTime::fromString(dateStr + "-2026", "MM-dd-yyyy");

            if (taskDate.isValid() && taskDate.daysTo(now) > 2) {
                ui->listTasks->item(i)->setForeground(Qt::red);
                delayCount++;
            }
        }
    }
}