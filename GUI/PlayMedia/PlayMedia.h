#pragma once

#include <QWidget>
#include <QCoreApplication>
#include <QPixmap>
#include <QMediaPlayer>
#include <QMediaPlaylist>
#include <QTimer>

#include "MusicBeans.h"
#include "ui_PlayMedia.h"
#include "../PlayList/PlayList.h"
#include "qffmpegobject.h"
#include <functional>


#define		AppPath		QCoreApplication::applicationDirPath()
#define     AudioMusicFile	"/../../C_Programe/MusicPlay/x64/Debug/musics"

class PlayMedia
	: public QWidget
{
	Q_OBJECT

public:
    PlayMedia(QWidget *parent = nullptr);
	~PlayMedia();
    QWidget* GetWidget();
    void setBtnPlayListChecked(bool checked);
    PlayList* GetPlayListWidget();
    void setRecord(std::function<void(void)>recordStartFunc,std::function<void(void)>recordStopFunc,  std::function<void(const QImage &image)>recordSetImageFunc);
    void setLyric(std::function<void(const QString&,const QString&)>LoadLyricFileFunc,std::function<void(qint64)>ChangeLyricPostionFunc,std::function<void(int)>SetLyricPostionFunc);
    void ScanDirMedias(const QString &path);
    void playerPause();
signals:
   void SignalPlayListShow(bool checked);

private:

	void InitGui();
	void InitConnect();
	void mediaPlayerInit();
	void handleUserInteractionStart();
	void handleUserInteractionEnd();


private slots:

	void btn_play_clicked();

	void btn_next_clicked();

	void btn_previous_clicked();

	void mediaPlayerStateChanged(QMediaPlayer::State);

	void musicPlayerDurationChanged(qint64 duration);

	void mediaPlayerPositionChanged(qint64 position);

	void durationSliderReleased();

	void SliderDraggingChangeMediaTime(int value);

    void SltCurrentMediaChanged(const QString &name, const QString &path,const QImage &image);




private:
	Ui::PlayMediaClass ui;

	QMediaPlayer* player_;

    PlayList* playerList_;

	QString		audioFilePath;
	bool ignorePositionChanges;

    QFFmpegObject* m_ffmpeg;
    std::function<void(void)>m_recordStartFunc;
    std::function<void(void)>m_recordStopFunc;
    std::function<void(const QImage &image)>m_recordSetImageFunc;
    std::function<void(const QString&,const QString&)>m_LoadLyricFileFunc;
    std::function<void(qint64)>m_ChangeLyricPostionFunc;
    std::function<void(int)>m_SetLyricPostionFunc;



};
