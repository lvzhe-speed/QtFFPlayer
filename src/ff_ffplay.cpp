//
// Created by zhe lv on 2025/6/29.
//
#include "ff_ffplay.h"
#include <string.h>
#include <iostream>
static int seek_by_bytes = -1;
static int infinite_buffer = -1;
static int decoder_reorder_pts = -1;
void  print_error(const char* file_name,int err)
{
    char errbuf[128];
    const char* errbuf_ptr=errbuf;
    if(av_strerror(err,errbuf,sizeof(errbuf))<0)
        errbuf_ptr= strerror(AVUNERROR(err));
    av_log(NULL,AV_LOG_ERROR,"%s: %s\n",file_name,errbuf);
}

int FFPlayer::ffp_create() {
    std::cout<<"ffp_create"<<std::endl;
    msg_queue_init(&msg_queue_);
    return 0;
}

int FFPlayer::ffp_prepare_async_l(char *file_name) {
    input_filename_= _strdup(file_name);
    int reval= stream_open(file_name);
    return reval;
}

FFPlayer::FFPlayer() {

}

FFPlayer::~FFPlayer() {

}

int FFPlayer::stream_open(const char *file_name) {

    ytop = 0;
    xleft = 0;

    if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_AUDIO|SDL_INIT_TIMER)){
        av_log(NULL,AV_LOG_FATAL,"Could not initialize SDL - %s\n",SDL_GetError());
        av_log(NULL,AV_LOG_FATAL,"(Did you set the DISPLAY variable?)\n");
        return -1;
    }
    //初始化Frame帧队列
    if(frame_queue_init(&pictq,&videoq,VIDEO_PICTURE_QUEUE_SIZE_DEFAULT,1)<0){
        goto fail;
    }
    if(frame_queue_init(&sampq,&audioq,SAMPLE_QUEUE_SIZE,1)<0){
        goto fail;
    }
    //初始化Packet包队列
    if(packet_queue_init(&videoq)<0||
            packet_queue_init(&audioq)<0)
        goto fail;

    //构建 继续读取线程 信号量
    if (!(continue_read_thread = SDL_CreateCond())) {
        av_log(NULL, AV_LOG_FATAL, "SDL_CreateCond(): %s\n", SDL_GetError());
        goto fail;
    }
    //初始化时钟
    init_clock(&vidclk,&videoq.serial);
    init_clock(&audclk,&audioq.serial);
    init_clock(&extclk, &extclk.serial);
    audio_clock_serial = -1;

    //创建解复用器读数据线程read_thread
    read_thread_=new std::thread(&FFPlayer::read_thread,this);
    //创建视频刷新线程
    video_refresh_thread_=new std::thread(&FFPlayer::video_refresh_thread,this);
    return 0;

fail:
    stream_close();
    return -1;
}
static int is_realtime(AVFormatContext *s)
{
    if(   !strcmp(s->iformat->name, "rtp")
          || !strcmp(s->iformat->name, "rtsp")
          || !strcmp(s->iformat->name, "sdp")
          ||  !strcmp(s->iformat->name, "rtmp")
            ) {
        return 1;
    }
//    if(s->pb && (   !strncmp(s->filename, "rtp:", 4)
//                    || !strncmp(s->filename, "udp:", 4)
//    )
//            ) {
//        return 1;
//    }
    return 0;
}

void FFPlayer::step_to_next_frame()
{
    /* if the stream is paused unpause it, then step */
    if (paused)
        stream_toggle_pause_l(0);
    step = 1;
}

int FFPlayer::read_thread() {
  int  err,i,ret;
  int st_index[AVMEDIA_TYPE_NB];//用来保存stream index
  AVPacket pkt1;
  AVPacket* pkt=&pkt1;
    int64_t stream_start_time;
    int pkt_in_play_range = 0;
    int64_t pkt_ts;
    SDL_mutex *wait_mutex = SDL_CreateMutex();
    if (!wait_mutex) {
        av_log(NULL, AV_LOG_FATAL, "SDL_CreateMutex(): %s\n", SDL_GetError());
        ret = AVERROR(ENOMEM);
        goto fail;
    }
    memset(st_index,-1,sizeof(st_index));
    video_stream=-1;
    audio_stream=-1;
    eof=0;
    //创建上下文结构体，这个结构体是最上层的结构体
    ic=avformat_alloc_context();
    if(!ic){
        av_log(NULL,AV_LOG_FATAL,"Could not allocate context.\n");
        ret= AVERROR(ENOMEM);
        goto fail;
    }
    //打开文件，主要是探测协议类型，如果是网络文件则创建网络链接等
    err= avformat_open_input(&ic,input_filename_,NULL,NULL);
    if(err<0){
//        print_error(input_filename_,err);
        ret=-1;
        goto fail;
    }
    ffp_notify_msg1(this,FFP_MSG_OPEN_INPUT);
    std::cout<<"read_thread FFP_MSG_OPEN_INPUT "<<this<<std::endl;
    if(seek_by_bytes<0){
        seek_by_bytes=!!(ic->iformat->flags&AVFMT_TS_DISCONT)&& strcmp("ogg",ic->iformat->name);
    }
    //探测媒体类型，可得到当前文件的封装格式，音频视频编码参数的信息
    err= avformat_find_stream_info(ic,NULL);
    if(err<0){
        av_log(NULL,AV_LOG_WARNING,"%s could not  find codec parameters\n",input_filename_);
        ret=-1;
        goto fail;
    }
    ffp_notify_msg1(this,FFP_MSG_FIND_STREAM_INFO);
    std::cout<<"read_thread FFP_MSG_FIND_STREAM_INFO "<<this<<std::endl;
    realtime= is_realtime(ic);//判断是否为实时流
    av_dump_format(ic,0,input_filename_,0);
    //利用av_find_best_stream选择流
    st_index[AVMEDIA_TYPE_VIDEO]= av_find_best_stream(ic,AVMEDIA_TYPE_VIDEO,
                                                      st_index[AVMEDIA_TYPE_VIDEO],
                                                      -1,NULL,0);
    st_index[AVMEDIA_TYPE_AUDIO] =av_find_best_stream(ic, AVMEDIA_TYPE_AUDIO,
                                st_index[AVMEDIA_TYPE_AUDIO],
                                st_index[AVMEDIA_TYPE_VIDEO],
                                NULL, 0);
    if (st_index[AVMEDIA_TYPE_VIDEO] >= 0) {
        AVStream *st = ic->streams[st_index[AVMEDIA_TYPE_VIDEO]];
        AVCodecParameters *codecpar = st->codecpar;
        AVRational sar = av_guess_sample_aspect_ratio(ic, st, NULL);
    }
    //打开视频、音频解码器，在此会打开相应的解码器，并创建相应的解码线程
    if(st_index[AVMEDIA_TYPE_AUDIO]>=0){//如果有音频流则打开音频流
        stream_componet_open(st_index[AVMEDIA_TYPE_AUDIO]);
    }
    ret=-1;
    if(st_index[AVMEDIA_TYPE_VIDEO]>=0){//如果有视频流则打开视频流
        stream_componet_open(st_index[AVMEDIA_TYPE_VIDEO]);
    }
    ffp_notify_msg1(this,FFP_MSG_COMPONENT_OPEN);
    std::cout<<"read_thread FFP_MSG_COMPONENT_OPEN "<<this<<std::endl;
    if(video_stream<0&&audio_stream<0){
        av_log(NULL,AV_LOG_FATAL,"Failed to open file '%s' or configure filetergrah\n",input_filename_);
        ret=-1;
        goto fail;
    }
    ffp_notify_msg1(this,FFP_MSG_PREPARED);
    std::cout<<"read_thread FFP_MSG_PREPARED "<<this<<std::endl;
    if (infinite_buffer < 0 && realtime)
        infinite_buffer = 1;
    while(1){

        if(abort_request)
            break;
        if (paused != last_paused) {
            last_paused = paused;
            if (paused)
                read_pause_return = av_read_pause(ic);
            else
                av_read_play(ic);
        }
        if(seek_req){
            /*seek_min 和 seek_max：定义寻址的范围。
// avformat_seek_file：调用函数进行寻址。
// 如果寻址成功，清空音视频队列并发送刷新数据包。
// 通知其他线程寻址完成*/
            // seek_pos 是用户请求的跳转位置
            int64_t seek_target=seek_pos;
            // seek_rel 是相对偏移量，用于调整跳转范围
            // 如果是快进，seek_min 设置为 seek_target - seek_rel + 2，防止跳转位置过小
            int64_t seek_min=seek_rel>0?seek_target-seek_rel+2:INT64_MIN;
            int64_t seek_max=seek_rel<0?seek_target-seek_rel-2:INT64_MAX;
            ret= avformat_seek_file(ic,-1,seek_min,seek_target,seek_max,seek_flags);
            if(audio_stream>=0){
                packet_queue_flush(&audioq);
                packet_queue_put(&audioq,&flush_pkt);
            }
            if(video_stream>=0){
                packet_queue_flush(&videoq);
                packet_queue_put(&videoq,&flush_pkt);
            }
            if (seek_flags & AVSEEK_FLAG_BYTE) {
                set_clock(&extclk, NAN, 0);
            }
            else {
                set_clock(&extclk, seek_target / (double)AV_TIME_BASE, 0);
            }

            seek_req=0;
            eof=0;
            ffp_notify_msg1(this,FFP_MSG_SEEK_COMPLETE);
            if (paused){
                step_to_next_frame();
            }

        }


        if (infinite_buffer < 1 &&
            (audioq.size + videoq.size  > MAX_QUEUE_SIZE
             || (stream_has_enough_packets(audio_st, audio_stream, &audioq) &&
                 stream_has_enough_packets(video_st, video_stream, &videoq) ))) {
            /* wait 10 ms */
            SDL_LockMutex(wait_mutex);
            SDL_CondWaitTimeout(continue_read_thread, wait_mutex, 10);
            SDL_UnlockMutex(wait_mutex);
            continue;
        }
        if (!paused &&
            (!audio_st || (auddec.finished_ == audioq.serial && frame_queue_nb_remaining(&sampq) == 0)) &&
            (!video_st || (viddec.finished_ == videoq.serial && frame_queue_nb_remaining(&pictq) == 0))) {
            std::cout<<"FFP_MSG_PLAY_FNISH"<<std::endl;
            //播放结束
            ffp_notify_msg1(this, FFP_MSG_PLAY_FNISH);
            continue;
        }
        //读取媒体数据，得到的是音视频分离后、解码前的数据
        ret= av_read_frame(ic,pkt);
        if(ret<0){
            if((ret==AVERROR_EOF|| avio_feof(ic->pb))&&!eof){
                // 刷空包给队列
                if (video_stream >= 0) {
                    packet_queue_put_nullpacket(&videoq, video_stream);
                }
                if (audio_stream >= 0) {
                    packet_queue_put_nullpacket(&audioq, audio_stream);
                }
                eof=1;
            }
            if(ic->pb&&ic->pb->error)
                break;
            SDL_LockMutex(wait_mutex);
            SDL_CondWaitTimeout(continue_read_thread, wait_mutex, 10);
            SDL_UnlockMutex(wait_mutex);
            continue;
        } else{
            eof=0;
        }

        stream_start_time = ic->streams[pkt->stream_index]->start_time;
        pkt_ts = pkt->pts == AV_NOPTS_VALUE ? pkt->dts : pkt->pts;
        pkt_in_play_range = AV_NOPTS_VALUE == AV_NOPTS_VALUE ||
                            (pkt_ts - (stream_start_time != AV_NOPTS_VALUE ? stream_start_time : 0)) *
                            av_q2d(ic->streams[pkt->stream_index]->time_base) -
                            (double)(0) / 1000000
                            <= ((double)AV_NOPTS_VALUE / 1000000);
        //按数据帧的类型存放至对应队列
        if (pkt->stream_index == audio_stream && pkt_in_play_range) {
            packet_queue_put(&audioq, pkt);
        }
        else if (pkt->stream_index == video_stream && pkt_in_play_range
                 && !(video_st->disposition & AV_DISPOSITION_ATTACHED_PIC)) {
            packet_queue_put(&videoq, pkt);
        }else{
            av_packet_unref(pkt);
        }
    }
    std::cout<<__FUNCTION__ <<" leave"<<std::endl;
    return 0;
fail:
    SDL_DestroyMutex(wait_mutex);
    return -1;
}

void FFPlayer::ffp_destroy() {
    stream_close();
    msg_queue_destroy(&msg_queue_);
}

int FFPlayer::ffp_stop_l() {
    abort_request=1;//请求退出
    msg_queue_abort(&msg_queue_);//禁止在插入消息
    return 0;
}

int FFPlayer::ffp_start_l() {
    //触发播放
    toggle_pause(0);
    return 0;
}

void FFPlayer::stream_close() {
    abort_request=1;//请求退出

    if(read_thread_&&read_thread_->joinable()){
        read_thread_->join();//等待线程退出
        delete read_thread_;
        read_thread_=NULL;
    }

    if(audio_stream>=0)
        stream_componet_close(audio_stream);
    if(video_stream>=0)
        stream_componet_close(video_stream);
    //关闭解复用器
    //释放packet队列
    packet_queue_destroy(&videoq);
    packet_queue_destroy(&audioq);

    //释放frame队列
    frame_queue_destory(&pictq);
    frame_queue_destory(&sampq);
    SDL_DestroyCond(continue_read_thread);
    if(input_filename_){
        free(input_filename_);
        input_filename_=NULL;
    }
    sws_freeContext(img_convert_ctx);
    img_convert_ctx= nullptr;
    if (vid_texture){
        SDL_DestroyTexture(vid_texture);
        vid_texture= nullptr;
    }
    if (renderer)
    {
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }
    if (window)
    {
        window = nullptr;
    }
    play_wid= nullptr;

}

int FFPlayer::stream_componet_open(int stream_index) {
    AVCodecContext* avctx;
    AVCodec* codec;
    int sample_rate;
    int nb_channels;
    int64_t channel_layout;
    int ret=0;

    if(stream_index<0||stream_index>=ic->nb_streams)
        return -1;
    //为解码器分配一个编解码器上下文结构体
    avctx= avcodec_alloc_context3(NULL);
    if(!avctx)
        return AVERROR(ENOMEM);

    //将码流中的编解码器信息拷贝到新分配的编解码器上下文结构体
    ret= avcodec_parameters_to_context(avctx,ic->streams[stream_index]->codecpar);
    if(ret<0)
        goto fail;
    //设置pkt_timebase
    avctx->pkt_timebase=ic->streams[stream_index]->time_base;
    //根据codec_id查找解码器
    codec= avcodec_find_decoder(avctx->codec_id);
    if(!codec){
        av_log(NULL,AV_LOG_WARNING,"No decoder could be found for codec %s\n", avcodec_get_name(avctx->codec_id));
        ret= AVERROR(EINVAL);
        goto fail;
    }
    if((ret= avcodec_open2(avctx,codec,NULL))<0){
        goto fail;
    }
    switch (avctx->codec_type) {
        case AVMEDIA_TYPE_AUDIO:
            sample_rate=avctx->sample_rate;
            nb_channels=avctx->channels;
            channel_layout=avctx->channel_layout;

            //调用audio_open打开sdl音频输出
            if((ret= audio_open(channel_layout,nb_channels,sample_rate,&audio_tgt))<0)
                goto fail;
            audio_hw_buf_size=ret;
            audio_src=audio_tgt;//暂且将数据源参数等于目标输出参数
            audio_buf_size=0;
            audio_buf_index=0;
            audio_stream=stream_index;
            audio_st=ic->streams[stream_index];

            //初始化ffplay封装的音频解码器，并将解码器上下文avctx和Decoder绑定
            auddec.decoder_init(avctx,&audioq,continue_read_thread);
            if((ret=auddec.decoder_start(AVMEDIA_TYPE_AUDIO,"audio_thread",this))<0){
                goto out;
            }
            SDL_PauseAudio(0);
            break;
        case AVMEDIA_TYPE_VIDEO:
            video_stream=stream_index;
            video_st=ic->streams[stream_index];
            viddec.decoder_init(avctx,&videoq,continue_read_thread);
            if((ret=viddec.decoder_start(AVMEDIA_TYPE_VIDEO,"video_thread",this))<0){
                goto out;
            }
            break;
        default:
            break;
    }
    goto out;
fail:
    avcodec_free_context(&avctx);
out:
    return ret;
}

void FFPlayer::stream_componet_close(int stream_index) {
    AVCodecParameters * codecpar;
    if(stream_index<0||stream_index>=ic->nb_streams)
        return;
    codecpar=ic->streams[stream_index]->codecpar;
    switch (codecpar->codec_type) {
        case AVMEDIA_TYPE_AUDIO:
            std::cout<<__FUNCTION__<<"  AVMEDIA_TYPE_AUDIO"<<std::endl;
            auddec.decoder_abort(&sampq);
            //关闭音频设备
            audio_close();
            //销毁解码器
            auddec.deccoder_destroy();
            //释放重采样器
            swr_free(&swr_ctx);
            //释放audio_buf
            av_freep(&audio_buf1);
            audio_buf1_size=0;
            audio_buf=NULL;
            audio_st=NULL;
            audio_stream=-1;
            break;
        case AVMEDIA_TYPE_VIDEO:
            if(video_refresh_thread_&&video_refresh_thread_->joinable()){
                video_refresh_thread_->join();//等待线程退出
                delete video_refresh_thread_;
                video_refresh_thread_=NULL;
            }
            std::cout<<__FUNCTION__ <<"  AVMEDIA_TYPE_VIDEO"<<std::endl;
            viddec.decoder_abort(&pictq);
            viddec.deccoder_destroy();
            video_st=NULL;
           video_stream=-1;
            break;
        default:
            break;
    }

    std::cout<<__FUNCTION__ <<" leave"<<std::endl;
}
/**
 * Decode one audio frame and return its uncompressed size.
 *
 * The processed audio frame is decoded, converted if required, and
 * stored in is->audio_buf, with size in bytes given by the return
 * value.
 */
static int audio_decode_frame(FFPlayer *is)
{
    int data_size, resampled_data_size;
    int64_t dec_channel_layout;
    int wanted_nb_samples;
    Frame *af;
    int ret=0;

    if(is->paused){
        return -1;
    }
    //若队列头部可读，则由af指向可读帧
    if(!(af= frame_queue_peek_readable(&is->sampq)))
        return -1;

    // 根据frame中指定的音频参数获取缓冲区的大小 af->frame->channels * af->frame->nb_samples * 2
    data_size = av_samples_get_buffer_size(NULL,
                                           af->frame->channels,
                                           af->frame->nb_samples,
                                           (enum AVSampleFormat)af->frame->format, 1);
    // 获取声道布局
    dec_channel_layout =(af->frame->channel_layout &&
             af->frame->channels == av_get_channel_layout_nb_channels(af->frame->channel_layout)) ?
            af->frame->channel_layout : av_get_default_channel_layout(af->frame->channels);
    // 获取样本数校正值：若同步时钟是音频，则不调整样本数；否则根据同步需要调整样本数
    wanted_nb_samples = af->frame->nb_samples;
    // is->audio_tgt是SDL可接受的音频帧数，是audio_open()中取得的参数
    // 在audio_open()函数中又有"is->audio_src = is->audio_tgt""
    // 此处表示：如果frame中的音频参数 == is->audio_src == is->audio_tgt，
    // 那音频重采样的过程就免了(因此时is->swr_ctr是NULL)
    // 否则使用frame(源)和is->audio_tgt(目标)中的音频参数来设置is->swr_ctx，
    // 并使用frame中的音频参数来赋值is->audio_src
    if (af->frame->format           != is->audio_src.fmt            || // 采样格式
        dec_channel_layout      != is->audio_src.channel_layout || // 通道布局
        af->frame->sample_rate  != is->audio_src.freq           // 采样率
            ) {
        swr_free(&is->swr_ctx);
        is->swr_ctx = swr_alloc_set_opts(NULL,
                                         is->audio_tgt.channel_layout,  // 目标输出
                                         is->audio_tgt.fmt,
                                         is->audio_tgt.freq,
                                         dec_channel_layout,            // 数据源
                                         (enum AVSampleFormat)af->frame->format,
                                         af->frame->sample_rate,
                                         0, NULL);
        if (!is->swr_ctx || swr_init(is->swr_ctx) < 0) {
            av_log(NULL, AV_LOG_ERROR,
                   "Cannot create sample rate converter for conversion of %d Hz %s %d channels to %d Hz %s %d channels!\n",
                   af->frame->sample_rate, av_get_sample_fmt_name((enum AVSampleFormat)af->frame->format), af->frame->channels,
                   is->audio_tgt.freq, av_get_sample_fmt_name(is->audio_tgt.fmt), is->audio_tgt.channels);
            swr_free(&is->swr_ctx);
            ret=-1;
            goto fail;
        }
        is->audio_src.channel_layout = dec_channel_layout;
        is->audio_src.channels       = af->frame->channels;
        is->audio_src.freq = af->frame->sample_rate;
        is->audio_src.fmt = (enum AVSampleFormat)af->frame->format;
    }

    if (is->swr_ctx) {
        // 重采样输入参数1：输入音频样本数是af->frame->nb_samples
        // 重采样输入参数2：输入音频缓冲区
        const uint8_t **in = (const uint8_t **)af->frame->extended_data; // data[0] data[1]

        // 重采样输出参数1：输出音频缓冲区尺寸
        uint8_t **out = &is->audio_buf1; //真正分配缓存audio_buf1，指向是用audio_buf
        // 重采样输出参数2：输出音频缓冲区
        int out_count = (int64_t)wanted_nb_samples * is->audio_tgt.freq / af->frame->sample_rate
                        + 256;

        int out_size  = av_samples_get_buffer_size(NULL, is->audio_tgt.channels,
                                                   out_count, is->audio_tgt.fmt, 0);
        int len2;
        if (out_size < 0) {
            av_log(NULL, AV_LOG_ERROR, "av_samples_get_buffer_size() failed\n");
            ret=-1;
            goto fail;;
        }
        // 如果frame中的样本数经过校正，则条件成立
        if (wanted_nb_samples != af->frame->nb_samples) {
            if (swr_set_compensation(is->swr_ctx,
                                     (wanted_nb_samples - af->frame->nb_samples) * is->audio_tgt.freq / af->frame->sample_rate,
                                     wanted_nb_samples * is->audio_tgt.freq / af->frame->sample_rate) < 0) {
                av_log(NULL, AV_LOG_ERROR, "swr_set_compensation() failed\n");
                ret=-1;
                goto fail;
            }
        }
        av_fast_malloc(&is->audio_buf1, &is->audio_buf1_size, out_size);
        if (!is->audio_buf1)
            return AVERROR(ENOMEM);
        // 音频重采样：返回值是重采样后得到的音频数据中单个声道的样本数
        len2 = swr_convert(is->swr_ctx, out, out_count, in, af->frame->nb_samples);
        if (len2 < 0) {
            av_log(NULL, AV_LOG_ERROR, "swr_convert() failed\n");
            ret=-1;
            goto fail;
        }
        if (len2 == out_count) {
            av_log(NULL, AV_LOG_WARNING, "audio buffer is probably too small\n");
            if (swr_init(is->swr_ctx) < 0)
                swr_free(&is->swr_ctx);
        }
        // 重采样返回的一帧音频数据大小(以字节为单位)
        is->audio_buf = is->audio_buf1;
        resampled_data_size = len2 * is->audio_tgt.channels * av_get_bytes_per_sample(is->audio_tgt.fmt);
    } else {
        // 未经重采样，则将指针指向frame中的音频数据
        is->audio_buf = af->frame->data[0]; // s16交错模式data[0], fltp data[0] data[1]
        resampled_data_size = data_size;
    }

    if(!isnan(af->pts))
        is->audio_clock=af->pts + (double)af->frame->nb_samples / af->frame->sample_rate;
    else
        is->audio_clock=NAN;
    frame_queue_next(&is->sampq);
    is->audio_clock_serial=af->serial;// 保存当前解码帧的serial
    return resampled_data_size;

fail:
    return ret;
}

static void sdl_audio_callback(void *opaque, Uint8 *stream, int len)
{
    FFPlayer *is =(FFPlayer*) opaque;
    int audio_size, len1;
    is->audio_callback_time = av_gettime_relative();
    while (len > 0) {   // 循环读取，直到读取到足够的数据
        /* (1)如果is->audio_buf_index < is->audio_buf_size则说明上次拷贝还剩余一些数据，
         * 先拷贝到stream再调用audio_decode_frame
         * (2)如果audio_buf消耗完了，则调用audio_decode_frame重新填充audio_buf
         */
        if (is->audio_buf_index >= is->audio_buf_size) {
            audio_size = audio_decode_frame(is);
            if (audio_size < 0) {
                //静音的逻辑
                /* if error, just output silence */
                is->audio_buf = NULL;
                is->audio_buf_size = SDL_AUDIO_MIN_BUFFER_SIZE / is->audio_tgt.frame_size
                                     * is->audio_tgt.frame_size;
                is->audio_no_data=1; // 没有数据可以读取
            } else {

                is->audio_buf_size = audio_size; // 讲字节 多少字节
                is->audio_no_data = 0;
            }
            is->audio_buf_index = 0;
        }
        if (is->audio_buf_size == 0)
        {
            continue;
        }
        //根据缓冲区剩余大小量力而行
        len1 = is->audio_buf_size - is->audio_buf_index;
        if (len1 > len)  // len = 3000 < len1 4096
            len1 = len;
        if(is->audio_buf) {
            memcpy(stream, (uint8_t *) is->audio_buf + is->audio_buf_index, len1);
        }else
        {
            memset(stream, 0, len1);
        }
        len -= len1;
        stream += len1;
        /* 更新is->audio_buf_index，指向audio_buf中未被拷贝到stream的数据（剩余数据）的起始位置 */
        is->audio_buf_index += len1;
    }
    is->audio_write_buf_size = is->audio_buf_size - is->audio_buf_index;
    if(!isnan(is->audio_clock)){
        set_clock_at(&is->audclk,
                     is->audio_clock - (double)(2 * is->audio_hw_buf_size + is->audio_write_buf_size) / is->audio_tgt.bytes_per_sec,
                     is->audio_clock_serial,
                     is->audio_callback_time / 1000000.0);
        sync_clock_to_slave(&is->extclk, &is->audclk);
    }
}

int FFPlayer::audio_open(int64_t wanted_channel_layout, int wanted_nb_channels,
                         int wanted_sample_rate,
                         struct AudioParams *audio_hw_params) {
    SDL_AudioSpec wanted_spec;
    wanted_spec.freq=wanted_sample_rate;
    wanted_spec.format=AUDIO_S16SYS;//采样点格式
    wanted_spec.channels=wanted_nb_channels;//2通道
    wanted_spec.silence=0;
    wanted_spec.samples=2048;//23.2ms -> 46.4ms 每次读取的采样数量，多久产生一次回调和samples
    wanted_spec.callback=sdl_audio_callback;
    wanted_spec.userdata=this;

    if(SDL_OpenAudio(&wanted_spec,NULL)!=0){
        std::cout<<"Failed to open audio device,"<<SDL_GetError()<<std::endl;
        return -1;
    }

    // wanted_spec是期望的参数，spec是实际的参数，wanted_spec和spec都是SDL中的结构。
    // 此处audio_hw_params是FFmpeg中的参数，输出参数供上级函数使用
    // audio_hw_params保存的参数，就是在做重采样的时候要转成的格式。
    audio_hw_params->fmt = AV_SAMPLE_FMT_S16;
    audio_hw_params->freq = wanted_spec.freq;
    audio_hw_params->channel_layout = wanted_channel_layout;
    audio_hw_params->channels =  wanted_spec.channels;
    if (audio_hw_params->channel_layout == 0)
    {
        audio_hw_params->channel_layout =
                av_get_default_channel_layout(audio_hw_params->channels);
       std::cout << "layout is 0, force change to " << audio_hw_params->channel_layout<<std::endl;
    }
    /* audio_hw_params->frame_size这里只是计算一个采样点占用的字节数 */
    audio_hw_params->frame_size = av_samples_get_buffer_size(NULL, audio_hw_params->channels,
                                                             1, audio_hw_params->fmt, 1);
    audio_hw_params->bytes_per_sec = av_samples_get_buffer_size(NULL, audio_hw_params->channels,
                                                                audio_hw_params->freq,
                                                                audio_hw_params->fmt, 1);
    if (audio_hw_params->bytes_per_sec <= 0 || audio_hw_params->frame_size <= 0) {
        av_log(NULL, AV_LOG_ERROR, "av_samples_get_buffer_size failed\n");
        return -1;
    }
    // 比如2帧数据，一帧就是1024个采样点， 1024*2*2 * 2 = 8192字节
    return wanted_spec.size;	/* SDL内部缓存的数据字节, samples * channels *byte_per_sample */
}

void FFPlayer::audio_close() {
    SDL_CloseAudio();
}

double FFPlayer::vp_duration(Frame *vp, Frame *nextvp)
{
    if (vp->serial == nextvp->serial)
    {
        double duration = nextvp->pts - vp->pts;
        if (std::isnan(duration) || duration <= 0 || duration > max_frame_duration)
        {
            return vp->duration ;
        }
        else
        {
            return duration ;
        }
    }
    else
    {
        return 0.0;
    }
}
double FFPlayer::compute_target_delay(double delay)
{
    double sync_threshold, diff = 0;
    /* update delay to follow master synchronisation source */
    if (get_master_sync_type() != AV_SYNC_VIDEO_MASTER)
    {
        /* if video is slave, we try to correct big delays by
        duplicating or deleting a frame */
        diff = get_clock(&vidclk) - get_master_clock();
        /* skip or repeat frame. We take into account the
        delay to compute the threshold. I still don't know
        if it is the best guess */
        sync_threshold = FFMAX(AV_SYNC_THRESHOLD_MIN, FFMIN(AV_SYNC_THRESHOLD_MAX, delay));
     //   std::cout<<"sync_threshold="<<sync_threshold<<std::endl;
        if (!std::isnan(diff) && fabs(diff) < max_frame_duration)
        {
            if (diff <= -sync_threshold)
            {
                delay = FFMAX(0, delay + diff);
              // delay = delay + diff;  // 视频慢：增加delay
            }
            else if (diff >= sync_threshold && delay > AV_SYNC_FRAMEDUP_THRESHOLD)
            {
                delay = delay + diff;
            }
            else if (diff >= sync_threshold)
            {
                delay = 2 * delay;
            }
        }
    }
    av_log(NULL, AV_LOG_TRACE, "video: delay=%0.3f A-V=%f\n",
           delay, -diff);
   // std::cout<<"video: delay="<<delay<<" ,A-V="<<-diff<<std::endl;
    return delay;
}

void FFPlayer::update_video_pts(double pts, int64_t pos, int serial)
{
    /* update current video pts */
    set_clock(&vidclk, pts, serial);
    sync_clock_to_slave(&extclk, &vidclk);
}
void FFPlayer::video_refresh(double *remaining_time) {
    // 定义当前帧和上一帧的指针
    Frame *vp = nullptr, *lastvp = nullptr;
    // 目前我们先是只有队列里面有视频帧可以播放，就先播放出来
    // 判断有没有视频画面
    if (video_st)
    {
        retry:
        if (frame_queue_nb_remaining(&pictq) == 0)
        { // 返回视频帧队列中剩余的帧数
            // nothing to do, no picture to display in the queue
            video_no_data = 1; // 没有数据可读
        }
        else
        {
            video_no_data = 0; // 有数据可读
            double last_duration, duration, delay;
            /* dequeue the picture */
            lastvp = frame_queue_peek_last(&pictq);
//            screenshot(lastvp->frame);
            vp = frame_queue_peek(&pictq);
            if (vp->serial != videoq.serial)
            { // 检查当前帧的序列号是否与视频队列的序列号匹配
                frame_queue_next(&pictq);
                goto retry;
            }
            if (lastvp->serial != vp->serial)
            { // 检查上一帧的序列号是否与当前帧的序列号匹配
                frame_timer = av_gettime_relative() / 1000000.0;
            }
            if (paused)
            {
                goto display;
            }
            last_duration = vp_duration(lastvp, vp); // 上一帧的持续时间
//                         std::cout << "last_duration ......" << last_duration;
            delay = compute_target_delay(last_duration); // 计算目标延迟
//                         std::cout << ", delay ......" << delay;
            double time = av_gettime_relative() / 1000000.0; // 获取当前时间
//                        std::cout<<",time...."<<time<<std::endl;
            if (isnan(frame_timer) || time < frame_timer)
                frame_timer = time;
            if (time < frame_timer + delay)
            {
                //                  LOG(INFO) << "(frame_timer + delay) - time " << frame_timer + delay - time;
                *remaining_time = FFMIN(frame_timer + delay - time, *remaining_time);
                goto display;
            }
            frame_timer += delay; // 更新帧计时器
            if (delay > 0 && time - frame_timer > AV_SYNC_THRESHOLD_MAX)
            {
                frame_timer = time;
            }
            SDL_LockMutex(pictq.mutex);
            if (!std::isnan(vp->pts))
            {
                update_video_pts(vp->pts, vp->pos, vp->serial); // 更新视频时间戳
            }
            SDL_UnlockMutex(pictq.mutex);
            if (frame_queue_nb_remaining(&pictq) > 1)
            {
                Frame *nextvp = frame_queue_peek_next(&pictq);
                duration = vp_duration(vp, nextvp);
                if (!step && (framedrop > 0 || (framedrop && get_master_sync_type() != AV_SYNC_VIDEO_MASTER)) && time > frame_timer + duration)
                {
                    frame_drops_late++;
                    frame_queue_next(&pictq); // 移动到队列中的下一个帧
                    goto retry;
                }
            }
            frame_queue_next(&pictq);
            force_refresh = 1;
          //  SDL_LockMutex(play_mutex);
            if (step) {
                step = 0;
            }
           // SDL_UnlockMutex(play_mutex);
        }
        display:
        /* display picture */
        if (force_refresh && pictq.rindex_shown)
        {
//            if (vp)
//            {
//                // 调用视频刷新回调函数
//                if (video_refresh_callback_)
//                {
//                    video_refresh_callback_(vp);
//                }
//            }
            video_display();
        }
    }
    force_refresh = 0;

}



/* display the current picture, if any */
void FFPlayer::video_display()
{
    if (!window)
        video_open();
    if (renderer)
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        video_image_display();
        SDL_RenderPresent(renderer);
    }

}

int FFPlayer::realloc_texture(SDL_Texture **texture, Uint32 new_format, int new_width, int new_height, SDL_BlendMode blendmode, int init_texture)
{
    Uint32 format;
    int access, w, h;
    if (SDL_QueryTexture(*texture, &format, &access, &w, &h) < 0 || new_width != w || new_height != h || new_format != format) {
        void *pixels;
        int pitch;
        SDL_DestroyTexture(*texture);
        if (!(*texture = SDL_CreateTexture(renderer, new_format, SDL_TEXTUREACCESS_STREAMING, new_width, new_height)))
            return -1;
        if (SDL_SetTextureBlendMode(*texture, blendmode) < 0)
            return -1;
        if (init_texture) {
            if (SDL_LockTexture(*texture, NULL, &pixels, &pitch) < 0)
                return -1;
            memset(pixels, 0, pitch * new_height);
            SDL_UnlockTexture(*texture);
        }
    }
    return 0;
}

void FFPlayer::calculate_display_rect(SDL_Rect *rect,
                                      int scr_xleft, int scr_ytop, int scr_width, int scr_height,
                                      int pic_width, int pic_height, AVRational pic_sar)
{
    float aspect_ratio;
    int width, height, x, y;

    if (pic_sar.num == 0)
        aspect_ratio = 0;
    else
        aspect_ratio = av_q2d(pic_sar);

    if (aspect_ratio <= 0.0)
        aspect_ratio = 1.0;
    aspect_ratio *= (float)pic_width / (float)pic_height;

    /* XXX: we suppose the screen has a 1.0 pixel ratio */
    height = scr_height;
    width = lrint(height * aspect_ratio) & ~1;
    if (width > scr_width) {
        width = scr_width;
        height = lrint(width / aspect_ratio) & ~1;
    }
    x = (scr_width - width) / 2;
    y = (scr_height - height) / 2;
    rect->x = scr_xleft + x;
    rect->y = scr_ytop + y;
    rect->w = FFMAX(width, 1);
    rect->h = FFMAX(height, 1);
}

int FFPlayer::upload_texture(SDL_Texture *tex, AVFrame *frame, struct SwsContext **img_convert_ctx) {
    int ret = 0;
    switch (frame->format) {
        case AV_PIX_FMT_YUV420P:
            if (frame->linesize[0] < 0 || frame->linesize[1] < 0 || frame->linesize[2] < 0) {
                av_log(NULL, AV_LOG_ERROR, "Negative linesize is not supported for YUV.\n");
                return -1;
            }
            ret = SDL_UpdateYUVTexture(tex, NULL, frame->data[0], frame->linesize[0],
                                       frame->data[1], frame->linesize[1],
                                       frame->data[2], frame->linesize[2]);
            break;
        case AV_PIX_FMT_BGRA:
            if (frame->linesize[0] < 0) {
                ret = SDL_UpdateTexture(tex, NULL, frame->data[0] + frame->linesize[0] * (frame->height - 1), -frame->linesize[0]);
            }
            else {
                ret = SDL_UpdateTexture(tex, NULL, frame->data[0], frame->linesize[0]);
            }
            break;
        default:
            /* This should only happen if we are not using avfilter... */
            *img_convert_ctx = sws_getCachedContext(*img_convert_ctx,
                                                    frame->width, frame->height, (AVPixelFormat)frame->format, frame->width, frame->height,
                                                    AV_PIX_FMT_BGRA, SWS_BICUBIC, NULL, NULL, NULL);
            if (*img_convert_ctx != NULL) {
                uint8_t *pixels[4];
                int pitch[4];
                if (!SDL_LockTexture(tex, NULL, (void **)pixels, pitch)) {
                    sws_scale(*img_convert_ctx, (const uint8_t * const *)frame->data, frame->linesize,
                              0, frame->height, pixels, pitch);
                    SDL_UnlockTexture(tex);
                }
            }
            else {
                av_log(NULL, AV_LOG_FATAL, "Cannot initialize the conversion context\n");
                ret = -1;
            }
            break;
    }
    return ret;
}

//显示视频画面
void FFPlayer::video_image_display()
{
    Frame *vp;
    SDL_Rect rect;

    vp = frame_queue_peek_last(&pictq);

    calculate_display_rect(&rect, xleft, ytop, width, height, vp->width, vp->height, vp->sar);

    if (!vp->uploaded) {
        int sdl_pix_fmt = vp->frame->format == AV_PIX_FMT_YUV420P ? SDL_PIXELFORMAT_YV12 : SDL_PIXELFORMAT_ARGB8888;
        if (realloc_texture(&vid_texture, sdl_pix_fmt, vp->frame->width, vp->frame->height, SDL_BLENDMODE_NONE, 0) < 0)
            return;
        if (upload_texture(vid_texture, vp->frame, &img_convert_ctx) < 0)
            return;
        vp->uploaded = 1;
        vp->flip_v = vp->frame->linesize[0] < 0;

//        //通知宽高变化
//        if (m_nFrameW != vp->frame->width || m_nFrameH != vp->frame->height)
//        {
//            m_nFrameW = vp->frame->width;
//            m_nFrameH = vp->frame->height;
//            emit SigFrameDimensionsChanged(m_nFrameW, m_nFrameH);
//        }
    }

    SDL_RenderCopyEx(renderer, vid_texture, NULL, &rect, 0, NULL, (SDL_RendererFlip)(vp->flip_v ? SDL_FLIP_VERTICAL : 0));

}

int FFPlayer::video_open()
{
    int w, h;

    w = width;
    h = height;

    if (!window) {
        int flags = SDL_WINDOW_SHOWN;
        flags |= SDL_WINDOW_RESIZABLE;
        window = SDL_CreateWindowFrom(play_wid);
        SDL_GetWindowSize(window, &w, &h);//初始宽高设置为显示控件宽高
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
        if (window) {
            SDL_RendererInfo info;
            if (!renderer)
                renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
            if (!renderer) {
                av_log(NULL, AV_LOG_WARNING, "Failed to initialize a hardware accelerated renderer: %s\n", SDL_GetError());
                renderer = SDL_CreateRenderer(window, -1, 0);
            }
            if (renderer) {
                if (!SDL_GetRendererInfo(renderer, &info))
                    av_log(NULL, AV_LOG_VERBOSE, "Initialized %s renderer.\n", info.name);
            }
        }
    }
    else {
        SDL_SetWindowSize(window, w, h);
    }

    if (!window || !renderer) {
        av_log(NULL, AV_LOG_FATAL, "SDL: could not set video mode - exiting\n");
        stream_close();
    }

    return 0;
}


void FFPlayer::setVideoWin(void* win,int src_width, int src_height)
{
    play_wid=win;
    width=src_width;
    height=src_height;
}

void FFPlayer::AddVideoRefreshCallback(
        std::function<int(const Frame *)> callback) {
    video_refresh_callback_=callback;
}
#define REFRESH_RATE 0.01
int FFPlayer::video_refresh_thread() {
    double remaining_time=0.0;
    while(!abort_request){
        if(remaining_time>0.0)
            av_usleep((int)(int64_t)(remaining_time*1000000.0));
        remaining_time=REFRESH_RATE;
        video_refresh(&remaining_time);
    }
    return 0;
}

double FFPlayer::get_master_clock() {
    double val;
    switch (get_master_sync_type()) {
        case AV_SYNC_VIDEO_MASTER:
            val= get_clock(&vidclk);
            break;
        case AV_SYNC_AUDIO_MASTER:
            val= get_clock(&audclk);
            break;
        default:
            val = get_clock(&extclk);
            break;
    }
    return val;
}

int FFPlayer::get_master_sync_type() {
    if(av_sync_type==AV_SYNC_VIDEO_MASTER){
        if(video_st)
            return AV_SYNC_VIDEO_MASTER;
        else
            return AV_SYNC_AUDIO_MASTER;
    }else if(av_sync_type==AV_SYNC_AUDIO_MASTER){
        if(audio_st)
            return AV_SYNC_AUDIO_MASTER;
        else if(video_st)
            return AV_SYNC_VIDEO_MASTER;
        else
            return AV_SYNC_EXTERNAL_CLOCK;
    }
}

// 暂停的请求
int FFPlayer::ffp_pause_l()
{
    toggle_pause(1);
    return 0;
}

void FFPlayer::toggle_pause(int pause_on) {
    toggle_pause_l(pause_on);
}

void FFPlayer::toggle_pause_l(int pause_on) {
    if(pause_req&&!pause_on){
        set_clock(&vidclk, get_clock(&vidclk),vidclk.serial);
        set_clock(&audclk, get_clock(&audclk),audclk.serial);
    }
    pause_req=pause_on;
    auto_resume=!pause_on;
    stream_update_pause_l();
    step=0;

}

void FFPlayer::stream_update_pause_l() {
    if(!step&&(pause_req||buffering_on)){
        stream_toggle_pause_l(1);
    } else{
        stream_toggle_pause_l(0);
    }
}

void FFPlayer::stream_toggle_pause_l(int pause_on) {
    if(paused&&!pause_on){
        frame_timer+=av_gettime_relative()/1000000.0-vidclk.last_updated;
        if (read_pause_return != AVERROR(ENOSYS)) {
            vidclk.paused = 0;
        }
        set_clock(&vidclk, get_clock(&vidclk),vidclk.serial);
        set_clock(&audclk, get_clock(&audclk),audclk.serial);
    }else{

    }
    set_clock(&extclk, get_clock(&extclk), extclk.serial);
    if(step&&(pause_req||buffering_on)){
        paused=vidclk.paused=extclk.paused=pause_on;
    } else{
        paused=audclk.paused=vidclk.paused=extclk.paused=pause_on;
    }
}

float FFPlayer::ffp_get_playback_rate() {
    return 0;
}

int FFPlayer::stream_has_enough_packets(AVStream *st, int stream_id, PacketQueue *queue) {
    return stream_id < 0 ||
           queue->abort_request ||
           (st->disposition & AV_DISPOSITION_ATTACHED_PIC) ||
           queue->nb_packets > MIN_FRAMES && (!queue->duration || av_q2d(st->time_base) * queue->duration > 1.0);
}

int FFPlayer::ffp_seek_to_l(long msec) {
    int64_t start_time=0;
    int64_t seek_pos= milliseconds_to_fftime(msec);
    int64_t duration= milliseconds_to_fftime(ffp_get_duration_l());
    if(duration>0&&seek_pos>=duration){
        toggle_pause(1);
        ffp_notify_msg1(this,FFP_MSG_SEEK_COMPLETE);
        return 0;
    }
    start_time=ic->start_time;
    if(start_time>0&&start_time!=AV_NOPTS_VALUE){
        seek_pos+=start_time;
    }
    stream_seek(seek_pos,0,0);
    return 0;
}

long FFPlayer::ffp_get_duration_l() {
    if(!ic){
        return 0;
    }
    int64_t duration= fftime_to_milliseconds(ic->duration);
    if(duration<0){
        return 0;
    }
    return (long)duration;
}

void FFPlayer::stream_seek(int64_t pos, int64_t rel, int seek_by_bytes) {
    if(!seek_req){
        seek_pos=pos;
        seek_rel=rel;
        seek_flags&=~AVSEEK_FLAG_BYTE;
        if(seek_by_bytes){
            seek_flags|=AVSEEK_FLAG_BYTE;
        }
        seek_req=1;
        SDL_CondSignal(continue_read_thread);
    }
}

long FFPlayer::ffp_get_current_position_l() {
    if (!ic)
    {
        return 0;
    }
    int64_t start_time = ic->start_time; // 起始时间 一般为0
    int64_t start_diff = 0;
    if (start_time > 0 && start_time != AV_NOPTS_VALUE)
    {
        start_diff = fftime_to_milliseconds(start_time); // 返回只需ms这个级别的
    }
    int64_t pos = 0;
    double pos_clock = get_master_clock(); // 获取当前时钟
    // 如果是seek操作，强制更新时钟
     if (std::isnan(pos_clock))
    {
        pos = fftime_to_milliseconds(seek_pos);
    }
    else
    {
        pos = pos_clock * 1000; // 转成msg
    }
    if (pos < 0 || pos < start_diff)
    {
        return 0;
    }
    int64_t adjust_pos = pos - start_diff;
    return (long)adjust_pos ;
}

int FFPlayer::ffp_forward_to_l(long incr) {
    ffp_forward_or_back_to_l(incr);
    return 0;
}

int FFPlayer::ffp_back_to_l(long incr) {
    ffp_forward_or_back_to_l(incr);
    return 0;
}

int FFPlayer::ffp_forward_or_back_to_l(long incr) {
    double pos;
    if(seek_by_bytes){
        pos=-1;
        if(pos<0&&video_stream>=0){
            pos= frame_queue_last_pos(&pictq);
        }
        if(pos<0&&audio_stream>=0){
            pos= frame_queue_last_pos(&sampq);
        }
        if(pos<0){
            pos= avio_tell(ic->pb);
        }
        if(ic->bit_rate){
            incr*=ic->bit_rate/8.0;
        } else{
            incr*=180000.0;
        }
        pos+=incr;
        stream_seek(pos,incr,1);
    } else{
        pos=get_master_clock();//单位是秒
        if(isnan(pos)){
            pos=(double)seek_pos/AV_TIME_BASE;
        }
        pos+=incr;//单位转成秒
        if(ic->start_time!=AV_NOPTS_VALUE&&pos<ic->start_time/(double)AV_TIME_BASE){
            pos=ic->start_time/(double)AV_TIME_BASE;
        }
        stream_seek((int64_t)(pos*AV_TIME_BASE),(int64_t)(incr*AV_TIME_BASE),0);
    }
    return 0;
}



int Decoder::decoder_start(enum AVMediaType codec_type, const char *thread_name, void *arg) {
    packet_queue_start(queue_);
    //创建线程
   if(AVMEDIA_TYPE_VIDEO==codec_type)
       decoder_thread_=new std::thread(&Decoder::video_thread,this,arg);
   else if(AVMEDIA_TYPE_AUDIO==codec_type)
       decoder_thread_=new std::thread(&Decoder::audio_thread,this,arg);
   else
       return -1;
    return 0;
}

void Decoder::decoder_abort(FrameQueue *fq) {

    packet_queue_abort(queue_);//请求退出包队列
    frame_queue_signal(fq);//唤醒阻塞的帧队列
    if(decoder_thread_&&decoder_thread_->joinable()){
        decoder_thread_->join();//等待解码线程退出
        delete decoder_thread_;
        decoder_thread_=NULL;
    }
    packet_queue_flush(queue_);

}

void Decoder::deccoder_destroy() {
    av_packet_unref(&pkt_);
    avcodec_free_context(&avctx_);
}

int Decoder::decoder_decode_frame(AVFrame *frame) {
    int ret = AVERROR(EAGAIN);
    for (;;)
    {
        AVPacket pkt;
        // 1. 流连续情况下获取解码后的帧
        if (queue_->serial == pkt_serial_)
        { // 1.1 先判断是否是同一播放序列的数据
            do
            {
                if (queue_->abort_request)
                {
                    return -1; // 是否请求退出
                }
                // 1.2. 获取解码帧
                switch (avctx_->codec_type)
                {
                    case AVMEDIA_TYPE_VIDEO:
                        ret = avcodec_receive_frame(avctx_, frame);
                        if (ret >= 0)
                        {
                            if (decoder_reorder_pts == -1)
                            {
                                frame->pts = frame->best_effort_timestamp;
                            }
                            else if (!decoder_reorder_pts)
                            {
                                frame->pts = frame->pkt_dts;
                            }
                        }
                        break;
                    case AVMEDIA_TYPE_AUDIO:
                        ret = avcodec_receive_frame(avctx_, frame);
                        if (ret >= 0)
                        {
                            AVRational tb = {1, frame->sample_rate}; //
                            if (frame->pts != AV_NOPTS_VALUE)
                            {
                                // 如果frame->pts正常则先将其从pkt_timebase转成{1, frame->sample_rate}
                                // pkt_timebase实质就是stream->time_base
                                frame->pts = av_rescale_q(frame->pts, avctx_->pkt_timebase, tb);
                            }
                            else if (next_pts != AV_NOPTS_VALUE)
                            {
                                // 如果frame->pts不正常则使用上一帧更新的next_pts和next_pts_tb
                                // 转成{1, frame->sample_rate}
                                frame->pts = av_rescale_q(next_pts, next_pts_tb, tb);
                            }
                            if (frame->pts != AV_NOPTS_VALUE)
                            {
                                // 根据当前帧的pts和nb_samples预估下一帧的pts
                                next_pts = frame->pts + frame->nb_samples;
                                next_pts_tb = tb; // 设置timebase
                            }
                        }
                        break;
                    default:
                        break;
                }

                // 1.3. 检查解码是否已经结束，解码结束返回0
                if (ret == AVERROR_EOF)
                {
                    finished_ = pkt_serial_;
                    std::cout<< "avcodec_flush_buffers pkt_serial:" << pkt_serial_<<std::endl;
                    avcodec_flush_buffers(avctx_);
                    return 0;
                }
                // 1.4. 正常解码返回1
                if (ret >= 0)
                {
                    return 1;
                }
            } while (ret != AVERROR(EAGAIN)); // 1.5 没帧可读时ret返回EAGIN，需要继续送packet
        }
        // 2 获取一个packet，如果播放序列不一致(数据不连续)则过滤掉“过时”的packet
        do
        {
//             2.1 如果没有数据可读则唤醒read_thread, 实际是continue_read_thread SDL_cond
            if (queue_->nb_packets == 0) {
                // 没有数据可读
                SDL_CondSignal(m_empty_queue_cond);// 通知read_thread放入packet
                std::cout<<"queue_->nb_packets == 0"<<std::endl;
            }
//             2.2 如果还有pending的packet则使用它
            if (packet_pending_)
            {
                av_packet_move_ref(&pkt, &pkt_);
                packet_pending_ = 0;
            }
            else
            {
                // 2.3 阻塞式读取packet
                if (packet_queue_get(queue_, &pkt, 1, &pkt_serial_) < 0)
                {
                    return -1;
                }
            }

            if (queue_->serial != pkt_serial_)
            {
                std::cout << "discontinue:queue->serial:" << queue_->serial << ", pkt_serial:" << pkt_serial_<<std::endl;
                av_packet_unref(&pkt); // fixed me? 释放要过滤的packet
            }
        } while (queue_->serial != pkt_serial_); // 如果不是同一播放序列(流不连续)则继续读取
        // 3 将packet送入解码器
        if (pkt.data == flush_pkt.data)
        { //
            // when seeking or when switching to a different stream
            avcodec_flush_buffers(avctx_); // 清空里面的缓存帧
            finished_ = 0;                 // 重置为0
            next_pts = start_pts;          // 主要用在了audio
            next_pts_tb = start_pts_tb;    // 主要用在了audio
        }
        else
        {
            if (avcodec_send_packet(avctx_, &pkt) == AVERROR(EAGAIN))
            {
                packet_pending_ = 1;
                av_packet_move_ref(&pkt_, &pkt);
            }
            av_packet_unref(&pkt); // 一定要自己去释放音视频数据
        }
    }
}

static int get_video_frame(FFPlayer *ffp,AVFrame *frame) {
    int got_picture;
    if((got_picture= ffp->viddec.decoder_decode_frame(frame))<0){
        return -1;
    }

//    if (got_picture) {
//        // 2. 分析获取到的该帧是否要drop掉, 该机制的目的是在放入帧队列前先drop掉过时的视频帧
//        double dpts = NAN;
//
//        if (frame->pts != AV_NOPTS_VALUE)
//            dpts = av_q2d(ffp->video_st->time_base) * frame->pts;
//
//        frame->sample_aspect_ratio = av_guess_sample_aspect_ratio(ffp->ic, ffp->video_st, frame);
//
//        if (ffp->framedrop>0 || (ffp->framedrop && ffp->get_master_sync_type() != AV_SYNC_VIDEO_MASTER)) {
//            if (frame->pts != AV_NOPTS_VALUE) {
//                double diff = dpts - ffp->get_master_clock();
//                if (!std::isnan(diff) && fabs(diff) < AV_NOSYNC_THRESHOLD &&
//                    ffp->viddec.pkt_serial_ == ffp->vidclk.serial &&
//                    ffp->videoq.nb_packets) {
//                    av_frame_unref(frame);
//                    got_picture = 0;
//                }
//            }
//        }
//    }

    return got_picture;
}

int Decoder::queue_picture(FrameQueue *fq, AVFrame *src_frame, double pts, double duration, int64_t pos, int serial) {
    Frame *vp;

    if (!(vp = frame_queue_peek_writable(fq))) // 检测队列是否有可写空间
        return -1;      // 请求退出则返回-1
    // 执行到这步说已经获取到了可写入的Frame
    vp->sar = src_frame->sample_aspect_ratio;
    vp->uploaded = 0;

    vp->width = src_frame->width;
    vp->height = src_frame->height;
    vp->format = src_frame->format;

    vp->pts = pts;
    vp->duration = duration;
    vp->pos = pos;
    vp->serial = serial;


    av_frame_move_ref(vp->frame, src_frame); // 将src中所有数据转移到dst中，并复位src。
    frame_queue_push(fq);   // 更新写索引位置
    return 0;
}

int Decoder::audio_thread(void *arg)
{
    FFPlayer *is = (FFPlayer *)arg;
    AVFrame *frame = av_frame_alloc(); // 分配解码帧
    Frame *af;
    int got_frame = 0; // 是否读取到帧
    AVRational tb;     // timebase
    int ret = 0;
    if (!frame)
    {
        return AVERROR(ENOMEM);
    }
    do
    {
        // 获取缓存情况
      //  is->ffp_audio_statistic_l();
        // 1. 读取解码帧
        if ((got_frame = decoder_decode_frame(frame)) < 0)
        {                 // 是否获取到一帧数据
            goto the_end; // < =0 abort
        }
        if (got_frame)
        {
            AVRational tb;
            tb.num = 1;
            tb.den = avctx_->sample_rate;
            avctx_->time_base = tb;
            // 设置为sample_rate为timebase
            // 2. 获取可写Frame
            if (!(af = frame_queue_peek_writable(&is->sampq)))
            { // 获取可写帧
                goto the_end;
            }
            // 3. 设置Frame并放入FrameQueue
            af->pts = (frame->pts == AV_NOPTS_VALUE) ? NAN : frame->pts * av_q2d(tb); // 转换时间戳
            af->pos = frame->pkt_pos;
            af->serial = is->auddec.pkt_serial_;
            AVRational rational;
            rational.num = frame->nb_samples;
            rational.den = frame->sample_rate;
            af->duration = av_q2d(rational);
            av_frame_move_ref(af->frame, frame);
            frame_queue_push(&is->sampq); // 代表队列真正插入一帧数据
        }
    } while (ret >= 0 || ret == AVERROR(EAGAIN) || ret == AVERROR_EOF);
    the_end:
    av_frame_free(&frame);
    return ret;
}

int Decoder::video_thread(void *arg) {
    FFPlayer* is=(FFPlayer*)arg;
    AVFrame *frame=av_frame_alloc();
    double pts;
    double duration;
    int ret;
    AVRational tb=is->video_st->time_base;
    AVRational frame_rate= av_guess_frame_rate(is->ic,is->video_st,NULL);
    if(!frame)
        return AVERROR(ENOMEM);
    for (; ;) {
        ret= get_video_frame(is,frame);
        if(ret<0)
            goto the_end;
        if(!ret)
            continue;
        duration=(frame_rate.num&&frame_rate.den? av_q2d({frame_rate.den,frame_rate.num}):0);
        pts=(frame->pts==AV_NOPTS_VALUE)?NAN:frame->pts* av_q2d(tb);
        //将解码后的视频帧插入队列
        ret= queue_picture(&is->pictq,frame,pts,duration,frame->pkt_pos,is->viddec.pkt_serial_);
        av_frame_unref(frame);
        if(ret<0)
            goto the_end;
    }
the_end:
    av_frame_free(&frame);
    return 0;
}

Decoder::Decoder() {
    memset(&pkt_, 0, sizeof(pkt_));  // 等效初始化 pkt
}

Decoder::~Decoder() {

}

void Decoder::decoder_init(AVCodecContext *avctx, PacketQueue *queue, SDL_cond *empty_queue_cond) {
    avctx_=avctx;
    queue_=queue;
    m_empty_queue_cond=empty_queue_cond;
    start_pts=AV_NOPTS_VALUE;
}
