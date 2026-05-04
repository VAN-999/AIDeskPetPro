#ifndef BUBBLEWIDGET_H
#define BUBBLEWIDGET_H

#include <QWidget>
#include <QTimer>
#include <QLabel>

class BubbleWidget : public QWidget
{
    Q_OBJECT
public:
    explicit BubbleWidget(QWidget *parent = nullptr);

    // 显示气泡，指定文本和显示时长（毫秒）
    void showBubble(const QString &text, int durationMs = 3000);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QLabel *m_label;
    QTimer *m_hideTimer;
};

#endif // BUBBLEWIDGET_H