#include "PlayMedia.h"
#include <QDir>
#include <QMouseEvent>
#include "mySlider.h"
#include "ScrollingTextItem.h"

PlayMedia::PlayMedia(QWidget *parent)
	: QWidget(parent), ignorePositionChanges(false)
{
	ui.setupUi(this);
	InitGui();

    m_ffmpeg = new QFFmpegObject(this);
    ScanDirMedias(AudioMusicFile);
}

PlayMedia::~PlayMedia()
{}




void PlayMedia::InitGui()
{

    QFile file(":/GUI/PlayMedia/playMediaStyles.qss");

    if (file.exists()) {

        file.open(QFile::ReadOnly);
        QString styleSheet = QLatin1String(file.readAll());

        this->setStyleSheet(styleSheet);
        file.close();
    }

    playerList_=new PlayList();
	
	mediaPlayerInit();


	InitConnect();
}

void PlayMedia::InitConnect()
{

	connect(ui.lastMusicBtn, SIGNAL(clicked()),
		this, SLOT(btn_previous_clicked()));
	connect(ui.playMusicBtn, SIGNAL(clicked()),
		this, SLOT(btn_play_clicked()));
	connect(ui.nextMusicBtn, SIGNAL(clicked()),
		this, SLOT(btn_next_clicked()));


	connect(player_,
		SIGNAL(stateChanged(QMediaPlayer::State)),
		this,
		SLOT(mediaPlayerStateChanged(QMediaPlayer::State)));
	connect(player_, SIGNAL(durationChanged(qint64)),
		this,
		SLOT(musicPlayerDurationChanged(qint64)));
	connect(player_,
		SIGNAL(positionChanged(qint64)),
		this,
		SLOT(mediaPlayerPositionChanged(qint64)));


	connect(ui.horizontalSlider, SIGNAL(sliderReleased()),
		this, SLOT(durationSliderReleased()));
	connect(ui.horizontalSlider, SIGNAL(SliderDraggingUpdateTime(int)),
			this, SLOT(SliderDraggingChangeMediaTime(int)));
	connect(ui.horizontalSlider, &QSlider::sliderPressed, this, [=] {
		handleUserInteractionStart();
		});

    connect(ui.playListButton, &QPushButton::clicked, [this](bool checked) {
       emit SignalPlayListShow(checked);
    });




//	connect(ui.playMusicBtn, SIGNAL(clicked()),
//		this, SLOT(OnPlayOrPause()));
	ui.playMusicBtn->setCheckable(true);
	ui.likeBtn->setCheckable(true);
	ui.playListButton->setCheckable(true);
	ui.headLabel->setPixmap(QPixmap(QString::fromUtf8(":/res/ic_cd.png")));
}

void PlayMedia::mediaPlayerInit()
{
	player_ = new QMediaPlayer(this);
    connect(playerList_, SIGNAL(signalMediaChanged(QString,QString,QImage)), this, SLOT(SltCurrentMediaChanged(QString,QString,QImage)));
    player_->setPlaylist(playerList_->playList());

}


void PlayMedia::SltCurrentMediaChanged(const QString &name, const QString &path,const QImage &image)
{

    QString songtext=name;
    QString singertext = QString();

    QGraphicsScene* scene = new QGraphicsScene(this);

    ScrollingTextItem* scrollingText = new ScrollingTextItem();
    scrollingText->setTextAndWidth(songtext, singertext, ui.SongSingerView->width());
    scene->addItem(scrollingText);
    ui.SongSingerView->setScene(scene);

    if(image.isNull()){
        ui.headLabel->setPixmap(QString::fromUtf8(":/res/ic_cd.png"));

    }else{
        QPixmap m_pixmapArtist;
        m_pixmapArtist = QPixmap::fromImage(image);
        m_pixmapArtist = m_pixmapArtist.scaled(55, 55, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        ui.headLabel->setPixmap(m_pixmapArtist);
    }
    if(m_recordSetImageFunc)
        m_recordSetImageFunc(image);
    player_->play();
    if(m_recordStartFunc)
        m_recordStartFunc();

    if(m_LoadLyricFileFunc)
        m_LoadLyricFileFunc(name,path);
}

void PlayMedia::btn_play_clicked()
{
	if (!playerList_->playList()->isEmpty()) {
		int state = player_->state();

		switch (state) {
		case QMediaPlayer::StoppedState:
			player_->play();
            if(m_recordStartFunc)
                m_recordStartFunc();
			break;

		case QMediaPlayer::PlayingState:

			player_->pause();
            if(m_recordStopFunc)
                m_recordStopFunc();
			break;

		case QMediaPlayer::PausedState:
			player_->play();
            if(m_recordStartFunc)
                    m_recordStartFunc();
			break;
		}
	}
	else {

		player_->pause();
        if(m_recordStopFunc)
            m_recordStopFunc();
	}
}

void PlayMedia::btn_next_clicked()
{
	if (!playerList_->playList()->isEmpty()) {
		player_->stop();
		int count = playerList_->playList()->mediaCount();
		if (0 == count)
			return;

        playerList_->playList()->next();
		player_->play();
        if(m_recordStartFunc)
            m_recordStartFunc();
	}
}

void PlayMedia::btn_previous_clicked()
{
	if (!playerList_->playList()->isEmpty()) {
		player_->stop();
		int count = playerList_->playList()->mediaCount();
		if (0 == count)
			return;

        playerList_->playList()->previous();
		player_->play();
        if(m_recordStartFunc)
            m_recordStartFunc();
	}
}

void PlayMedia::mediaPlayerStateChanged(
	QMediaPlayer::State
	state)
{
	switch (state) {
	case QMediaPlayer::StoppedState:
		ui.playMusicBtn->setChecked(false);
		break;

	case QMediaPlayer::PlayingState:
		ui.playMusicBtn->setChecked(true);
		break;

	case QMediaPlayer::PausedState:
		ui.playMusicBtn->setChecked(false);
		break;
	}
}



void PlayMedia::musicPlayerDurationChanged(
	qint64 duration)
{
	ui.horizontalSlider->setRange(0, duration / 1000);
	int second = duration / 1000;
	int minute = second / 60;
	second %= 60;

	QString mediaDuration;
	mediaDuration.clear();

	if (minute >= 10)
		mediaDuration = QString::number(minute, 10);
	else
		mediaDuration = "0" + QString::number(minute, 10);

	if (second >= 10)
		mediaDuration = mediaDuration
		+ ":" + QString::number(second, 10);
	else
		mediaDuration = mediaDuration
		+ ":0" + QString::number(second, 10);

	ui.endTime->setText(mediaDuration);
}

void PlayMedia::mediaPlayerPositionChanged(
	qint64 position)
{
	if (!ignorePositionChanges) {
		ui.horizontalSlider->setValue(position / 1000);
		//qDebug() << "mediaPlayerPositionChanged";
		int second = position / 1000;
		int minute = second / 60;
		second %= 60;

		QString mediaPosition;
		mediaPosition.clear();

		if (minute >= 10)
			mediaPosition = QString::number(minute, 10);
		else
			mediaPosition = "0" + QString::number(minute, 10);

		if (second >= 10)
			mediaPosition = mediaPosition
			+ ":" + QString::number(second, 10);
		else
			mediaPosition = mediaPosition
			+ ":0" + QString::number(second, 10);

		ui.startTime->setText(mediaPosition);
        if(m_ChangeLyricPostionFunc)
            m_ChangeLyricPostionFunc(position);
	}
}


void PlayMedia::durationSliderReleased()
{

	handleUserInteractionEnd();
	player_->setPosition(static_cast<qint64>(ui.horizontalSlider->value()) * 1000);
    if(m_SetLyricPostionFunc)
        m_SetLyricPostionFunc(static_cast<qint64>(ui.horizontalSlider->value()) * 1000);
}


void PlayMedia::SliderDraggingChangeMediaTime(int value) {
	int second = value;
	int minute = second / 60;
	second %= 60;

	QString mediaPosition;
	mediaPosition.clear();

	if (minute >= 10)
		mediaPosition = QString::number(minute, 10);
	else
		mediaPosition = "0" + QString::number(minute, 10);

	if (second >= 10)
		mediaPosition = mediaPosition
		+ ":" + QString::number(second, 10);
	else
		mediaPosition = mediaPosition
		+ ":0" + QString::number(second, 10);


	ui.startTime->setText(mediaPosition);
	
}

void PlayMedia::handleUserInteractionStart() {
	ignorePositionChanges = true;
}

void PlayMedia::handleUserInteractionEnd() {
	ignorePositionChanges = false;
}


void PlayMedia::setBtnPlayListChecked(bool checked) {
	ui.playListButton->setChecked(checked);
}

QWidget *PlayMedia::GetWidget() {
    return this;
}

PlayList *PlayMedia::GetPlayListWidget() {
    return playerList_;
}


void PlayMedia::setLyric(std::function<void(const QString &, const QString &)> LoadLyricFileFunc,
                         std::function<void(qint64)> ChangeLyricPostionFunc,
                         std::function<void(int)> SetLyricPostionFunc) {
    m_LoadLyricFileFunc=LoadLyricFileFunc;
    m_ChangeLyricPostionFunc=ChangeLyricPostionFunc;
    m_SetLyricPostionFunc=SetLyricPostionFunc;

}

void PlayMedia::setRecord(std::function<void(void)> recordStartFunc, std::function<void(void)> recordStopFunc,
                          std::function<void(const QImage &)> recordSetImageFunc) {
    m_recordStartFunc=recordStartFunc;
    m_recordStopFunc=recordStopFunc;
    m_recordSetImageFunc=recordSetImageFunc;
}


void PlayMedia::ScanDirMedias(const QString &path)
{
    QDir dir(path);
    if (!dir.exists()) return;
    dir.setFilter(QDir::Dirs| QDir::Files);
    dir.setSorting(QDir::DirsFirst);
    QFileInfoList list = dir.entryInfoList();
    for (int i = 0; i < list.size(); i++) {
        QFileInfo fileInfo = list.at(i);
        if (fileInfo.fileName() == "."|| fileInfo.fileName() == "..") { continue; }

        if (fileInfo.isDir()) {
            ScanDirMedias(fileInfo.filePath());
        }
        else if (fileInfo.suffix() == "mp3") {
            QString strName = fileInfo.baseName().toLocal8Bit().constData();
            QString strPath = fileInfo.absoluteFilePath().toLocal8Bit().constData();
            QImage image = m_ffmpeg->getAritstPic(strPath);
            m_ffmpeg->getMP3Info(strPath);
            playerList_->playList()->addMedia(QUrl::fromLocalFile(strPath));

            if(image.isNull()){
                playerList_->setPlayListItem(new PlayListItem(strPath,strName));
            }else{
                playerList_->setPlayListItem(new PlayListItem(strPath,strName,image));
            }

        }
    }
}


void PlayMedia::playerPause() {
    player_->pause();
    if(m_recordStopFunc)
        m_recordStopFunc();
    ui.playMusicBtn->setChecked(false);
}
