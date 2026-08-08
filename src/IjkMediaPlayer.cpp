//
// Created by zhe lv on 2025/6/29.
//

#include "IjkMediaPlayer.h"
#include <iostream>
int IjkMediaPlayer::ijkmp_create(std::function<int(void *)> msg_loop) {
    int ret=0;
    ffPlayer_=new FFPlayer();
    if(!ffPlayer_){
        std::cout<<"new FFPlayer() failed"<<std::endl;
        return -1;
    }
    msg_loop_=msg_loop;
    ret=ffPlayer_->ffp_create();
    if(ret<0){
        return -1;
    }
    return 0;
}

int IjkMediaPlayer::ijkmp_destroy() {
    if(msg_thread_&&msg_thread_->joinable()){
        msg_queue_abort(&ffPlayer_->msg_queue_);
        msg_thread_->join();
    }
    ffPlayer_->ffp_destroy();
    return 0;
}

int IjkMediaPlayer::ijkmp_set_data_source(const char *url) {
    if(!url){
        return -1;
    }
    data_source_= _strdup(url);
    return 0;
}

int IjkMediaPlayer::ijkmp_prepare_async() {
    //正在准备中
    mp_state_=MP_STATE_ASYNC_PREPARING;

    //启用消息队列
    msg_queue_start(&ffPlayer_->msg_queue_);
    //创建循环线程
    msg_thread_=new std::thread(&IjkMediaPlayer::ijkmp_msg_loop,this, this);

    //调用ffplayer
    int ret=ffPlayer_->ffp_prepare_async_l(data_source_);
    if(ret<0){
        mp_state_=MP_STATE_ERROR;
        return -1;
    }
    return 0;
}

int IjkMediaPlayer::ijkmp_start() {
    ffp_notify_msg1(ffPlayer_,FFP_REQ_START);
    return 0;
}

int IjkMediaPlayer::ijkmp_stop() {
    int retval=ffPlayer_->ffp_stop_l();
    if(retval<0){
        return retval;
    }
    return 0;
}

int IjkMediaPlayer::ijkmp_pause() {
    //发送暂定的操作命令
    ffp_remove_msg(ffPlayer_,FFP_REQ_START);
    ffp_remove_msg(ffPlayer_,FFP_REQ_PAUSE);
    ffp_notify_msg1(ffPlayer_,FFP_REQ_PAUSE);
    return 0;
}

int IjkMediaPlayer::ijkmp_seek_to(long msec) {

    seek_msec=msec;
    ffp_remove_msg(ffPlayer_,FFP_REQ_SEEK);
    ffp_notify_msg2(ffPlayer_,FFP_REQ_SEEK,(int)msec);
    return 0;
}

void IjkMediaPlayer::ijkmp_seek_complete()
{
    seek_msec=0;
}

int IjkMediaPlayer::ijkmp_get_state() {
    return mp_state_;
}

bool IjkMediaPlayer::ijkmp_is_playing() {
    return false;
}

long IjkMediaPlayer::ijkmp_get_current_position()
{

    return ffPlayer_->ffp_get_current_position_l();
}


long IjkMediaPlayer::ijkmp_get_duration() {
    return ffPlayer_->ffp_get_duration_l();
}

long IjkMediaPlayer::ijkmp_get_playable_duration() {
    return 0;
}

void IjkMediaPlayer::ijkmp_set_loop(int loop) {

}

int IjkMediaPlayer::ijkmp_get_loop() {
    return 0;
}

int IjkMediaPlayer::ijkmp_get_msg(AVMessage *msg, int block) {
    int pause_ret = 0;
    while(1){
        int continue_wait_next_msg=0;
        int retval=msg_queue_get(&ffPlayer_->msg_queue_,msg,block);
        if(retval<=0){
            return retval;
        }
        switch (msg->what) {
            case FFP_MSG_PREPARED:
                std::cout<<__FUNCTION__ <<" FFP_MSG_PREPARED"<<std::endl;
                break;
            case FFP_REQ_START:
                std::cout<<__FUNCTION__<<" FFP_REQ_START"<<std::endl;
                continue_wait_next_msg=1;
                retval=ffPlayer_->ffp_start_l();
                if (retval == 0) {
                    ijkmp_change_state_l(MP_STATE_STARTED);
                }
                break;
            case FFP_REQ_PAUSE:
                continue_wait_next_msg=1;
                pause_ret=ffPlayer_->ffp_pause_l();
                if(pause_ret == 0) {
                    ijkmp_change_state_l(MP_STATE_PAUSED);
                }
                break;
            case FFP_REQ_SEEK:
                continue_wait_next_msg=1;
                ffPlayer_->ffp_seek_to_l(msg->arg1);
                break;
            case FFP_REQ_FORWARD:
                continue_wait_next_msg=1;
                break;
            case FFP_REQ_BACK:
                continue_wait_next_msg=1;
                break;
//            case FFP_MSG_SEEK_COMPLETE:
//                seek_req=0;
//                seek_msec=0;
//                break;
            default:
                std::cout<<__FUNCTION__<<" default "<<msg->what<<std::endl;
                break;
        }
        if(continue_wait_next_msg){
            msg_free_res(msg);
            continue;
        }
        return retval;
    }
}

void IjkMediaPlayer::ijkmp_set_playback_volume(float volume) {

}

int IjkMediaPlayer::ijkmp_msg_loop(void *arg) {
    msg_loop_(arg);
    return 0;
}

IjkMediaPlayer::IjkMediaPlayer() {

}

IjkMediaPlayer::~IjkMediaPlayer() {

}

void IjkMediaPlayer::AddVideoRefreshCallback(
        std::function<int(const Frame *)> callback) {
    ffPlayer_->AddVideoRefreshCallback(callback);
}

void IjkMediaPlayer::ijkmp_change_state_l(int new_state)
{
    mp_state_ = new_state;
    ffp_notify_msg1(ffPlayer_, FFP_MSG_PLAYBACK_STATE_CHANGED);
}

int IjkMediaPlayer::ijkmp_forward_to(long incr) {

    ffp_remove_msg(ffPlayer_,FFP_REQ_FORWARD);
    ffp_notify_msg2(ffPlayer_,FFP_REQ_FORWARD,(int)incr);
    return 0;
}

int IjkMediaPlayer::ijkmp_back_to(long incr) {

    ffp_remove_msg(ffPlayer_, FFP_REQ_BACK);
    ffp_notify_msg2(ffPlayer_, FFP_REQ_BACK, (int)incr);
    return 0;
}

void IjkMediaPlayer::ijkmp_set_msg_completed() {
    ffp_notify_msg1(ffPlayer_,FFP_MSG_COMPLETED);
}

void IjkMediaPlayer::ijkmp_setVideoWin(void *win, int src_width, int src_height) {
    ffPlayer_->setVideoWin(win,src_width,src_height);
}

long IjkMediaPlayer::ijkmp_get_seek_position() {
    return seek_msec;
}


