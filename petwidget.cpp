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
    //, m_animationTimer(new QTimer(this))
    //, m_currentFrameIndex(0)
    , m_dragging(false)
    , m_isPlaying(false)
    , m_trayIcon(nullptr)
    , m_trayMenu(nullptr)
    , m_quitAction(nullptr)
    , m_bubble(new BubbleWidget(nullptr))
{
    initUI();
    initAnimation();
    //createTrayIcon();

    //m_animationTimer->start(100);
    //connect(m_animationTimer, &QTimer::timeout, this, &PetWidget::updateAnimation);

    setFocusPolicy(Qt::StrongFocus);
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
    //GIF
    m_imageLabel = new QLabel(this);
    m_imageLabel->setGeometry(0, 0, width(), height());
    m_imageLabel->setScaledContents(false);
    m_imageLabel->setAttribute(Qt::WA_TranslucentBackground);
    m_imageLabel->setStyleSheet("background: transparent;");
    // 字幕标签（放在 GIF 下方）
    m_subtitleLabel = new QLabel(this);
    m_subtitleLabel->setGeometry(0, height() - 30, width(), 30);  // 底部 30 像素
    m_subtitleLabel->setAlignment(Qt::AlignCenter);
    m_subtitleLabel->setStyleSheet("color: white; background: rgba(0,0,0,150); font-size: 14px;");
    m_subtitleLabel->hide();  // 默认隐藏
}

void PetWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragStartPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
        m_dragging = true;
        m_movie->start();
        // 等动画播完，回到第一帧并停止
        // 用单次定时器，时长 = GIF 总帧数 × 帧间隔
        int totalDuration = m_movie->frameCount() * m_movie->nextFrameDelay();
        QTimer::singleShot(totalDuration, this, [this]() {
            m_movie->stop();
            m_movie->jumpToFrame(0);
        });
        event->accept();
    }
}

void PetWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (m_dragging && (event->buttons() & Qt::LeftButton)) {
        // 移动超过一定距离才标记为拖动（防止手抖误判）
        QPoint diff = event->globalPosition().toPoint() - m_dragStartPosition - frameGeometry().topLeft();
        if (diff.manhattanLength() > 3) {
            m_dragging = true;
        }
        move(event->globalPosition().toPoint() - m_dragStartPosition);
        event->accept();
    }
}

void PetWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        // 判断是单击（没有拖动）且不在播放中
        if (!m_dragging && !m_isPlaying) {
            m_isPlaying = true;
            m_movie->start();
            int totalDuration = m_movie->frameCount() * m_movie->nextFrameDelay();
            QTimer::singleShot(totalDuration, this, [this]() {
                m_movie->stop();
                m_movie->jumpToFrame(0);
                m_isPlaying = false;
            });
        }

        m_dragging = false;
        event->accept();
    }
}

// ========== 修改点 1：双击只说话，不退出 ==========
void PetWidget::mouseDoubleClickEvent(QMouseEvent *event)
{
    showSpeechBubble("需要我帮忙吗？");
    QWidget::mouseDoubleClickEvent(event);
}

void PetWidget::contextMenuEvent(QContextMenuEvent *event)
{
    emit requestInfoPanel();
    event->accept();
}

// ========== 修改点 2：增加 ESC 键退出 ==========
void PetWidget::keyPressEvent(QKeyEvent *event)
{
    // ESC 键退出
    if (event->key() == Qt::Key_Escape) {
        qApp->quit();
        return;
    }

    // 保留 Ctrl+Q 作为备用
    if (event->modifiers() == Qt::ControlModifier && event->key() == Qt::Key_Q) {
        qApp->quit();
    }

    QWidget::keyPressEvent(event);
}

void PetWidget::showSpeechBubble(const QString &text)
{
    QPoint globalPos = mapToGlobal(QPoint(width(), 0));
    m_bubble->showBubble(text, 3000);  // 显示3秒
    m_bubble->move(globalPos);// 移动到宠物旁边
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

    // 加载你的 GIF（根据实际情况修改路径）
    m_movie->setFileName(":/pet/yes_sir_started.gif");  // 如果用资源文件
    // m_movie->setFileName("yes_sir_started.gif");     // 如果用相对路径

    // 设置缓存模式，播放更流畅
    m_movie->setCacheMode(QMovie::CacheNone);
    m_movie->setSpeed(150);
    // 将动画绑定到显示标签
    m_imageLabel->setMovie(m_movie);

    // 开始播放
    m_movie->jumpToFrame(0);
    //m_movie->start();

    // 根据GIF原始尺寸调整窗口大小（可选）
    QSize gifSize = m_movie->frameRect().size();
    if (!gifSize.isEmpty()) {
        resize(gifSize);
        m_imageLabel->resize(gifSize);
        m_subtitleLabel->setGeometry(0,gifSize.height()-30,gifSize.width(),30);
    }
}