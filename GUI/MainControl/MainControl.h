#pragma once

#include <QtWidgets/QMainWindow>
#include <QVBoxLayout>
#include <qpushbutton.h>
#include <unordered_map>
#include <qstring.h>
#include <qscrollarea.h>
#include <QScrollBar>
#include <stack>
#include <QPropertyAnimation>
#include <QButtonGroup>
#include "ui_MainControl.h"
#include "CustomTitleBar.h"
#include "../PlayMedia/PlayMedia.h"
#include "../MusicWidget/MusicWidget.h"
#include "../VideoWidget/videoWidget.h"


class MainControl 
    : public QMainWindow
{
    Q_OBJECT

public:
    MainControl(QWidget *parent = nullptr);
    ~MainControl();

    void MainControlWidgetShow();
    void PlayListWidgetShow(const bool& _flag);

private slots:

    // 左侧导航栏按钮点击事件
    void SlotLeftBarClicked(QAbstractButton* _btn);

private:

    // 初始化Ui
    void InitUi();

    // 初始化连接
    void InitConnect();

    // 打开qss文件
    QString OpenQssFile(std::string _qssFile);

    // 设置qss
    void SettingQss(QString _qss);


    // 音乐播放器
    void MusicWidget();

    // 视频
    void VideoWidget();

    // 天气
    void WeatherWidget();

    // 摄像头
    void CameraWidget();

    // 传感器
    void SensorWidget();

    // 网络设置
    void NetWorkWidget();

private:


    Ui::MainControlClass ui;

    Peeling* peeling_widget_;

    CustomTitleBar*         customTitleBar_;                // 自定义标题栏

    QButtonGroup*           left_bar_btn_group_;             // 管理所有左侧导航栏按钮

    QPropertyAnimation* animation;

    QWidget* playlistSidebar_;

    PlayMedia* player;

    musicWidget* musicPlayer_;

    videoWidget* videoPlayer_;

    bool isHiddenPlayList=true;
    // <左侧导航栏按钮的objectname, stackwidget的索引>
    std::unordered_map<std::string, int>    object_name_idx_;   // 左侧导航栏按钮的objectname与stackedwidget的索引

    std::stack<int> back_;

    std::stack<int> forward_;

protected:
    virtual void moveEvent(QMoveEvent* event) override;
    bool eventFilter(QObject* obj, QEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
};
