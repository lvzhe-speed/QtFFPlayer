/********************************************************************************
** Form generated from reading UI file 'ListItem.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LISTITEM_H
#define UI_LISTITEM_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include "ElidedLabel.h"

QT_BEGIN_NAMESPACE

class Ui_ListItemClass
{
public:
    QGridLayout *gridLayout_3;
    QHBoxLayout *horizontalLayout_3;
    QLabel *coverlable;
    QStackedWidget *stackedWidget;
    QWidget *itempage;
    QGridLayout *gridLayout;
    QWidget *itemwidget;
    QHBoxLayout *horizontalLayout;
    QVBoxLayout *verticalLayout;
    ElidedLabel *songlabel;
    ElidedLabel *singerlabel;
    QSpacerItem *horizontalSpacer;
    QLabel *timelabel;
    QWidget *itemhoverpage;
    QGridLayout *gridLayout_2;
    QWidget *itemhoverwidget;
    QHBoxLayout *horizontalLayout_2;
    QVBoxLayout *verticalLayout_2;
    ElidedLabel *songlabel_hover;
    ElidedLabel *singerlabel_hover;
    QSpacerItem *horizontalSpacer_2;
    QPushButton *likeButton;
    QPushButton *itemcollectButton;
    QPushButton *moreButton;

    void setupUi(QWidget *ListItemClass)
    {
        if (ListItemClass->objectName().isEmpty())
            ListItemClass->setObjectName(QString::fromUtf8("ListItemClass"));
        ListItemClass->resize(463, 88);
        gridLayout_3 = new QGridLayout(ListItemClass);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        gridLayout_3->setContentsMargins(-1, 0, -1, 0);
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(-1, 0, -1, 0);
        coverlable = new QLabel(ListItemClass);
        coverlable->setObjectName(QString::fromUtf8("coverlable"));
        QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(coverlable->sizePolicy().hasHeightForWidth());
        coverlable->setSizePolicy(sizePolicy);
        coverlable->setMinimumSize(QSize(55, 55));
        coverlable->setMaximumSize(QSize(55, 55));
        coverlable->setPixmap(QPixmap(QString::fromUtf8("images/cover.jpg")));
        coverlable->setScaledContents(true);
        coverlable->setAlignment(Qt::AlignCenter);

        horizontalLayout_3->addWidget(coverlable);

        stackedWidget = new QStackedWidget(ListItemClass);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        itempage = new QWidget();
        itempage->setObjectName(QString::fromUtf8("itempage"));
        gridLayout = new QGridLayout(itempage);
        gridLayout->setSpacing(0);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        itemwidget = new QWidget(itempage);
        itemwidget->setObjectName(QString::fromUtf8("itemwidget"));
        QSizePolicy sizePolicy1(QSizePolicy::MinimumExpanding, QSizePolicy::Fixed);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(itemwidget->sizePolicy().hasHeightForWidth());
        itemwidget->setSizePolicy(sizePolicy1);
        itemwidget->setMinimumSize(QSize(0, 62));
        itemwidget->setMaximumSize(QSize(16777215, 62));
        itemwidget->setStyleSheet(QString::fromUtf8("border-radius:5;"));
        horizontalLayout = new QHBoxLayout(itemwidget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(9, 0, -1, 0);
        verticalLayout = new QVBoxLayout();
        verticalLayout->setSpacing(0);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(-1, 6, -1, 6);
        songlabel = new ElidedLabel(itemwidget);
        songlabel->setObjectName(QString::fromUtf8("songlabel"));
        songlabel->setMaximumSize(QSize(200, 16777215));
        QFont font;
        font.setFamily(QString::fromUtf8("\346\245\267\344\275\223"));
        font.setPointSize(12);
        songlabel->setFont(font);

        verticalLayout->addWidget(songlabel);

        singerlabel = new ElidedLabel(itemwidget);
        singerlabel->setObjectName(QString::fromUtf8("singerlabel"));
        QFont font1;
        font1.setFamily(QString::fromUtf8("\345\256\213\344\275\223"));
        font1.setPointSize(10);
        singerlabel->setFont(font1);

        verticalLayout->addWidget(singerlabel);


        horizontalLayout->addLayout(verticalLayout);

        horizontalSpacer = new QSpacerItem(87, 59, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        timelabel = new QLabel(itemwidget);
        timelabel->setObjectName(QString::fromUtf8("timelabel"));
        QSizePolicy sizePolicy2(QSizePolicy::Preferred, QSizePolicy::Fixed);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(timelabel->sizePolicy().hasHeightForWidth());
        timelabel->setSizePolicy(sizePolicy2);
        QFont font2;
        font2.setFamily(QString::fromUtf8("\346\245\267\344\275\223"));
        font2.setPointSize(10);
        timelabel->setFont(font2);
        timelabel->setAlignment(Qt::AlignLeading|Qt::AlignLeft|Qt::AlignVCenter);

        horizontalLayout->addWidget(timelabel);


        gridLayout->addWidget(itemwidget, 0, 0, 1, 1);

        stackedWidget->addWidget(itempage);
        itemhoverpage = new QWidget();
        itemhoverpage->setObjectName(QString::fromUtf8("itemhoverpage"));
        itemhoverpage->setStyleSheet(QString::fromUtf8(""));
        gridLayout_2 = new QGridLayout(itemhoverpage);
        gridLayout_2->setSpacing(0);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        itemhoverwidget = new QWidget(itemhoverpage);
        itemhoverwidget->setObjectName(QString::fromUtf8("itemhoverwidget"));
        sizePolicy2.setHeightForWidth(itemhoverwidget->sizePolicy().hasHeightForWidth());
        itemhoverwidget->setSizePolicy(sizePolicy2);
        itemhoverwidget->setMinimumSize(QSize(0, 62));
        itemhoverwidget->setMaximumSize(QSize(16777215, 62));
        itemhoverwidget->setStyleSheet(QString::fromUtf8("background-color: rgb(240,243,246);"));
        horizontalLayout_2 = new QHBoxLayout(itemhoverwidget);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(-1, 0, -1, 0);
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(-1, 6, -1, 6);
        songlabel_hover = new ElidedLabel(itemhoverwidget);
        songlabel_hover->setObjectName(QString::fromUtf8("songlabel_hover"));
        songlabel_hover->setMaximumSize(QSize(200, 16777215));
        songlabel_hover->setFont(font);

        verticalLayout_2->addWidget(songlabel_hover);

        singerlabel_hover = new ElidedLabel(itemhoverwidget);
        singerlabel_hover->setObjectName(QString::fromUtf8("singerlabel_hover"));
        singerlabel_hover->setFont(font1);

        verticalLayout_2->addWidget(singerlabel_hover);


        horizontalLayout_2->addLayout(verticalLayout_2);

        horizontalSpacer_2 = new QSpacerItem(75, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_2->addItem(horizontalSpacer_2);

        likeButton = new QPushButton(itemhoverwidget);
        likeButton->setObjectName(QString::fromUtf8("likeButton"));
        sizePolicy.setHeightForWidth(likeButton->sizePolicy().hasHeightForWidth());
        likeButton->setSizePolicy(sizePolicy);
        likeButton->setMinimumSize(QSize(20, 20));
        likeButton->setMaximumSize(QSize(20, 20));
        likeButton->setCursor(QCursor(Qt::PointingHandCursor));
        QIcon icon;
        icon.addFile(QString::fromUtf8("images/btn_favorite_no.png"), QSize(), QIcon::Normal, QIcon::Off);
        likeButton->setIcon(icon);

        horizontalLayout_2->addWidget(likeButton);

        itemcollectButton = new QPushButton(itemhoverwidget);
        itemcollectButton->setObjectName(QString::fromUtf8("itemcollectButton"));
        sizePolicy.setHeightForWidth(itemcollectButton->sizePolicy().hasHeightForWidth());
        itemcollectButton->setSizePolicy(sizePolicy);
        itemcollectButton->setMinimumSize(QSize(20, 20));
        itemcollectButton->setMaximumSize(QSize(20, 20));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8("images/collect.png"), QSize(), QIcon::Normal, QIcon::Off);
        itemcollectButton->setIcon(icon1);

        horizontalLayout_2->addWidget(itemcollectButton);

        moreButton = new QPushButton(itemhoverwidget);
        moreButton->setObjectName(QString::fromUtf8("moreButton"));
        sizePolicy.setHeightForWidth(moreButton->sizePolicy().hasHeightForWidth());
        moreButton->setSizePolicy(sizePolicy);
        moreButton->setMinimumSize(QSize(20, 20));
        moreButton->setMaximumSize(QSize(20, 20));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8("images/more.png"), QSize(), QIcon::Normal, QIcon::Off);
        moreButton->setIcon(icon2);

        horizontalLayout_2->addWidget(moreButton);


        gridLayout_2->addWidget(itemhoverwidget, 0, 0, 1, 1);

        stackedWidget->addWidget(itemhoverpage);

        horizontalLayout_3->addWidget(stackedWidget);


        gridLayout_3->addLayout(horizontalLayout_3, 0, 0, 1, 1);


        retranslateUi(ListItemClass);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(ListItemClass);
    } // setupUi

    void retranslateUi(QWidget *ListItemClass)
    {
        ListItemClass->setWindowTitle(QCoreApplication::translate("ListItemClass", "Form", nullptr));
        coverlable->setText(QString());
        songlabel->setText(QCoreApplication::translate("ListItemClass", "\350\213\245\346\230\257\346\234\210\344\272\256\350\277\230\346\262\241\346\235\245\357\274\210\350\213\245\346\234\210\344\272\256\346\262\241\346\235\245\357\274\211", nullptr));
        singerlabel->setText(QCoreApplication::translate("ListItemClass", "\347\253\245\345\260\217\344\270\275/\351\203\255\345\260\217\350\277\233", nullptr));
        timelabel->setText(QCoreApplication::translate("ListItemClass", "04:25", nullptr));
        songlabel_hover->setText(QCoreApplication::translate("ListItemClass", "\350\213\245\346\230\257\346\234\210\344\272\256\350\277\230\346\262\241\346\235\245\357\274\210\350\213\245\346\234\210\344\272\256\346\262\241\346\235\245\357\274\211", nullptr));
        singerlabel_hover->setText(QCoreApplication::translate("ListItemClass", "\347\253\245\345\260\217\344\270\275/\351\203\255\345\260\217\350\277\233", nullptr));
        likeButton->setText(QString());
        itemcollectButton->setText(QString());
        moreButton->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class ListItemClass: public Ui_ListItemClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LISTITEM_H
