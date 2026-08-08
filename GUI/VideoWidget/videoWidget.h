//
// Created by zhe lv on 2025/7/2.
//

#ifndef VIDEOWIDGET_H
#define VIDEOWIDGET_H
#include <QWidget>
#include "ui_videoWidget.h"
#include "../../src/IjkMediaPlayer.h"

class videoWidget :public QWidget{
Q_OBJECT
public:
  explicit videoWidget(QWidget* parent= nullptr);
    ~videoWidget();
    int message_loop(void *arg);
    int OutputVideo(const Frame* frame);

private:
    int seek(double dPercent);
    void reqUpdateCurrentPosition();
    void startTimer();
    void stopTimer();
    void stop();
    signals:
    void SigPauseStat(bool bPaused);
    void SigUpdateCurrentPosition(int nSeconds);
    void SigVideoTotalSeconds(int nSeconds);
    void SigStop();
    void SigStopPlay();

private slots:
    void OnPlayOrPause();
    void OnStopPlay();
    void OnPlaySliderValueChanged(double dPercent);
    void onTimeOut();
private:
    Ui::videoWidgetClass *ui;
    IjkMediaPlayer* mp_=NULL;
    QTimer *play_time_ = nullptr;
//    bool req_seeking_ = false;
    std::atomic<bool> req_seeking_{false};
    //播放相关的信息
    // 当前文件播放的总长度,单位为ms
    long total_duration_ = 0;
    long current_position_ = 0;
    int64_t pre_get_cur_pos_time_ = 0;


};


#endif //VIDEOWIDGET_H
