#ifndef PETWIDGET_H
#define PETWIDGET_H

#include <QWidget>
#include <QTimer>
#include <QLabel>
#include <QMouseEvent>
#include <QContextMenuEvent>
#include <QToolTip>
#include <QPixmap>
#include <QPoint>
#include <QPainter>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>
#include <QKeyEvent>
#include "bubblewidget.h"
#include <QMovie>

class PetWidget : public QWidget
{
    Q_OBJECT
public:
    explicit PetWidget(QWidget *parent = nullptr);
    ~PetWidget();
    void switchGif(const QString &gifPath);
    void playTaskFeedback();
signals:
    void requestInfoPanel();

protected:
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    //void contextMenuEvent(QContextMenuEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

//private slots:
    //void updateAnimation();

private:
    void initUI();
    void showSpeechBubble(const QString &text);
    void createTrayIcon();
    void initAnimation();
    QMovie *m_movie;

    QLabel *m_imageLabel;
    QLabel *m_subtitleLabel;
    //QTimer *m_animationTimer;
    //QList<QPixmap> m_frames;
    //int m_currentFrameIndex;

    QPoint m_dragStartPosition;
    bool m_dragging;
    bool m_isPlaying;
    bool m_isClick;
    bool m_isToolbarMode;   // 当前是否处于工具栏模式

    QSystemTrayIcon *m_trayIcon;
    QMenu *m_trayMenu;
    QAction *m_quitAction;
    BubbleWidget *m_bubble;
    QString m_defaultGif;
    QString m_toolbarGif;
    QString m_taskFeedbackGif;
};

#endif // PETWIDGET_H