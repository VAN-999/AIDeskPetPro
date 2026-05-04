#include "bubblewidget.h"
#include <QPainter>
#include <QPainterPath>
#include <QVBoxLayout>
#include <QScreen>
#include <QApplication>

BubbleWidget::BubbleWidget(QWidget *parent)
    : QWidget(parent)
    , m_label(new QLabel(this))
    , m_hideTimer(new QTimer(this))
{
    // 无边框、置顶、透明背景
    setWindowFlags(Qt::FramelessWindowHint |
                   Qt::Tool |
                   Qt::WindowStaysOnTopHint);
    setAttribute(Qt::WA_TranslucentBackground);

    // 布局
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(m_label);
    setLayout(layout);

    // 标签样式
    m_label->setStyleSheet("QLabel { color: white; padding: 10px; }");
    m_label->setWordWrap(true);

    // 定时器：到时间后自动隐藏
    m_hideTimer->setSingleShot(true);
    connect(m_hideTimer, &QTimer::timeout, this, &QWidget::hide);
}

void BubbleWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 绘制圆角矩形背景（半透明黑色）
    QPainterPath path;
    path.addRoundedRect(rect(), 10, 10);
    painter.fillPath(path, QColor(0, 0, 0, 200));

    // 可选：画一个小尾巴指向宠物（这里省略，根据宠物位置动态计算更复杂）
}

void BubbleWidget::showBubble(const QString &text, int durationMs)
{
    m_label->setText(text);
    adjustSize();  // 根据内容调整窗口大小

    // 显示在鼠标位置附近（或相对于宠物窗口的位置）
    // 这里简单处理：显示在屏幕中央偏下，你可以改成相对宠物的位置
    QRect screenGeometry = QApplication::primaryScreen()->geometry();
    move(screenGeometry.center() - QPoint(width()/2, height()/2));

    show();
    m_hideTimer->start(durationMs);
}