
#include "MainControl.h"
#include <QApplication>
#include <QTextCodec>
extern "C"
{
#include "libavcodec/avcodec.h"
#include "libavformat/avformat.h"
#include "libavfilter/avfilter.h"
}


extern "C"
{
#pragma comment (lib, "avcodec.lib")
#pragma comment (lib, "avdevice.lib")
#pragma comment (lib, "avfilter.lib")
#pragma comment (lib, "avformat.lib")
#pragma comment (lib, "avutil.lib")
#pragma comment (lib, "swresample.lib")
#pragma comment (lib, "swscale.lib")
#pragma comment (lib, "SDL2.lib")
}

#undef main
int main(int argc, char *argv[])
{

    const char*version = av_version_info();
    qDebug()  <<"QT-VERSION:" << version;
    QApplication a(argc, argv);
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF8"));
    MainControl w;
#ifdef __arm__
    w.showFullScreen();
#else
    w.MainControlWidgetShow();
#endif

    return a.exec();
}
