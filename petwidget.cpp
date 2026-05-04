#include "petwidget.h"
#include <QApplication>
#include <QMouseEvent>
#include <QContextMenuEvent>
#include <QToolTip>
#include <QPainter>
#include <QKeyEvent>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include <QMovie>
#include <QTimer>

PetWidget::PetWidget(QWidget *parent)
    : QWidget(parent)
    , m_imageLabel(new QLabel(this))
    , m_dragging(false)
    , m_isPlaying(false)
    , m_trayIcon(nullptr)
    , m_trayMenu(nullptr)
    , m_quitAction(nullptr)
    , m_isClick(false)
    , m_bubble(new BubbleWidget(nullptr))
{
    initUI();
    initAnimation();
    m_isToolbarMode = false;
    setFocusPolicy(Qt::StrongFocus);
    m_defaultGif = ":/pet/yes_sir_started.gif";
    m_toolbarGif = ":/pet/your_toolbar_gif.gif";
    m_taskFeedbackGif = ":/pet/pet_task.gif";
}

PetWidget::~PetWidget()
{
}

void PetWidget::initUI()
{
    setWindowFlags(Qt::FramelessWindowHint |
                   Qt::WindowStaysOnTopHint |
                   Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);

    resize(200, 200);

    m_imageLabel->setGeometry(0, 0, width(), height());
    m_imageLabel->setScaledContents(false);
    m_imageLabel->setAttribute(Qt::WA_TranslucentBackground);
    m_imageLabel->setStyleSheet("background: transparent;");

    m_subtitleLabel = new QLabel(this);
    m_subtitleLabel->setGeometry(0, height() - 30, width(), 30);
    m_subtitleLabel->setAlignment(Qt::AlignCenter);
    m_subtitleLabel->setStyleSheet("color: white; background: rgba(0,0,0,150); font-size: 14px;");
    m_subtitleLabel->hide();
}

void PetWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragStartPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
        m_dragging = false;
        m_isClick = true;
        event->accept();
    }
}

void PetWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (event->buttons() & Qt::LeftButton) {
        QPoint diff = event->globalPosition().toPoint() - m_dragStartPosition - frameGeometry().topLeft();
        if (diff.manhattanLength() > 3) {
            m_dragging = true;
            m_isClick = false;
        }
        move(event->globalPosition().toPoint() - m_dragStartPosition);
        event->accept();
    }
}

void PetWidget::mouseReleaseEvent(QMouseEvent *event)
{
    // ========== 右键：切换GIF + 呼出工具栏 ==========
    if (event->button() == Qt::RightButton) {
        if (!m_dragging) {
            if (!m_isToolbarMode) {
                switchGif(m_toolbarGif);
                m_movie->start();
                int totalDuration = m_movie->frameCount() * m_movie->nextFrameDelay();
                QTimer::singleShot(totalDuration, this, [this]() {
                    m_movie->stop();
                });
                m_isToolbarMode = true;
            } else {
                switchGif(m_defaultGif);
                m_isToolbarMode = false;
            }
            emit requestInfoPanel();
        }
        m_dragging = false;
        m_isClick = false;
        event->accept();
        return;
    }

    // ========== 左键：工具栏模式下不响应 ==========
    if (event->button() == Qt::LeftButton) {
        if (!m_dragging && !m_isPlaying && !m_isToolbarMode) {
            m_isPlaying = true;

            m_movie->start();
            int totalDuration = m_movie->frameCount() * m_movie->nextFrameDelay();
            QTimer::singleShot(totalDuration, this, [this]() {
                m_movie->stop();
                m_movie->jumpToFrame(0);
                m_isPlaying = false;
            });

            showSpeechBubble("右键可以呼出工具栏哦～");
        }
        m_dragging = false;
        m_isClick = false;
        event->accept();
    }
}

void PetWidget::mouseDoubleClickEvent(QMouseEvent *event)
{
    showSpeechBubble("需要我帮忙吗？");
    QWidget::mouseDoubleClickEvent(event);
}

void PetWidget::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        qApp->quit();
        return;
    }
    if (event->modifiers() == Qt::ControlModifier && event->key() == Qt::Key_Q) {
        qApp->quit();
    }
    QWidget::keyPressEvent(event);
}

void PetWidget::showSpeechBubble(const QString &text)
{
    QPoint globalPos = mapToGlobal(QPoint(width(), 0));
    m_bubble->showBubble(text, 3000);
    m_bubble->move(globalPos);
}

void PetWidget::createTrayIcon()
{
    m_trayIcon = new QSystemTrayIcon(this);
    m_trayIcon->setIcon(QIcon::fromTheme("face-smile"));
    m_trayIcon->setToolTip("桌宠助手 - 右键退出");
    m_trayMenu = new QMenu(this);
    m_quitAction = new QAction("退出", this);
    connect(m_quitAction, &QAction::triggered, qApp, &QApplication::quit);
    m_trayMenu->addAction(m_quitAction);
    m_trayIcon->setContextMenu(m_trayMenu);
    m_trayIcon->show();
}

void PetWidget::initAnimation()
{
    m_movie = new QMovie(this);
    m_movie->setFileName(":/pet/yes_sir_started.gif");
    m_movie->setCacheMode(QMovie::CacheNone);
    m_movie->setSpeed(150);
    m_imageLabel->setMovie(m_movie);
    m_movie->jumpToFrame(0);

    QSize gifSize = m_movie->frameRect().size();
    if (!gifSize.isEmpty()) {
        resize(gifSize);
        m_imageLabel->resize(gifSize);
        m_subtitleLabel->setGeometry(0, gifSize.height() - 30, gifSize.width(), 30);
    }
}

void PetWidget::switchGif(const QString &gifPath)
{
    m_isPlaying = true;

    m_movie->stop();
    m_movie->setFileName(gifPath);
    m_movie->setCacheMode(QMovie::CacheNone);

    // 判断是切到工具栏GIF还是默认GIF
    if (gifPath == m_toolbarGif) {
        // 切到工具栏GIF：只跳到第一帧预备，不强制显示
        m_movie->jumpToFrame(0);
    } else {
        // 切回默认GIF：直接显示第一帧（待机状态）
        m_movie->jumpToFrame(0);
    }

    QApplication::processEvents();
    QApplication::processEvents();

    QSize gifSize = m_movie->frameRect().size();
    if (!gifSize.isEmpty()) {
        resize(gifSize);
        m_imageLabel->resize(gifSize);
        m_subtitleLabel->setGeometry(0, gifSize.height() - 30, gifSize.width(), 30);
    }

    m_imageLabel->update();
    QApplication::processEvents();

    m_isPlaying = false;
}

void PetWidget::playTaskFeedback()
{
    if (m_isPlaying) return;  // 正在播放就不重复触发

    m_isPlaying = true;

    // 切到任务反馈 GIF
    switchGif(m_taskFeedbackGif);

    // 播放一次
    m_movie->start();
    int totalDuration = m_movie->frameCount() * m_movie->nextFrameDelay();
    QTimer::singleShot(totalDuration, this, [this]() {
        m_movie->stop();
        m_movie->jumpToFrame(0);
        m_isPlaying = false;
    });
}