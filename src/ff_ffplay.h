/*
 * ff_ffplay.h
 *
 * Copyright (c) 2003 Bilibili
 * Copyright (c) 2003 Fabrice Bellard
 * Copyright (c) 2013 Zhang Rui <bbcallen@gmail.com>
 *
 * This file is part of ijkPlayer.
 *
 * ijkPlayer is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * ijkPlayer is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with ijkPlayer; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */

#ifndef FF_FFPLAY_H
#define FF_FFPLAY_H
#include "ffmsg_queue.h"
#include "ff_ffplay_def.h"
#include <thread>
#include <functional>

class Decoder{
public:
    AVPacket pkt_;
    PacketQueue* queue_;//数据包队列
    AVCodecContext* avctx_;//解码器上下文
    int pkt_serial_;//包序列
    int finished_;//=0,解码器处于工作状态，=非0，解码器处于空闲状态
    std::thread* decoder_thread_=NULL;

    int packet_pending_ = 0;
    SDL_cond *m_empty_queue_cond;
    int64_t start_pts;
    AVRational start_pts_tb;
    int64_t next_pts;
    AVRational next_pts_tb;
    Decoder();
    ~Decoder();
    void decoder_init(AVCodecContext* avctx,PacketQueue* queue,SDL_cond* empty_queue_cond);
    int decoder_start(enum AVMediaType codec_type,const char* thread_name,void* arg);
    void decoder_abort(FrameQueue* fq);
    void deccoder_destroy();
    int decoder_decode_frame(AVFrame* frame);
    int queue_picture(FrameQueue* fq,AVFrame* src_frame,double pts,
                      double duration,int64_t pos,int serial);
    int audio_thread(void* arg);
    int video_thread(void* arg);
};

class FFPlayer{
public:
    FFPlayer();
    ~FFPlayer();
    int ffp_create();
    void ffp_destroy();
    int ffp_prepare_async_l(char* file_name);
    int ffp_pause_l();
    //播放控制
    int ffp_start_l();
    int ffp_stop_l();
    void toggle_pause(int pause_on);
    void toggle_pause_l(int pause_on);

    long ffp_get_duration_l();
    long ffp_get_current_position_l();
    // seek相关
    int ffp_seek_to_l(long msec);
    int ffp_forward_to_l(long incr);
    int ffp_back_to_l(long incr);
    int ffp_forward_or_back_to_l(long incr);

    int stream_open(const char* file_name);
    void stream_close();
    //打开指定stream对应的解码器、创建解码线程、以及初始化对应的输出
    int stream_componet_open(int stream_index);
    //关闭指定stream的解码线程，释放解码资源
    void stream_componet_close(int stream_index);

    void stream_update_pause_l();

    void stream_toggle_pause_l(int pause_on);

    int stream_has_enough_packets(AVStream * st, int stream_id, PacketQueue * queue);

    void stream_seek(int64_t pos,int64_t rel,int seek_by_bytes);

    float ffp_get_playback_rate();
    int audio_open(int64_t wanted_channel_layout,
                   int wanted_nb_channels,int wanted_sample_rate,
                   struct AudioParams* audio_hw_params);
    void audio_close();
    int read_thread();
    void video_refresh(double *remaining_time);
    std::thread* video_refresh_thread_=NULL;
    void AddVideoRefreshCallback(std::function<int(const Frame *)>callback);
    int video_refresh_thread();
    double vp_duration(Frame *vp, Frame *nextvp);
    double compute_target_delay(double delay);
    void update_video_pts(double pts, int64_t pos, int serial);

    std::function<int(const Frame *)> video_refresh_callback_=NULL;
    MessageQueue msg_queue_;
    char* input_filename_=NULL;
    int realtime = 0;
    std::thread* read_thread_=NULL;

    int get_master_sync_type();
    double get_master_clock();
    int av_sync_type=AV_SYNC_AUDIO_MASTER;
    Clock audclk;//音频时钟
    Clock vidclk;//视频时钟
    Clock extclk;//外部时钟
    double audio_clock=0;//当前音频帧的pts+当前帧的Duration
    int    audio_clock_serial;     // 播放序列，seek可改变此值, 解码后保存
    // 播放序列，seek可改变此值, 解码后保存
    int64_t         audio_callback_time = 0;
    //帧队列
    FrameQueue pictq;//视频Frame队列
    FrameQueue sampq;//采样Frame队列

    //包队列
    PacketQueue audioq;//音频packet队列
    PacketQueue videoq;//视频packet队列
    int abort_request=0;

    AVStream* audio_st=NULL;//音频流
    AVStream* video_st=NULL;//视频流
    int audio_stream=-1;
    int video_stream=-1;

    int eof=0;
    int audio_no_data = 0;
    int video_no_data = 0;
    AVFormatContext* ic=NULL;
    Decoder auddec;//音频解码器
    Decoder viddec;//视频解码器

    //音频输出相关
    struct AudioParams audio_src;//音频frame的参数
    struct AudioParams audio_tgt;//SDL支持的音频参数
    struct SwrContext* swr_ctx=NULL;//音频重采样context
    int audio_hw_buf_size=0;//SDL音频缓冲区的大小（字节）
    //指向待播放的一帧 音频数据，指向的数据区被拷入SDL音频缓冲区。若经过重采样则指向audio_buf1,
    //否则指向frame的音频
    uint8_t * audio_buf=NULL;//指向需要重采样的数据
    uint8_t * audio_buf1=NULL;//指向重采样后的数据
    unsigned int audio_buf_size=0;//待播放的一帧音频数据(audio_buf指向)的大小
    unsigned int audio_buf1_size=0;//申请到音频缓冲区audio_buf1的实际尺寸
    int audio_buf_index=0;//更新拷贝位置，当前音频帧中已拷入SDL音频缓冲区
    //当前音频帧中已拷入SDL音频缓冲区
    int audio_write_buf_size;
    //单步运行
    int step=0;
    int framedrop = 1;
    int frame_drops_late = 0;

    int pause_req=0;
    int paused = 0;
    int last_paused;
    int read_pause_return;
    int auto_resume = 0;
    int buffering_on=0;
    int force_refresh = 0;
    double frame_timer = 0;

    // seek相关
    int64_t seek_req = 0;
    int64_t seek_rel = 0;
    int64_t seek_flags = 0;
    int64_t seek_pos = 0;  // seek的位置

    int max_frame_duration = 3600;
    SDL_cond *continue_read_thread= nullptr;

    SDL_Window *window= nullptr;
    SDL_Renderer *renderer= nullptr;
    SDL_Texture *vid_texture= nullptr;
    struct SwsContext *img_convert_ctx= nullptr;
    int width, height, xleft, ytop;
   void* play_wid= nullptr;//播放窗口句柄
    void video_display();
    int video_open();

    int realloc_texture(SDL_Texture **texture, Uint32 new_format, int new_width, int new_height, SDL_BlendMode blendmode, int init_texture);
    void calculate_display_rect(SDL_Rect *rect, int scr_xleft, int scr_ytop, int scr_width, int scr_height, int pic_width, int pic_height, AVRational pic_sar);
    int upload_texture(SDL_Texture *tex, AVFrame *frame, struct SwsContext **img_convert_ctx);
    void video_image_display();
    void setVideoWin(void* win,int src_width, int src_height);

    void step_to_next_frame();
};

inline static void ffp_notify_msg1(FFPlayer* ffp,int what){
    msg_queue_put_simple3(&ffp->msg_queue_,what,0,0);
}

inline static void ffp_notify_msg2(FFPlayer* ffp,int what,int arg1){
    msg_queue_put_simple3(&ffp->msg_queue_,what,arg1,0);
}

inline static void ffp_notify_msg3(FFPlayer* ffp,int what,int arg1,int  arg2){
    msg_queue_put_simple3(&ffp->msg_queue_,what,arg1,arg2);
}

inline static void ffp_notify_msg4(FFPlayer* ffp,int what,int arg1,int  arg2,void* obj,int obj_len){
    msg_queue_put_simple4(&ffp->msg_queue_,what,arg1,arg2,obj,obj_len);
}

inline static void ffp_remove_msg(FFPlayer* ffp,int what){
    msg_queue_remove(&ffp->msg_queue_,what);
}
#endif
