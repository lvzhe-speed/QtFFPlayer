/*
 * @file 	displaywid.h
 * @date 	2018/01/07 11:11
 *
 * @author 	itisyang
 * @Contact	itisyang@gmail.com
 *
 * @brief 	显示控件
 * @note
 */
#ifndef DISPLAY_H
#define DISPLAY_H

#include <QWidget>
#include <QMimeData>
#include <QDebug>
#include <QTimer>
#include <QDragEnterEvent>
#include <QKeyEvent>
#include <QMenu>
#include <QActionGroup>
#include <QMutex>
#include <QAction>
#include "IjkMediaPlayer.h"
#include "imagescaler.h"
namespace Ui {
class Show;
}

class Show : public QWidget
{
    Q_OBJECT

public:
    Show(QWidget *parent);
    ~Show();
	/**
	 * @brief	初始化
	 */
    void DeInit();
    void StartPlay();
    void StopPlay();
    int Draw(const Frame *frame);
protected:
//     这里不要重载event事件，会导致paintEvent不被触发
    void paintEvent(QPaintEvent *) override;
//    void resizeEvent(QResizeEvent *event);

private:
    Ui::Show *ui;

    int m_nLastFrameWidth; ///< 记录视频宽高
    int m_nLastFrameHeight;

    bool is_display_size_change_ = false;

    int x_ = 0; //  起始位置
    int y_ = 0;
    int video_width = 0;
    int video_height = 0;
    int img_width = 0;
    int img_height = 0;
    int win_width_ = 0;
    int win_height_ = 0;
    bool req_resize_ = false;
    QImage img;
    VideoFrame dst_video_frame_;
    QMutex m_mutex;
    QTimer timerShowCursor;
    ImageScaler *img_scaler_ = NULL;
    int play_state_ = 0;    // 0 初始化状态; 1 播放状态; 2 停止状态

};

#endif // DISPLAY_H
