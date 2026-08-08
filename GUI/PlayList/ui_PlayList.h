/********************************************************************************
** Form generated from reading UI file 'PlayList.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PLAYLIST_H
#define UI_PLAYLIST_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PlayListClass
{
public:
    QGridLayout *gridLayout_2;
    QWidget *widget;
    QGridLayout *gridLayout;
    QLabel *playlabel;
    QSpacerItem *horizontalSpacer;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *colletcButton;
    QLabel *collectlabel;
    QHBoxLayout *horizontalLayout;
    QPushButton *clearButton;
    QLabel *clearlabel;
    QListWidget *listWidget;

    void setupUi(QWidget *PlayListClass)
    {
        if (PlayListClass->objectName().isEmpty())
            PlayListClass->setObjectName(QString::fromUtf8("PlayListClass"));
        PlayListClass->resize(337, 518);
        PlayListClass->setLayoutDirection(Qt::LeftToRight);
        gridLayout_2 = new QGridLayout(PlayListClass);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(-1, -1, 0, -1);
        widget = new QWidget(PlayListClass);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setStyleSheet(QString::fromUtf8("border: none;\n"
"background-color:#f6f6f7;\n"
"border-radius:5;\n"
""));
        gridLayout = new QGridLayout(widget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        playlabel = new QLabel(widget);
        playlabel->setObjectName(QString::fromUtf8("playlabel"));
        QFont font;
        font.setFamily(QString::fromUtf8("\345\256\213\344\275\223"));
        font.setPointSize(11);
        font.setBold(true);
        font.setWeight(75);
        playlabel->setFont(font);
        playlabel->setStyleSheet(QString::fromUtf8("font-weight: bold;"));

        gridLayout->addWidget(playlabel, 0, 0, 1, 1);

        horizontalSpacer = new QSpacerItem(61, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        gridLayout->addItem(horizontalSpacer, 0, 1, 1, 1);

        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        colletcButton = new QPushButton(widget);
        colletcButton->setObjectName(QString::fromUtf8("colletcButton"));
        colletcButton->setCursor(QCursor(Qt::PointingHandCursor));
        QIcon icon;
        icon.addFile(QString::fromUtf8("images/collect.png"), QSize(), QIcon::Normal, QIcon::Off);
        colletcButton->setIcon(icon);

        horizontalLayout_2->addWidget(colletcButton);

        collectlabel = new QLabel(widget);
        collectlabel->setObjectName(QString::fromUtf8("collectlabel"));
        QFont font1;
        font1.setFamily(QString::fromUtf8("\345\256\213\344\275\223"));
        collectlabel->setFont(font1);

        horizontalLayout_2->addWidget(collectlabel);


        gridLayout->addLayout(horizontalLayout_2, 0, 2, 1, 1);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(-1, -1, 5, -1);
        clearButton = new QPushButton(widget);
        clearButton->setObjectName(QString::fromUtf8("clearButton"));
        clearButton->setCursor(QCursor(Qt::PointingHandCursor));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8("images/clear.png"), QSize(), QIcon::Normal, QIcon::Off);
        clearButton->setIcon(icon1);

        horizontalLayout->addWidget(clearButton);

        clearlabel = new QLabel(widget);
        clearlabel->setObjectName(QString::fromUtf8("clearlabel"));
        clearlabel->setFont(font1);

        horizontalLayout->addWidget(clearlabel);


        gridLayout->addLayout(horizontalLayout, 0, 3, 1, 1);

        listWidget = new QListWidget(widget);
        listWidget->setObjectName(QString::fromUtf8("listWidget"));
        listWidget->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        listWidget->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

        gridLayout->addWidget(listWidget, 1, 0, 1, 4);


        gridLayout_2->addWidget(widget, 0, 0, 1, 1);


        retranslateUi(PlayListClass);

        QMetaObject::connectSlotsByName(PlayListClass);
    } // setupUi

    void retranslateUi(QWidget *PlayListClass)
    {
        PlayListClass->setWindowTitle(QCoreApplication::translate("PlayListClass", "Form", nullptr));
        playlabel->setText(QCoreApplication::translate("PlayListClass", "\346\222\255\346\224\276\345\210\227\350\241\250", nullptr));
        colletcButton->setText(QString());
        collectlabel->setText(QCoreApplication::translate("PlayListClass", "\346\224\266\350\227\217\345\205\250\351\203\250", nullptr));
        clearButton->setText(QString());
        clearlabel->setText(QCoreApplication::translate("PlayListClass", "\346\270\205\347\251\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PlayListClass: public Ui_PlayListClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PLAYLIST_H
