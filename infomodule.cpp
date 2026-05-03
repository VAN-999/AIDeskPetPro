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

    // 无边框 + 置顶
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground, false);

    // 让 QTextBrowser 支持打开外部链接
    ui->textNews->setOpenExternalLinks(true);

    // 创建网络管理器
    networkManager = new QNetworkAccessManager(this);
    connect(networkManager, &QNetworkAccessManager::finished,
            this, &InfoModule::onNewsReplyFinished);

    // 设置右键菜单
    setupContextMenu();

    // 设置系统托盘
    setupTrayIcon();

    // 设置定时刷新
    setupAutoRefresh();

    // 任务列表双击删除
    connect(ui->listTasks, &QListWidget::itemDoubleClicked,
            this, [this](QListWidgetItem *item) {
                int row = ui->listTasks->row(item);
                QString taskText = item->text();
                QMessageBox::StandardButton reply;
                reply = QMessageBox::question(this, "删除任务",
                                              "确定要删除这个任务吗？\n\n" + taskText,
                                              QMessageBox::Yes | QMessageBox::No);
                if (reply == QMessageBox::Yes) {
                    delete ui->listTasks->takeItem(row);
                    saveTasksToFile();
                }
            });

    // 加载本地保存的任务
    loadTasksFromFile();
}

// ==================== 析构函数 ====================
InfoModule::~InfoModule()
{
    saveTasksToFile();
    delete ui;
}

// ==================== 关闭事件（隐藏到托盘而不是退出） ====================

// ==================== 关闭事件（隐藏到托盘而不是退出） ====================
// ==================== 关闭事件（测试版） ====================
// ==================== 关闭事件（隐藏到托盘而不是退出） ====================
// ==================== 关闭事件 ====================
void InfoModule::closeEvent(QCloseEvent *event)
{
    // 交给 MainWindow 处理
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

// ==================== 设置右键菜单 ====================
void InfoModule::setupContextMenu()
{
    ui->textNews->setContextMenuPolicy(Qt::CustomContextMenu);

    contextMenu = new QMenu(this);
    actionHitokoto = new QAction("📜 获取一言", this);
    actionNews = new QAction("📰 获取新闻", this);

    contextMenu->addAction(actionHitokoto);
    contextMenu->addAction(actionNews);

    connect(actionHitokoto, &QAction::triggered, this, &InfoModule::onFetchHitokoto);
    connect(actionNews, &QAction::triggered, this, &InfoModule::onFetchNews);

    connect(ui->textNews, &QWidget::customContextMenuRequested,
            this, [this](const QPoint &pos) {
                contextMenu->exec(ui->textNews->mapToGlobal(pos));
            });
}

// ==================== 设置系统托盘 ====================
// ==================== 设置系统托盘 ====================
void InfoModule::setupTrayIcon()
{
    trayIcon = new QSystemTrayIcon(this);

    // 加载你的图片
    QPixmap pixmap("icon.png");
    if (!pixmap.isNull()) {
        trayIcon->setIcon(QIcon(pixmap));
    } else {
        trayIcon->setIcon(style()->standardIcon(QStyle::SP_ComputerIcon));
    }

    trayIcon->setToolTip("🤖 AI 桌宠");

    trayMenu = new QMenu(this);
    trayShowAction = new QAction("显示窗口", this);
    trayQuitAction = new QAction("退出", this);

    trayMenu->addAction(trayShowAction);
    trayMenu->addSeparator();
    trayMenu->addAction(trayQuitAction);

    trayIcon->setContextMenu(trayMenu);

    // 点击「显示窗口」时发送信号
    connect(trayShowAction, &QAction::triggered, this, [this]() {
        emit requestShow();
    });

    connect(trayQuitAction, &QAction::triggered, qApp, &QApplication::quit);

    connect(trayIcon, &QSystemTrayIcon::activated, this, &InfoModule::onTrayIconActivated);

    trayIcon->show();
}
// ==================== 托盘图标激活 ====================
// ==================== 托盘图标激活 ====================
void InfoModule::onTrayIconActivated(QSystemTrayIcon::ActivationReason reason)
{
    if (reason == QSystemTrayIcon::DoubleClick) {
        emit requestShow();
    }
}

// ==================== 设置定时刷新 ====================
void InfoModule::setupAutoRefresh()
{
    autoRefreshTimer = new QTimer(this);
    connect(autoRefreshTimer, &QTimer::timeout, this, &InfoModule::onAutoRefreshNews);
    autoRefreshTimer->start(10 * 60 * 1000);  // 10 分钟
}

// ==================== 定时刷新新闻 ====================
void InfoModule::onAutoRefreshNews()
{
    if (currentMode == MODE_NEWS) {
        fetchNews();
    }
}
// ==================== 右键菜单：获取一言 ====================
void InfoModule::onFetchHitokoto()
{
    currentMode = MODE_HITOKOTO;
    fetchHitokoto();
}

// ==================== 右键菜单：获取新闻 ====================
void InfoModule::onFetchNews()
{
    currentMode = MODE_NEWS;
    fetchNews();
}

// ==================== 获取一言 ====================
void InfoModule::fetchHitokoto()
{
    ui->textNews->setPlainText("📡 正在获取一言...");
    QUrl url("https://v1.hitokoto.cn/");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0");
    networkManager->get(request);
}

// ==================== 获取新闻 RSS ====================
void InfoModule::fetchNews()
{
    ui->textNews->setPlainText("📰 正在获取新闻...");
    QUrl url("http://www.xinhuanet.com/politics/news_politics.xml");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "Mozilla/5.0");
    networkManager->get(request);
}

// ==================== 读取新闻按钮 ====================
void InfoModule::on_btnReadNews_clicked()
{
    if (currentMode == MODE_HITOKOTO) {
        fetchHitokoto();
    } else {
        fetchNews();
    }
}

// ==================== 网络请求完成后的处理 ====================
void InfoModule::onNewsReplyFinished(QNetworkReply *reply)
{
    if (reply->error() != QNetworkReply::NoError) {
        ui->textNews->setPlainText("❌ 网络错误：" + reply->errorString());

        QFile file("news.txt");
        if (!file.exists()) {
            QFile createFile("news.txt");
            if (createFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
                QTextStream out(&createFile);
                out << "🎉 Qt 6.5 发布啦！新功能抢先看~\n";
                out << "🤖 OpenAI 推出新一代 AI 模型\n";
                out << "☀️ 今天天气晴，适合写代码！\n";
                createFile.close();
            }
        }
        if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QTextStream in(&file);
            ui->textNews->setPlainText("⚠️ 网络获取失败，显示本地缓存：\n\n" + in.readAll());
            file.close();
        }

        reply->deleteLater();
        return;
    }

    QByteArray data = reply->readAll();

    if (data.startsWith('{')) {
        parseHitokotoJson(data);
    } else if (data.startsWith('<') || data.startsWith("<?xml")) {
        parseNewsRss(data);
    } else {
        ui->textNews->setPlainText("❌ 未知的数据格式");
    }

    reply->deleteLater();
}

// ==================== 解析一言 JSON ====================
void InfoModule::parseHitokotoJson(const QByteArray &data)
{
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        ui->textNews->setPlainText("❌ 数据格式错误");
        return;
    }

    QJsonObject root = doc.object();
    QString hitokoto = root["hitokoto"].toString();
    QString from = root["from"].toString();

    QString displayText;
    if (!hitokoto.isEmpty()) {
        displayText = "📜 今日一言：\n\n「" + hitokoto + "」";
        if (!from.isEmpty()) {
            displayText += "\n\n—— " + from;
        }
    } else {
        displayText = "⚠️ 未获取到内容";
    }

    ui->textNews->setPlainText(displayText);
}
// ==================== 解析新闻 RSS XML（带链接版） ====================
void InfoModule::parseNewsRss(const QByteArray &data)
{
    QXmlStreamReader xml(data);

    struct NewsItem {
        QString title;
        QString link;
    };

    QList<NewsItem> newsItems;
    QString currentTitle;
    QString currentLink;
    bool inItem = false;

    while (!xml.atEnd() && newsItems.size() < 8) {
        xml.readNext();

        if (xml.isStartElement()) {
            if (xml.name() == QStringLiteral("item")) {
                inItem = true;
                currentTitle.clear();
                currentLink.clear();
            } else if (inItem && xml.name() == QStringLiteral("title")) {
                currentTitle = xml.readElementText().trimmed();
            } else if (inItem && xml.name() == QStringLiteral("link")) {
                currentLink = xml.readElementText().trimmed();
            }
        } else if (xml.isEndElement()) {
            if (xml.name() == QStringLiteral("item")) {
                inItem = false;
                if (!currentTitle.isEmpty() &&
                    !currentTitle.contains("rss", Qt::CaseInsensitive) &&
                    !currentTitle.contains("新华网", Qt::CaseInsensitive) &&
                    !currentTitle.contains("XML")) {
                    NewsItem item;
                    item.title = currentTitle;
                    item.link = currentLink;
                    newsItems.append(item);
                }
            }
        }
    }

    QString displayText;
    if (newsItems.isEmpty()) {
        displayText = "⚠️ 暂无新闻更新，请稍后重试";
        ui->textNews->setPlainText(displayText);
    } else {
        displayText = "<h3>📰 新华网 · 时政新闻</h3><br>";
        for (int i = 0; i < newsItems.size(); ++i) {
            if (!newsItems[i].link.isEmpty()) {
                displayText += QString("<p><b>%1.</b> <a href=\"%2\">%3</a></p><br>")
                .arg(i + 1).arg(newsItems[i].link).arg(newsItems[i].title);
            } else {
                displayText += QString("<p><b>%1.</b> %2</p><br>")
                .arg(i + 1).arg(newsItems[i].title);
            }
        }
        displayText += "<br><p style='color:gray;'>💡 点击标题即可在浏览器中打开新闻</p>";
        ui->textNews->setHtml(displayText);
    }
}

// ==================== 模拟收信按钮 ====================
void InfoModule::on_btnReceiveLetter_clicked()
{
    QString currentTime = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString message = QString("[%1] 📬 你有一封新邮件！\n来自：队友A\n内容：桌宠功能已完成，请查收~")
                          .arg(currentTime);

    ui->textNews->setPlainText(message);
}

// ==================== 添加任务按钮 ====================
void InfoModule::on_btnAddTask_clicked()
{
    QString task = ui->lineEditTask->text().trimmed();

    if (task.isEmpty()) {
        QMessageBox::information(this, "提示", "请输入任务内容");
        return;
    }

    QString timeStamp = QDateTime::currentDateTime().toString("MM-dd hh:mm");
    QString taskItem = QString("[%1] %2").arg(timeStamp, task);

    ui->listTasks->addItem(taskItem);
    ui->lineEditTask->clear();
    ui->lineEditTask->setFocus();

    saveTasksToFile();
}
// ==================== 保存任务到文件 ====================
void InfoModule::saveTasksToFile()
{
    QFile file("tasks.txt");
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        for (int i = 0; i < ui->listTasks->count(); ++i) {
            out << ui->listTasks->item(i)->text() << "\n";
        }
        file.close();
    }
}

// ==================== 从文件加载任务 ====================
void InfoModule::loadTasksFromFile()
{
    QFile file("tasks.txt");
    if (file.exists() && file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QString line = in.readLine();
            if (!line.isEmpty()) {
                ui->listTasks->addItem(line);
            }
        }
        file.close();
    }
}