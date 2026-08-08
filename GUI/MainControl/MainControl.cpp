#include "MainControl.h"
#include<QScreen>
#include<QDebug>
#include<QMargins>
#include<QGraphicsDropShadowEffect>
MainControl::MainControl(QWidget *parent)
    : QMainWindow(parent)
    , left_bar_btn_group_(new QButtonGroup)
{
    ui.setupUi(this);

    InitUi();

}

MainControl::~MainControl()
{

}

void MainControl::MainControlWidgetShow()
{

    MusicWidget();


    VideoWidget();


    WeatherWidget();


    CameraWidget();


    SensorWidget();


    NetWorkWidget();


    this->show();

    InitConnect();
}



void MainControl::InitUi()
{
    this->setGeometry(100, 200, 1000, 480);

    setWindowFlags(Qt::FramelessWindowHint);

    customTitleBar_ = new CustomTitleBar(this);

    customTitleBar_->setMinimumWidth(1000);

    setMenuWidget(customTitleBar_);


    QFile qssFile(":/GUI/MainControl/left_bar_btn.qss");
    if (qssFile.exists()) {

        qssFile.open(QFile::ReadOnly);

        QString qss = StdString2QString(qssFile.readAll());

        SettingQss(qss);

        qssFile.close();
    }


    left_bar_btn_group_->addButton(ui.btn_music, 0);
    left_bar_btn_group_->addButton(ui.btn_video, 1);
    left_bar_btn_group_->addButton(ui.btn_weather, 2);
    left_bar_btn_group_->addButton(ui.btn_camera, 3);
    left_bar_btn_group_->addButton(ui.btn_album, 4);
    left_bar_btn_group_->addButton(ui.btn_sensor, 5);
    left_bar_btn_group_->addButton(ui.btn_network, 6);


    object_name_idx_[QString2StdString(ui.btn_music->objectName())] = 0.;
    object_name_idx_[QString2StdString(ui.btn_video->objectName())] = 1;
    object_name_idx_[QString2StdString(ui.btn_weather->objectName())] = 2;
    object_name_idx_[QString2StdString(ui.btn_camera->objectName())] = 3;
    object_name_idx_[QString2StdString(ui.btn_album->objectName())] = 4;
    object_name_idx_[QString2StdString(ui.btn_sensor->objectName())] = 5;
    object_name_idx_[QString2StdString(ui.btn_network->objectName())] = 6;


    left_bar_btn_group_->setExclusive(true);

    connect(left_bar_btn_group_, QOverload<QAbstractButton*>::of(&QButtonGroup::buttonClicked), this, &MainControl::SlotLeftBarClicked);
    // ---------------------------------------------------------

    QPushButton* clickedBtn = qobject_cast<QPushButton*>(left_bar_btn_group_->button(0));
    clickedBtn->setChecked(true);

    back_.push(0);

    ui.stackedWidget->installEventFilter(this);


    peeling_widget_= new Peeling();

}

void MainControl::InitConnect()
{
    connect(customTitleBar_, &CustomTitleBar::SignalForwardAndBackWard, [=](const bool& _flag) {
        
        if (_flag)
        {
            if (back_.size() == 0 || back_.size() == 1)
                return;

            forward_.push(back_.top());

            back_.pop();

            ui.stackedWidget->setCurrentIndex(back_.top());

			QPushButton* clickedBtn = qobject_cast<QPushButton*>(left_bar_btn_group_->button(back_.top()));
			clickedBtn->setChecked(true);
        }
        else
        {
            if (forward_.size() == 0)
                return;

            ui.stackedWidget->setCurrentIndex(forward_.top());

			QPushButton* clickedBtn = qobject_cast<QPushButton*>(left_bar_btn_group_->button(forward_.top()));
			clickedBtn->setChecked(true);

            back_.push(forward_.top());

            forward_.pop();
        }
    });

    connect(customTitleBar_, &CustomTitleBar::SignalPeelingShow, [=](const bool& _flag) {
        if (_flag) {
            peeling_widget_->setParent(ui.stackedWidget);
            QPoint Pos(ui.stackedWidget->width() - peeling_widget_->width(),
                ui.stackedWidget->y());
            peeling_widget_->move(Pos);
            peeling_widget_->show();
        }
        else {
            peeling_widget_->hide();
        }
        });

    connect(peeling_widget_, &Peeling::SignalSetCustomWidgetQss, customTitleBar_,[=](const std::string& _qssFileName) {
        customTitleBar_->SettingQss(_qssFileName);
        });

    connect(ui.btn_video, &QPushButton::clicked,ui.playMusicWidget,[=](){
        player->playerPause();
        ui.playMusicWidget->hide();
    });
    connect(ui.btn_music, &QPushButton::clicked,ui.playMusicWidget,[=](){
        ui.playMusicWidget->show();
    });
}


QString MainControl::OpenQssFile(std::string _qssFile)
{
    QString filePath = AppPath + StdString2QString(_qssFile);
    QFile qssFile(filePath);
    if (!qssFile.open(QFile::ReadOnly | QFile::Text))
        return "";

    QString qss = StdString2QString(qssFile.readAll());

    qssFile.close();

    return qss;
}


void MainControl::SettingQss(QString _qss)
{
    ui.btn_music->setStyleSheet(_qss);
    ui.btn_video->setStyleSheet(_qss);
    ui.btn_weather->setStyleSheet(_qss);
    ui.btn_camera->setStyleSheet(_qss);
    ui.btn_album->setStyleSheet(_qss);
    ui.btn_sensor->setStyleSheet(_qss);
    ui.btn_network->setStyleSheet(_qss);

}




void MainControl::SlotLeftBarClicked(QAbstractButton* _btn)
{
    QPushButton* clickedBtn = qobject_cast<QPushButton*>(_btn);

    ui.stackedWidget->setCurrentIndex(object_name_idx_[QString2StdString(clickedBtn->objectName())]);

    back_.push(object_name_idx_[QString2StdString(clickedBtn->objectName())]);
}


void MainControl::moveEvent(QMoveEvent* event) 
{
    QMainWindow::moveEvent(event);

}


void MainControl::resizeEvent(QResizeEvent* event)
{
    Q_UNUSED(event);
    if (!peeling_widget_->isHidden()) {
        peeling_widget_->hide();
        customTitleBar_->setBtnSkinChecked(false);
    }
    if (!isHiddenPlayList) {
        PlayListWidgetShow(false);
        player->setBtnPlayListChecked(false);
        isHiddenPlayList = true;
    }
    
    QWidget::resizeEvent(event);
}


bool MainControl::eventFilter(QObject* obj, QEvent* event)  {
        if (obj == ui.stackedWidget && event->type() == QEvent::MouseButtonPress) {
            QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
            QPoint clickPos = mouseEvent->pos();
            
            if (!peeling_widget_->isHidden()) {
                QRect peelingRect = peeling_widget_->geometry();

                if (!peelingRect.contains(clickPos)) {           
                    peeling_widget_->hide(); 
                    customTitleBar_->setBtnSkinChecked(false);
                }
            }

            if (!isHiddenPlayList) {

                QRect playlistRect = playlistSidebar_->geometry();
                // 检查点击是否发生在 peeling_widget_ 之外
                if (!playlistRect.contains(clickPos)) {
                    PlayListWidgetShow(false);
                    player->setBtnPlayListChecked(false);
                    isHiddenPlayList = true;
                }

            }

        }

        return QObject::eventFilter(obj, event);
    }



void MainControl::PlayListWidgetShow(const bool& _flag)
{

    playlistSidebar_ = player->GetPlayListWidget()->GetWidget();
    playlistSidebar_->setParent(ui.MusicPage);
    playlistSidebar_->resize(320, ui.stackedWidget->height());
    QPoint showPos(ui.stackedWidget->width() - playlistSidebar_->width(),
                   ui.stackedWidget->y());
    QPoint hidePos(ui.stackedWidget->width(),
                   ui.stackedWidget->y());
    playlistSidebar_->show();
    animation = new QPropertyAnimation(playlistSidebar_, "pos");
    animation->setDuration(300);

    // 添加阴影效果
    auto* shadow = new QGraphicsDropShadowEffect;
    shadow->setBlurRadius(10);
    shadow->setColor(Qt::black);
    shadow->setOffset(0);
    playlistSidebar_->setGraphicsEffect(shadow);
    if (_flag) {
        animation->setEndValue(showPos);
        animation->setStartValue(hidePos);
        animation->start();
        isHiddenPlayList = false;
    }
    else {
        animation->setEndValue(hidePos);
        animation->setStartValue(showPos);
        animation->start();
        isHiddenPlayList = true;
        // 连接动画完毕信号到 hide() 方法
        QObject::connect(animation, &QPropertyAnimation::finished, playlistSidebar_, &QWidget::hide);
    }

}

void MainControl::MusicWidget() {
    musicPlayer_=new musicWidget(ui.MusicPage);
    player=new PlayMedia();
    player->setRecord( std::bind(&WidgetRecord::Start, musicPlayer_->recorder()),
                       std::bind(&WidgetRecord::Stop, musicPlayer_->recorder()),
                       [recorder=musicPlayer_->recorder()](const QImage &image ){
                           recorder->SetImage(image);
    });
    player->setLyric(
            [lyric = musicPlayer_->lyricWidget()](const QString& path, const QString& name){
                lyric->LoadLyricFile(path, name);
            },
            [lyric = musicPlayer_->lyricWidget()](qint64 pos){
                lyric->ChangePostion(pos);
            },
            [lyric = musicPlayer_->lyricWidget()](int pos){
                lyric->SetLyricPostion(pos);
            }
    );


    QVBoxLayout* playMusicLayout = new QVBoxLayout;
    ui.playMusicWidget->setLayout(playMusicLayout);
    playMusicLayout->addWidget(player->GetWidget());
    connect(player,&PlayMedia::SignalPlayListShow,this,[=](bool checked){
        PlayListWidgetShow(checked);
    });

}

void MainControl::WeatherWidget() {

}

void MainControl::CameraWidget() {

}

void MainControl::SensorWidget() {

}

void MainControl::NetWorkWidget() {

}

void MainControl::VideoWidget() {
    videoPlayer_=new videoWidget(ui.VideoPage);
    QHBoxLayout *horLayoutCentor = new QHBoxLayout(ui.VideoPage);
    horLayoutCentor->addWidget(videoPlayer_);

}

