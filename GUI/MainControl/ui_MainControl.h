/********************************************************************************
** Form generated from reading UI file 'MainControl.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINCONTROL_H
#define UI_MAINCONTROL_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainControlClass
{
public:
    QWidget *centralWidget;
    QGridLayout *gridLayout_3;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents;
    QGridLayout *gridLayout;
    QPushButton *btn_network;
    QPushButton *btn_album;
    QPushButton *btn_camera;
    QPushButton *btn_video;
    QPushButton *btn_sensor;
    QPushButton *btn_music;
    QPushButton *btn_weather;
    QWidget *playMusicWidget;
    QStackedWidget *stackedWidget;
    QWidget *MusicPage;
    QWidget *VideoPage;
    QWidget *WeatherPage;
    QWidget *CameraPage;
    QWidget *AlbumPage;
    QWidget *SensorPage;
    QWidget *NetPage;

    void setupUi(QMainWindow *MainControlClass)
    {
        if (MainControlClass->objectName().isEmpty())
            MainControlClass->setObjectName(QString::fromUtf8("MainControlClass"));
        MainControlClass->resize(1273, 650);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::MinimumExpanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(MainControlClass->sizePolicy().hasHeightForWidth());
        MainControlClass->setSizePolicy(sizePolicy);
        QIcon icon;
        icon.addFile(QString::fromUtf8("../../res/\346\240\207\351\242\230\346\240\217/\346\240\207\351\242\230.png"), QSize(), QIcon::Normal, QIcon::Off);
        MainControlClass->setWindowIcon(icon);
        MainControlClass->setStyleSheet(QString::fromUtf8(""));
        centralWidget = new QWidget(MainControlClass);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        sizePolicy.setHeightForWidth(centralWidget->sizePolicy().hasHeightForWidth());
        centralWidget->setSizePolicy(sizePolicy);
        centralWidget->setAutoFillBackground(true);
        gridLayout_3 = new QGridLayout(centralWidget);
        gridLayout_3->setSpacing(6);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        gridLayout_3->setSizeConstraint(QLayout::SetMinimumSize);
        gridLayout_3->setVerticalSpacing(6);
        gridLayout_3->setContentsMargins(-1, 1, -1, 1);
        scrollArea = new QScrollArea(centralWidget);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        sizePolicy.setHeightForWidth(scrollArea->sizePolicy().hasHeightForWidth());
        scrollArea->setSizePolicy(sizePolicy);
        scrollArea->setMinimumSize(QSize(150, 500));
        scrollArea->setMaximumSize(QSize(16777215, 16777215));
        scrollArea->setStyleSheet(QString::fromUtf8("border: none;\n"
"background-color: rgb(255, 255, 255);"));
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 170, 572));
        sizePolicy.setHeightForWidth(scrollAreaWidgetContents->sizePolicy().hasHeightForWidth());
        scrollAreaWidgetContents->setSizePolicy(sizePolicy);
        gridLayout = new QGridLayout(scrollAreaWidgetContents);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setHorizontalSpacing(7);
        gridLayout->setVerticalSpacing(1);
        gridLayout->setContentsMargins(11, 0, -1, 11);
        btn_network = new QPushButton(scrollAreaWidgetContents);
        btn_network->setObjectName(QString::fromUtf8("btn_network"));
        QSizePolicy sizePolicy1(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(btn_network->sizePolicy().hasHeightForWidth());
        btn_network->setSizePolicy(sizePolicy1);
        btn_network->setMinimumSize(QSize(150, 30));
        btn_network->setMaximumSize(QSize(16777215, 16777215));
        btn_network->setFocusPolicy(Qt::NoFocus);
        QIcon icon1;
        icon1.addFile(QString::fromUtf8("../../res/\345\267\246\344\276\247\345\257\274\350\210\252\346\240\217/\346\224\266\350\227\217.png"), QSize(), QIcon::Normal, QIcon::Off);
        btn_network->setIcon(icon1);
        btn_network->setCheckable(true);

        gridLayout->addWidget(btn_network, 6, 0, 1, 1);

        btn_album = new QPushButton(scrollAreaWidgetContents);
        btn_album->setObjectName(QString::fromUtf8("btn_album"));
        sizePolicy1.setHeightForWidth(btn_album->sizePolicy().hasHeightForWidth());
        btn_album->setSizePolicy(sizePolicy1);
        btn_album->setMinimumSize(QSize(150, 30));
        btn_album->setMaximumSize(QSize(16777215, 16777215));
        btn_album->setFocusPolicy(Qt::NoFocus);
        QIcon icon2;
        icon2.addFile(QString::fromUtf8("../../res/\345\267\246\344\276\247\345\257\274\350\210\252\346\240\217/\346\234\200\350\277\221\346\222\255\346\224\276.png"), QSize(), QIcon::Normal, QIcon::Off);
        btn_album->setIcon(icon2);
        btn_album->setCheckable(true);

        gridLayout->addWidget(btn_album, 4, 0, 1, 1);

        btn_camera = new QPushButton(scrollAreaWidgetContents);
        btn_camera->setObjectName(QString::fromUtf8("btn_camera"));
        sizePolicy1.setHeightForWidth(btn_camera->sizePolicy().hasHeightForWidth());
        btn_camera->setSizePolicy(sizePolicy1);
        btn_camera->setMinimumSize(QSize(150, 30));
        btn_camera->setMaximumSize(QSize(16777215, 16777215));
        btn_camera->setFocusPolicy(Qt::NoFocus);
        QIcon icon3;
        icon3.addFile(QString::fromUtf8("../../res/\345\267\246\344\276\247\345\257\274\350\210\252\346\240\217/\346\234\254\345\234\260\344\270\216\344\270\213\350\275\275.png"), QSize(), QIcon::Normal, QIcon::Off);
        btn_camera->setIcon(icon3);
        btn_camera->setCheckable(true);

        gridLayout->addWidget(btn_camera, 3, 0, 1, 1);

        btn_video = new QPushButton(scrollAreaWidgetContents);
        btn_video->setObjectName(QString::fromUtf8("btn_video"));
        sizePolicy1.setHeightForWidth(btn_video->sizePolicy().hasHeightForWidth());
        btn_video->setSizePolicy(sizePolicy1);
        btn_video->setMinimumSize(QSize(150, 30));
        btn_video->setMaximumSize(QSize(16777215, 16777215));
        btn_video->setFocusPolicy(Qt::NoFocus);
        btn_video->setCheckable(true);

        gridLayout->addWidget(btn_video, 1, 0, 1, 1);

        btn_sensor = new QPushButton(scrollAreaWidgetContents);
        btn_sensor->setObjectName(QString::fromUtf8("btn_sensor"));
        sizePolicy1.setHeightForWidth(btn_sensor->sizePolicy().hasHeightForWidth());
        btn_sensor->setSizePolicy(sizePolicy1);
        btn_sensor->setMinimumSize(QSize(150, 30));
        btn_sensor->setMaximumSize(QSize(16777215, 16777215));
        btn_sensor->setFocusPolicy(Qt::NoFocus);
        QIcon icon4;
        icon4.addFile(QString::fromUtf8("../../res/\345\267\246\344\276\247\345\257\274\350\210\252\346\240\217/\344\272\221\347\233\230.png"), QSize(), QIcon::Normal, QIcon::Off);
        btn_sensor->setIcon(icon4);
        btn_sensor->setCheckable(true);

        gridLayout->addWidget(btn_sensor, 5, 0, 1, 1);

        btn_music = new QPushButton(scrollAreaWidgetContents);
        btn_music->setObjectName(QString::fromUtf8("btn_music"));
        sizePolicy1.setHeightForWidth(btn_music->sizePolicy().hasHeightForWidth());
        btn_music->setSizePolicy(sizePolicy1);
        btn_music->setMinimumSize(QSize(150, 30));
        btn_music->setMaximumSize(QSize(16777215, 16777215));
        btn_music->setFocusPolicy(Qt::NoFocus);
        btn_music->setStyleSheet(QString::fromUtf8(""));
        btn_music->setCheckable(true);
        btn_music->setChecked(false);

        gridLayout->addWidget(btn_music, 0, 0, 1, 1);

        btn_weather = new QPushButton(scrollAreaWidgetContents);
        btn_weather->setObjectName(QString::fromUtf8("btn_weather"));
        sizePolicy1.setHeightForWidth(btn_weather->sizePolicy().hasHeightForWidth());
        btn_weather->setSizePolicy(sizePolicy1);
        btn_weather->setMinimumSize(QSize(150, 30));
        btn_weather->setMaximumSize(QSize(16777215, 16777215));
        btn_weather->setFocusPolicy(Qt::NoFocus);
        btn_weather->setCheckable(true);

        gridLayout->addWidget(btn_weather, 2, 0, 1, 1);

        scrollArea->setWidget(scrollAreaWidgetContents);

        gridLayout_3->addWidget(scrollArea, 0, 0, 1, 1);

        playMusicWidget = new QWidget(centralWidget);
        playMusicWidget->setObjectName(QString::fromUtf8("playMusicWidget"));
        playMusicWidget->setEnabled(true);
        sizePolicy1.setHeightForWidth(playMusicWidget->sizePolicy().hasHeightForWidth());
        playMusicWidget->setSizePolicy(sizePolicy1);
        playMusicWidget->setMinimumSize(QSize(800, 70));
        playMusicWidget->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));

        gridLayout_3->addWidget(playMusicWidget, 1, 0, 1, 2);

        stackedWidget = new QStackedWidget(centralWidget);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        sizePolicy.setHeightForWidth(stackedWidget->sizePolicy().hasHeightForWidth());
        stackedWidget->setSizePolicy(sizePolicy);
        stackedWidget->setMinimumSize(QSize(600, 500));
        stackedWidget->setMaximumSize(QSize(16777215, 16777215));
        stackedWidget->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        MusicPage = new QWidget();
        MusicPage->setObjectName(QString::fromUtf8("MusicPage"));
        sizePolicy.setHeightForWidth(MusicPage->sizePolicy().hasHeightForWidth());
        MusicPage->setSizePolicy(sizePolicy);
        stackedWidget->addWidget(MusicPage);
        VideoPage = new QWidget();
        VideoPage->setObjectName(QString::fromUtf8("VideoPage"));
        stackedWidget->addWidget(VideoPage);
        WeatherPage = new QWidget();
        WeatherPage->setObjectName(QString::fromUtf8("WeatherPage"));
        stackedWidget->addWidget(WeatherPage);
        CameraPage = new QWidget();
        CameraPage->setObjectName(QString::fromUtf8("CameraPage"));
        stackedWidget->addWidget(CameraPage);
        AlbumPage = new QWidget();
        AlbumPage->setObjectName(QString::fromUtf8("AlbumPage"));
        stackedWidget->addWidget(AlbumPage);
        SensorPage = new QWidget();
        SensorPage->setObjectName(QString::fromUtf8("SensorPage"));
        stackedWidget->addWidget(SensorPage);
        NetPage = new QWidget();
        NetPage->setObjectName(QString::fromUtf8("NetPage"));
        stackedWidget->addWidget(NetPage);

        gridLayout_3->addWidget(stackedWidget, 0, 1, 1, 1);

        MainControlClass->setCentralWidget(centralWidget);
        playMusicWidget->raise();
        stackedWidget->raise();
        scrollArea->raise();

        retranslateUi(MainControlClass);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainControlClass);
    } // setupUi

    void retranslateUi(QMainWindow *MainControlClass)
    {
        MainControlClass->setWindowTitle(QCoreApplication::translate("MainControlClass", "\346\205\247\346\236\227", nullptr));
        btn_network->setText(QCoreApplication::translate("MainControlClass", "\347\275\221\347\273\234\350\256\276\347\275\256", nullptr));
        btn_album->setText(QCoreApplication::translate("MainControlClass", "\347\233\270\345\206\214", nullptr));
        btn_camera->setText(QCoreApplication::translate("MainControlClass", "\346\221\204\345\203\217\345\244\264", nullptr));
        btn_video->setText(QCoreApplication::translate("MainControlClass", "\350\247\206\351\242\221\346\222\255\346\224\276\345\231\250", nullptr));
        btn_sensor->setText(QCoreApplication::translate("MainControlClass", "\344\274\240\346\204\237\345\231\250", nullptr));
        btn_music->setText(QCoreApplication::translate("MainControlClass", "\351\237\263\344\271\220\346\222\255\346\224\276\345\231\250", nullptr));
        btn_weather->setText(QCoreApplication::translate("MainControlClass", "\345\244\251\346\260\224", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainControlClass: public Ui_MainControlClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINCONTROL_H
