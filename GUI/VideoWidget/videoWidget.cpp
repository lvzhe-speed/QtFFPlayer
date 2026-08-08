//
// Created by zhe lv on 2025/7/2.
//

#include "videoWidget.h"
#include "globalhelper.h"

videoWidget::videoWidget(QWidget *parent): QWidget(parent),
ui(new Ui::videoWidgetClass)
{
    ui->setupUi(this);
    QString qss = GlobalHelper::GetQssStr(":/GUI/VideoWidget/videoWidget.qss");
    setStyleSheet(qss);
    connect(ui->CtrlBarWid,&CtrlBar::SigPlayOrPause,this,&videoWidget::OnPlayOrPause);
    connect(ui->CtrlBarWid,&CtrlBar::SigStop,this,&videoWidget::OnStopPlay);
    connect(ui->CtrlBarWid,&CtrlBar::SigPlaySeek,this,&videoWidget::OnPlaySliderValueChanged);
    connect(this,&videoWidget::SigPauseStat,ui->CtrlBarWid,&CtrlBar::OnPauseStat,Qt::QueuedConnection);
   // connect(this,&videoWidget::SigUpdateCurrentPosition,ui->CtrlBarWid,&CtrlBar::OnVideoPlaySeconds,Qt::QueuedConnection);
    connect(this,&videoWidget::SigVideoTotalSeconds,ui->CtrlBarWid,&CtrlBar::OnVideoTotalSeconds);
    connect(this,&videoWidget::SigStop,this,&videoWidget::OnStopPlay,Qt::QueuedConnection);
    connect(this,&videoWidget::SigStopPlay,ui->CtrlBarWid,&CtrlBar::OnStopFinished,Qt::QueuedConnection);
}

videoWidget::~videoWidget() {
    delete ui;
}

int videoWidget::message_loop(void *arg) {
    IjkMediaPlayer *mp = (IjkMediaPlayer *)arg;

    qDebug()<<"message_loop into";

    while (1) {
        AVMessage msg;
        int retval = mp->ijkmp_get_msg(&msg,1);
        if (retval < 0)
            break;
        switch (msg.what) {
            case FFP_MSG_FLUSH:
                qDebug()<<__FUNCTION__ <<"FFP_MSG_FLUSH";
                break;
            case FFP_MSG_PREPARED:
                qDebug()<<__FUNCTION__<<"FFP_MSG_PREPARED";
                mp->ijkmp_start();
                break;
            case FFP_MSG_FIND_STREAM_INFO:
                total_duration_=mp_->ijkmp_get_duration();
                emit SigVideoTotalSeconds(total_duration_/1000);
                break;
            case FFP_MSG_PLAYBACK_STATE_CHANGED:
                if(mp_->ijkmp_get_state() == MP_STATE_STARTED) {
                    emit SigPauseStat(1);
                }
                else if(mp_->ijkmp_get_state() == MP_STATE_PAUSED) {
                    emit SigPauseStat(0);
                }
                mp_->ijkmp_set_msg_completed();
                break;
            case FFP_MSG_SEEK_COMPLETE:
                qDebug()<<"FFP_MSG_SEEK_COMPLETE";
                ui->CtrlBarWid->VideoPlaySeconds((double) mp_->ijkmp_get_seek_position()/1000.0);
                req_seeking_= false;
                mp_->ijkmp_set_msg_completed();
                break;
            case FFP_MSG_COMPLETED:
                break;
            case FFP_MSG_PLAY_FNISH:
                qDebug()<<"FFP_MSG_PLAY_FNISH";
                emit SigStop();
                break;
            default:
                qDebug()<<__FUNCTION__<<"default"<<msg.what;
                break;
        }
        msg_free_res(&msg);
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    qDebug()<<"message_loop leave";
    return 0;
}

void videoWidget::OnPlayOrPause() {
    int ret=0;
    if(!mp_){
        mp_=new IjkMediaPlayer();
        ret=mp_->ijkmp_create(std::bind(&videoWidget::message_loop,this,std::placeholders::_1));
        if(ret<0){
            qDebug()<<"IjkMediaPlayer create failed";
            delete mp_;
            mp_=NULL;
            return;
        }
        //mp_->AddVideoRefreshCallback(std::bind(&videoWidget::OutputVideo,this,std::placeholders::_1));
        mp_->ijkmp_set_data_source("../linglong.mp4");
        ret=mp_->ijkmp_prepare_async();
        if(ret<0){
            qDebug()<<"IjkMediaPlayer create failed";
            delete mp_;
            mp_=NULL;
            return;
        }
        ui->ShowWid->StartPlay();
        mp_->ijkmp_setVideoWin((void*)ui->ShowWid->winId(),ui->ShowWid->width(),ui->ShowWid->height());
        qDebug()<<ui->ShowWid->width()<<", "<<ui->ShowWid->height();
        startTimer();
    } else{
        if(mp_->ijkmp_get_state() == MP_STATE_STARTED) {
            qDebug()<<"MP_STATE_STARTED";
            // 设置为暂停暂停
            mp_->ijkmp_pause();
        } else if(mp_->ijkmp_get_state() == MP_STATE_PAUSED) {
            qDebug()<<"MP_STATE_PAUSED";
            // 恢复播放
            mp_->ijkmp_start();
        }
    }
}

void videoWidget::OnStopPlay() {
    stop();
}

int videoWidget::OutputVideo(const Frame *frame) {

    ui->ShowWid->Draw(frame);
    return 0;
}

int videoWidget::seek(double dPercent) {

    if(mp_&&!req_seeking_) {
        int64_t milliseconds = dPercent * mp_->ijkmp_get_duration();
        req_seeking_ = true;
        mp_->ijkmp_seek_to(milliseconds);
        return 0;
    } else {
        return -1;
    }
}

void videoWidget::OnPlaySliderValueChanged(double dPercent) {
    seek(dPercent);
}

void videoWidget::reqUpdateCurrentPosition()
{
    if(mp_ &&!req_seeking_) {
        current_position_ = mp_->ijkmp_get_current_position();
        if(current_position_<=total_duration_){
                ui->CtrlBarWid->VideoPlaySeconds((double)current_position_/1000.0);
        }else{
            stop();
        }
    }
}


void videoWidget::startTimer()
{
    if(play_time_) {
        play_time_->stop();
        delete play_time_;
        play_time_ = nullptr;
    }
    play_time_ = new QTimer();
    play_time_->setInterval(1000);  // 1秒触发一次
    connect(play_time_, SIGNAL(timeout()), this, SLOT(onTimeOut()));
    play_time_->start();
}

void videoWidget::stopTimer()
{
    if(play_time_) {
        play_time_->stop();
        delete play_time_;
        play_time_ = nullptr;
    }
}


void videoWidget::onTimeOut()
{
    if(mp_) {
        reqUpdateCurrentPosition();
    }
}

void videoWidget::stop()
{
    if(mp_) {
        stopTimer();
        mp_->ijkmp_stop();
        mp_->ijkmp_destroy();
        delete mp_;
        mp_ = NULL;
        ui->ShowWid->StopPlay();
        emit SigStopPlay();
        return;
    } else {
        return ;
    }
}