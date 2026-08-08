/********************************************************************************
** Form generated from reading UI file 'PlayMedia.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLAYMEDIA_H
#define UI_PLAYMEDIA_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>
#include "mySlider.h"

QT_BEGIN_NAMESPACE

class Ui_PlayMediaClass
{
public:
    QGridLayout *gridLayout;
    QSpacerItem *horizontalSpacer_5;
    QLabel *endTime;
    QHBoxLayout *horizontalLayout;
    QPushButton *colletcButton;
    QPushButton *downloadButton;
    QSpacerItem *horizontalSpacer_3;
    QSpacerItem *horizontalSpacer_4;
    mySlider *horizontalSlider;
    QLabel *startTime;
    QHBoxLayout *horizontalLayout_1;
    QSpacerItem *horizontalSpacer;
    QPushButton *likeBtn;
    QPushButton *lastMusicBtn;
    QPushButton *playMusicBtn;
    QPushButton *nextMusicBtn;
    QPushButton *playModeButton;
    QSpacerItem *horizontalSpacer_2;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *lyricButton;
    QPushButton *volumeButton;
    QPushButton *playListButton;
    QLabel *headLabel;
    QGraphicsView *SongSingerView;

    void setupUi(QWidget *PlayMediaClass)
    {
        if (PlayMediaClass->objectName().isEmpty())
            PlayMediaClass->setObjectName(QString::fromUtf8("PlayMediaClass"));
        PlayMediaClass->setWindowModality(Qt::NonModal);
        PlayMediaClass->setEnabled(true);
        PlayMediaClass->resize(1000, 70);
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(PlayMediaClass->sizePolicy().hasHeightForWidth());
        PlayMediaClass->setSizePolicy(sizePolicy);
        PlayMediaClass->setMinimumSize(QSize(0, 60));
        PlayMediaClass->setMaximumSize(QSize(16777215, 90));
        gridLayout = new QGridLayout(PlayMediaClass);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setVerticalSpacing(2);
        gridLayout->setContentsMargins(-1, 2, -1, 2);
        horizontalSpacer_5 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer_5, 1, 6, 1, 1);

        endTime = new QLabel(PlayMediaClass);
        endTime->setObjectName(QString::fromUtf8("endTime"));
        sizePolicy.setHeightForWidth(endTime->sizePolicy().hasHeightForWidth());
        endTime->setSizePolicy(sizePolicy);

        gridLayout->addWidget(endTime, 1, 5, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        colletcButton = new QPushButton(PlayMediaClass);
        colletcButton->setObjectName(QString::fromUtf8("colletcButton"));
        colletcButton->setCursor(QCursor(Qt::PointingHandCursor));
        QIcon icon;
        icon.addFile(QString::fromUtf8("images/collect.png"), QSize(), QIcon::Normal, QIcon::Off);
        colletcButton->setIcon(icon);

        horizontalLayout->addWidget(colletcButton);

        downloadButton = new QPushButton(PlayMediaClass);
        downloadButton->setObjectName(QString::fromUtf8("downloadButton"));
        downloadButton->setCursor(QCursor(Qt::PointingHandCursor));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8("images/download.png"), QSize(), QIcon::Normal, QIcon::Off);
        downloadButton->setIcon(icon1);

        horizontalLayout->addWidget(downloadButton);

        horizontalSpacer_3 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_3);


        gridLayout->addLayout(horizontalLayout, 1, 1, 1, 1);

        horizontalSpacer_4 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer_4, 1, 2, 1, 1);

        horizontalSlider = new mySlider(PlayMediaClass);
        horizontalSlider->setObjectName(QString::fromUtf8("horizontalSlider"));
        horizontalSlider->setMinimumSize(QSize(500, 0));
        horizontalSlider->setCursor(QCursor(Qt::PointingHandCursor));
        horizontalSlider->setMouseTracking(true);
        horizontalSlider->setPageStep(0);
        horizontalSlider->setOrientation(Qt::Horizontal);

        gridLayout->addWidget(horizontalSlider, 1, 4, 1, 1);

        startTime = new QLabel(PlayMediaClass);
        startTime->setObjectName(QString::fromUtf8("startTime"));
        sizePolicy.setHeightForWidth(startTime->sizePolicy().hasHeightForWidth());
        startTime->setSizePolicy(sizePolicy);

        gridLayout->addWidget(startTime, 1, 3, 1, 1);

        horizontalLayout_1 = new QHBoxLayout();
        horizontalLayout_1->setSpacing(6);
        horizontalLayout_1->setObjectName(QString::fromUtf8("horizontalLayout_1"));
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_1->addItem(horizontalSpacer);

        likeBtn = new QPushButton(PlayMediaClass);
        likeBtn->setObjectName(QString::fromUtf8("likeBtn"));
        likeBtn->setMinimumSize(QSize(20, 0));
        likeBtn->setCursor(QCursor(Qt::PointingHandCursor));
        likeBtn->setStyleSheet(QString::fromUtf8("border-radius:20px;"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8("images/btn_favorite_no.png"), QSize(), QIcon::Normal, QIcon::Off);
        likeBtn->setIcon(icon2);
        likeBtn->setCheckable(true);
        likeBtn->setChecked(false);

        horizontalLayout_1->addWidget(likeBtn);

        lastMusicBtn = new QPushButton(PlayMediaClass);
        lastMusicBtn->setObjectName(QString::fromUtf8("lastMusicBtn"));
        lastMusicBtn->setCursor(QCursor(Qt::PointingHandCursor));
        lastMusicBtn->setStyleSheet(QString::fromUtf8("border-radius:15px;"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8("images/outline_previous.png"), QSize(), QIcon::Normal, QIcon::Off);
        lastMusicBtn->setIcon(icon3);
        lastMusicBtn->setCheckable(false);
        lastMusicBtn->setChecked(false);

        horizontalLayout_1->addWidget(lastMusicBtn);

        playMusicBtn = new QPushButton(PlayMediaClass);
        playMusicBtn->setObjectName(QString::fromUtf8("playMusicBtn"));
        playMusicBtn->setCursor(QCursor(Qt::PointingHandCursor));
        playMusicBtn->setMouseTracking(false);
        playMusicBtn->setStyleSheet(QString::fromUtf8("border-radius:15px;"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8("images/outline_play.png"), QSize(), QIcon::Normal, QIcon::Off);
        playMusicBtn->setIcon(icon4);
        playMusicBtn->setCheckable(true);
        playMusicBtn->setChecked(false);

        horizontalLayout_1->addWidget(playMusicBtn);

        nextMusicBtn = new QPushButton(PlayMediaClass);
        nextMusicBtn->setObjectName(QString::fromUtf8("nextMusicBtn"));
        nextMusicBtn->setCursor(QCursor(Qt::PointingHandCursor));
        nextMusicBtn->setStyleSheet(QString::fromUtf8("border-radius:15px;"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8("images/outline_next.png"), QSize(), QIcon::Normal, QIcon::Off);
        nextMusicBtn->setIcon(icon5);
        nextMusicBtn->setCheckable(false);
        nextMusicBtn->setChecked(false);
        nextMusicBtn->setAutoRepeat(false);

        horizontalLayout_1->addWidget(nextMusicBtn);

        playModeButton = new QPushButton(PlayMediaClass);
        playModeButton->setObjectName(QString::fromUtf8("playModeButton"));
        playModeButton->setCursor(QCursor(Qt::PointingHandCursor));
        playModeButton->setStyleSheet(QString::fromUtf8("border-radius:15px;"));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8("images/btn_listcircle1.png"), QSize(), QIcon::Normal, QIcon::Off);
        playModeButton->setIcon(icon6);
        playModeButton->setCheckable(true);
        playModeButton->setChecked(true);

        horizontalLayout_1->addWidget(playModeButton);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_1->addItem(horizontalSpacer_2);


        gridLayout->addLayout(horizontalLayout_1, 0, 3, 1, 3);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        lyricButton = new QPushButton(PlayMediaClass);
        lyricButton->setObjectName(QString::fromUtf8("lyricButton"));
        lyricButton->setCursor(QCursor(Qt::PointingHandCursor));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8("images/lyric.png"), QSize(), QIcon::Normal, QIcon::Off);
        lyricButton->setIcon(icon7);

        horizontalLayout_2->addWidget(lyricButton);

        volumeButton = new QPushButton(PlayMediaClass);
        volumeButton->setObjectName(QString::fromUtf8("volumeButton"));
        volumeButton->setCursor(QCursor(Qt::PointingHandCursor));
        volumeButton->setStyleSheet(QString::fromUtf8("border-radius:15px;"));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8("images/btn_volume1.png"), QSize(), QIcon::Normal, QIcon::Off);
        volumeButton->setIcon(icon8);
        volumeButton->setCheckable(false);
        volumeButton->setChecked(false);

        horizontalLayout_2->addWidget(volumeButton);

        playListButton = new QPushButton(PlayMediaClass);
        playListButton->setObjectName(QString::fromUtf8("playListButton"));
        playListButton->setCursor(QCursor(Qt::PointingHandCursor));
        playListButton->setStyleSheet(QString::fromUtf8("border-radius:15px;"));
        QIcon icon9;
        icon9.addFile(QString::fromUtf8("images/btn_menu1.png"), QSize(), QIcon::Normal, QIcon::Off);
        playListButton->setIcon(icon9);
        playListButton->setCheckable(false);
        playListButton->setChecked(false);

        horizontalLayout_2->addWidget(playListButton);


        gridLayout->addLayout(horizontalLayout_2, 0, 7, 2, 1);

        headLabel = new QLabel(PlayMediaClass);
        headLabel->setObjectName(QString::fromUtf8("headLabel"));
        headLabel->setEnabled(true);
        QSizePolicy sizePolicy1(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(headLabel->sizePolicy().hasHeightForWidth());
        headLabel->setSizePolicy(sizePolicy1);
        headLabel->setMinimumSize(QSize(55, 55));
        headLabel->setMaximumSize(QSize(55, 55));
        headLabel->setCursor(QCursor(Qt::PointingHandCursor));
        headLabel->setPixmap(QPixmap(QString::fromUtf8("images/ic_blackrecord.png")));
        headLabel->setScaledContents(true);
        headLabel->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(headLabel, 0, 0, 2, 1);

        SongSingerView = new QGraphicsView(PlayMediaClass);
        SongSingerView->setObjectName(QString::fromUtf8("SongSingerView"));
        sizePolicy1.setHeightForWidth(SongSingerView->sizePolicy().hasHeightForWidth());
        SongSingerView->setSizePolicy(sizePolicy1);
        SongSingerView->setMinimumSize(QSize(150, 30));
        SongSingerView->setMaximumSize(QSize(150, 30));
        SongSingerView->viewport()->setProperty("cursor", QVariant(QCursor(Qt::PointingHandCursor)));
        SongSingerView->setStyleSheet(QString::fromUtf8("QGraphicsView { border: none; }"));
        SongSingerView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        SongSingerView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        SongSingerView->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);
        SongSingerView->setRenderHints(QPainter::Antialiasing|QPainter::HighQualityAntialiasing|QPainter::SmoothPixmapTransform|QPainter::TextAntialiasing);
        SongSingerView->setCacheMode(QGraphicsView::CacheNone);
        SongSingerView->setViewportUpdateMode(QGraphicsView::MinimalViewportUpdate);

        gridLayout->addWidget(SongSingerView, 0, 1, 1, 1);


        retranslateUi(PlayMediaClass);

        QMetaObject::connectSlotsByName(PlayMediaClass);
    } // setupUi

    void retranslateUi(QWidget *PlayMediaClass)
    {
        PlayMediaClass->setWindowTitle(QCoreApplication::translate("PlayMediaClass", "PlayMusic", nullptr));
        endTime->setText(QCoreApplication::translate("PlayMediaClass", "00:00", nullptr));
#if QT_CONFIG(tooltip)
        colletcButton->setToolTip(QCoreApplication::translate("PlayMediaClass", "\346\224\266\350\227\217\345\210\260\346\255\214\345\215\225", nullptr));
#endif // QT_CONFIG(tooltip)
        colletcButton->setText(QString());
#if QT_CONFIG(tooltip)
        downloadButton->setToolTip(QCoreApplication::translate("PlayMediaClass", "\344\270\213\350\275\275", nullptr));
#endif // QT_CONFIG(tooltip)
        downloadButton->setText(QString());
        startTime->setText(QCoreApplication::translate("PlayMediaClass", "00:00", nullptr));
        likeBtn->setText(QString());
        lastMusicBtn->setText(QString());
        playMusicBtn->setText(QString());
        nextMusicBtn->setText(QString());
        playModeButton->setText(QString());
#if QT_CONFIG(tooltip)
        lyricButton->setToolTip(QCoreApplication::translate("PlayMediaClass", "\346\241\214\351\235\242\346\255\214\350\257\215", nullptr));
#endif // QT_CONFIG(tooltip)
        lyricButton->setText(QString());
#if QT_CONFIG(tooltip)
        volumeButton->setToolTip(QCoreApplication::translate("PlayMediaClass", "\351\237\263\351\207\217", nullptr));
#endif // QT_CONFIG(tooltip)
        volumeButton->setText(QString());
#if QT_CONFIG(tooltip)
        playListButton->setToolTip(QCoreApplication::translate("PlayMediaClass", "\346\222\255\346\224\276\345\210\227\350\241\250", nullptr));
#endif // QT_CONFIG(tooltip)
        headLabel->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class PlayMediaClass: public Ui_PlayMediaClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLAYMEDIA_H
