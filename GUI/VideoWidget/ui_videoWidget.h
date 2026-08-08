/********************************************************************************
** Form generated from reading UI file 'videoWidget.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_VIDEOWIDGET_H
#define UI_VIDEOWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QWidget>
#include <ctrlbar.h>
#include <show.h>

QT_BEGIN_NAMESPACE

class Ui_videoWidgetClass
{
public:
    QGridLayout *gridLayout_2;
    QWidget *ShowCtrlBarPlaylistBgWidget;
    QGridLayout *gridLayout;
    Show *ShowWid;
    CtrlBar *CtrlBarWid;

    void setupUi(QWidget *videoWidgetClass)
    {
        if (videoWidgetClass->objectName().isEmpty())
            videoWidgetClass->setObjectName(QString::fromUtf8("videoWidgetClass"));
        videoWidgetClass->resize(810, 397);
        gridLayout_2 = new QGridLayout(videoWidgetClass);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        ShowCtrlBarPlaylistBgWidget = new QWidget(videoWidgetClass);
        ShowCtrlBarPlaylistBgWidget->setObjectName(QString::fromUtf8("ShowCtrlBarPlaylistBgWidget"));
        gridLayout = new QGridLayout(ShowCtrlBarPlaylistBgWidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        ShowWid = new Show(ShowCtrlBarPlaylistBgWidget);
        ShowWid->setObjectName(QString::fromUtf8("ShowWid"));
        ShowWid->setMinimumSize(QSize(100, 100));

        gridLayout->addWidget(ShowWid, 0, 0, 1, 1);

        CtrlBarWid = new CtrlBar(ShowCtrlBarPlaylistBgWidget);
        CtrlBarWid->setObjectName(QString::fromUtf8("CtrlBarWid"));
        CtrlBarWid->setMinimumSize(QSize(0, 60));
        CtrlBarWid->setMaximumSize(QSize(16777215, 60));

        gridLayout->addWidget(CtrlBarWid, 1, 0, 1, 1);


        gridLayout_2->addWidget(ShowCtrlBarPlaylistBgWidget, 0, 0, 1, 1);


        retranslateUi(videoWidgetClass);

      //  QMetaObject::connectSlotsByName(videoWidgetClass);
    } // setupUi

    void retranslateUi(QWidget *videoWidgetClass)
    {
        videoWidgetClass->setWindowTitle(QCoreApplication::translate("videoWidgetClass", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class videoWidgetClass: public Ui_videoWidgetClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_VIDEOWIDGET_H
