/********************************************************************************
** Form generated from reading UI file 'CustomTitleBar.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CUSTOMTITLEBAR_H
#define UI_CUSTOMTITLEBAR_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CustomTitleBarClass
{
public:
    QGridLayout *gridLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLabel *label_title_;
    QPushButton *btn_back_;
    QPushButton *btn_forward_;
    QLineEdit *edit_search_;
    QPushButton *btn_speech_;
    QSpacerItem *horizontalSpacer;
    QPushButton *btn_head_;
    QPushButton *btn_login_;
    QPushButton *btn_vip_;
    QPushButton *btn_skin_;
    QPushButton *btn_setting_;
    QPushButton *btn_msg_;
    QFrame *line;
    QPushButton *btn_mini_;
    QPushButton *btn_min_;
    QPushButton *btn_max_;
    QPushButton *btn_close_;

    void setupUi(QWidget *CustomTitleBarClass)
    {
        if (CustomTitleBarClass->objectName().isEmpty())
            CustomTitleBarClass->setObjectName(QString::fromUtf8("CustomTitleBarClass"));
        CustomTitleBarClass->resize(1277, 121);
        CustomTitleBarClass->setMinimumSize(QSize(1277, 75));
        CustomTitleBarClass->setMaximumSize(QSize(16777215, 16777215));
        CustomTitleBarClass->setStyleSheet(QString::fromUtf8(""));
        gridLayout = new QGridLayout(CustomTitleBarClass);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(CustomTitleBarClass);
        label->setObjectName(QString::fromUtf8("label"));
        label->setMinimumSize(QSize(40, 40));
        label->setMaximumSize(QSize(40, 40));
        label->setStyleSheet(QString::fromUtf8(""));
        label->setPixmap(QPixmap(QString::fromUtf8("../res/title_bar/title.png")));
        label->setScaledContents(true);

        horizontalLayout->addWidget(label);

        label_title_ = new QLabel(CustomTitleBarClass);
        label_title_->setObjectName(QString::fromUtf8("label_title_"));
        label_title_->setMinimumSize(QSize(135, 40));
        label_title_->setMaximumSize(QSize(16777215, 16777215));
        label_title_->setLayoutDirection(Qt::LeftToRight);
        label_title_->setAutoFillBackground(false);
        label_title_->setStyleSheet(QString::fromUtf8("font: 14pt \"\345\256\213\344\275\223\";\n"
"color: rgb(255, 255, 255);"));
        label_title_->setScaledContents(false);
        label_title_->setWordWrap(false);

        horizontalLayout->addWidget(label_title_);

        btn_back_ = new QPushButton(CustomTitleBarClass);
        btn_back_->setObjectName(QString::fromUtf8("btn_back_"));
        btn_back_->setMinimumSize(QSize(36, 36));
        btn_back_->setMaximumSize(QSize(36, 36));
        btn_back_->setCursor(QCursor(Qt::PointingHandCursor));
        btn_back_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon;
        icon.addFile(QString::fromUtf8("../res/title_bar/back.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_back_->setIcon(icon);
        btn_back_->setIconSize(QSize(30, 30));

        horizontalLayout->addWidget(btn_back_);

        btn_forward_ = new QPushButton(CustomTitleBarClass);
        btn_forward_->setObjectName(QString::fromUtf8("btn_forward_"));
        btn_forward_->setMinimumSize(QSize(36, 36));
        btn_forward_->setMaximumSize(QSize(36, 36));
        btn_forward_->setCursor(QCursor(Qt::PointingHandCursor));
        btn_forward_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8("../res/title_bar/forward.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_forward_->setIcon(icon1);
        btn_forward_->setIconSize(QSize(30, 30));

        horizontalLayout->addWidget(btn_forward_);

        edit_search_ = new QLineEdit(CustomTitleBarClass);
        edit_search_->setObjectName(QString::fromUtf8("edit_search_"));
        edit_search_->setMinimumSize(QSize(201, 41));
        edit_search_->setMaximumSize(QSize(201, 41));
        edit_search_->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout->addWidget(edit_search_);

        btn_speech_ = new QPushButton(CustomTitleBarClass);
        btn_speech_->setObjectName(QString::fromUtf8("btn_speech_"));
        btn_speech_->setMinimumSize(QSize(36, 36));
        btn_speech_->setMaximumSize(QSize(36, 36));
        btn_speech_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8("../res/title_bar/ASR.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_speech_->setIcon(icon2);
        btn_speech_->setIconSize(QSize(30, 30));

        horizontalLayout->addWidget(btn_speech_);

        horizontalSpacer = new QSpacerItem(78, 97, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        btn_head_ = new QPushButton(CustomTitleBarClass);
        btn_head_->setObjectName(QString::fromUtf8("btn_head_"));
        btn_head_->setMinimumSize(QSize(36, 36));
        btn_head_->setMaximumSize(QSize(36, 36));
        btn_head_->setCursor(QCursor(Qt::PointingHandCursor));
        btn_head_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8("../res/title_bar/profile.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_head_->setIcon(icon3);
        btn_head_->setIconSize(QSize(30, 30));

        horizontalLayout->addWidget(btn_head_);

        btn_login_ = new QPushButton(CustomTitleBarClass);
        btn_login_->setObjectName(QString::fromUtf8("btn_login_"));
        btn_login_->setCursor(QCursor(Qt::PointingHandCursor));
        btn_login_->setLayoutDirection(Qt::RightToLeft);
        btn_login_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8("../res/title_bar/deloperator.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_login_->setIcon(icon4);
        btn_login_->setIconSize(QSize(40, 40));

        horizontalLayout->addWidget(btn_login_);

        btn_vip_ = new QPushButton(CustomTitleBarClass);
        btn_vip_->setObjectName(QString::fromUtf8("btn_vip_"));
        btn_vip_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8("../res/title_bar/vip.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_vip_->setIcon(icon5);
        btn_vip_->setIconSize(QSize(50, 50));

        horizontalLayout->addWidget(btn_vip_);

        btn_skin_ = new QPushButton(CustomTitleBarClass);
        btn_skin_->setObjectName(QString::fromUtf8("btn_skin_"));
        btn_skin_->setCursor(QCursor(Qt::PointingHandCursor));
        btn_skin_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon6;
        icon6.addFile(QString::fromUtf8("../res/title_bar/skin.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_skin_->setIcon(icon6);
        btn_skin_->setIconSize(QSize(25, 25));
        btn_skin_->setCheckable(true);

        horizontalLayout->addWidget(btn_skin_);

        btn_setting_ = new QPushButton(CustomTitleBarClass);
        btn_setting_->setObjectName(QString::fromUtf8("btn_setting_"));
        btn_setting_->setCursor(QCursor(Qt::PointingHandCursor));
        btn_setting_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon7;
        icon7.addFile(QString::fromUtf8("../res/title_bar/setting.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_setting_->setIcon(icon7);
        btn_setting_->setIconSize(QSize(25, 25));

        horizontalLayout->addWidget(btn_setting_);

        btn_msg_ = new QPushButton(CustomTitleBarClass);
        btn_msg_->setObjectName(QString::fromUtf8("btn_msg_"));
        btn_msg_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon8;
        icon8.addFile(QString::fromUtf8("../res/title_bar/message.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_msg_->setIcon(icon8);
        btn_msg_->setIconSize(QSize(25, 25));

        horizontalLayout->addWidget(btn_msg_);

        line = new QFrame(CustomTitleBarClass);
        line->setObjectName(QString::fromUtf8("line"));
        line->setMinimumSize(QSize(20, 41));
        line->setMaximumSize(QSize(20, 41));
        line->setStyleSheet(QString::fromUtf8("border-color: rgb(244, 141, 141);"));
        line->setFrameShape(QFrame::VLine);
        line->setFrameShadow(QFrame::Sunken);

        horizontalLayout->addWidget(line);

        btn_mini_ = new QPushButton(CustomTitleBarClass);
        btn_mini_->setObjectName(QString::fromUtf8("btn_mini_"));
        btn_mini_->setCursor(QCursor(Qt::PointingHandCursor));
        btn_mini_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon9;
        icon9.addFile(QString::fromUtf8("../res/title_bar/hide.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_mini_->setIcon(icon9);
        btn_mini_->setIconSize(QSize(25, 25));

        horizontalLayout->addWidget(btn_mini_);

        btn_min_ = new QPushButton(CustomTitleBarClass);
        btn_min_->setObjectName(QString::fromUtf8("btn_min_"));
        btn_min_->setCursor(QCursor(Qt::PointingHandCursor));
        btn_min_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon10;
        icon10.addFile(QString::fromUtf8("../res/title_bar/mini.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_min_->setIcon(icon10);
        btn_min_->setIconSize(QSize(25, 25));

        horizontalLayout->addWidget(btn_min_);

        btn_max_ = new QPushButton(CustomTitleBarClass);
        btn_max_->setObjectName(QString::fromUtf8("btn_max_"));
        btn_max_->setCursor(QCursor(Qt::PointingHandCursor));
        btn_max_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon11;
        icon11.addFile(QString::fromUtf8("../res/title_bar/maximize.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_max_->setIcon(icon11);
        btn_max_->setIconSize(QSize(25, 25));

        horizontalLayout->addWidget(btn_max_);

        btn_close_ = new QPushButton(CustomTitleBarClass);
        btn_close_->setObjectName(QString::fromUtf8("btn_close_"));
        btn_close_->setCursor(QCursor(Qt::PointingHandCursor));
        btn_close_->setStyleSheet(QString::fromUtf8(""));
        QIcon icon12;
        icon12.addFile(QString::fromUtf8("../res/title_bar/close.png"), QSize(), QIcon::Normal, QIcon::On);
        btn_close_->setIcon(icon12);
        btn_close_->setIconSize(QSize(25, 25));

        horizontalLayout->addWidget(btn_close_);

        horizontalLayout->setStretch(1, 3);
        horizontalLayout->setStretch(4, 1);
        horizontalLayout->setStretch(6, 1);

        gridLayout->addLayout(horizontalLayout, 0, 0, 1, 1);


        retranslateUi(CustomTitleBarClass);

        QMetaObject::connectSlotsByName(CustomTitleBarClass);
    } // setupUi

    void retranslateUi(QWidget *CustomTitleBarClass)
    {
        CustomTitleBarClass->setWindowTitle(QCoreApplication::translate("CustomTitleBarClass", "CustomTitleBar", nullptr));
        label->setText(QString());
        label_title_->setText(QCoreApplication::translate("CustomTitleBarClass", "Cloud Music", nullptr));
#if QT_CONFIG(tooltip)
        btn_back_->setToolTip(QCoreApplication::translate("CustomTitleBarClass", "\345\220\216\351\200\200", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_back_->setText(QString());
#if QT_CONFIG(tooltip)
        btn_forward_->setToolTip(QCoreApplication::translate("CustomTitleBarClass", "\345\211\215\350\277\233", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_forward_->setText(QString());
#if QT_CONFIG(tooltip)
        btn_speech_->setToolTip(QCoreApplication::translate("CustomTitleBarClass", "\345\220\254\346\255\214\350\257\206\346\233\262", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_speech_->setText(QString());
        btn_head_->setText(QString());
        btn_login_->setText(QCoreApplication::translate("CustomTitleBarClass", "Keltop", nullptr));
        btn_vip_->setText(QString());
#if QT_CONFIG(tooltip)
        btn_skin_->setToolTip(QCoreApplication::translate("CustomTitleBarClass", "\346\215\242\350\202\244", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_skin_->setText(QString());
#if QT_CONFIG(tooltip)
        btn_setting_->setToolTip(QCoreApplication::translate("CustomTitleBarClass", "\350\256\276\347\275\256", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_setting_->setText(QString());
#if QT_CONFIG(tooltip)
        btn_msg_->setToolTip(QCoreApplication::translate("CustomTitleBarClass", "\346\266\210\346\201\257", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_msg_->setText(QString());
#if QT_CONFIG(tooltip)
        btn_mini_->setToolTip(QCoreApplication::translate("CustomTitleBarClass", "mini\346\250\241\345\274\217\357\274\210Ctrl + M\357\274\211", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_mini_->setText(QString());
#if QT_CONFIG(tooltip)
        btn_min_->setToolTip(QCoreApplication::translate("CustomTitleBarClass", "\346\234\200\345\260\217\345\214\226", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_min_->setText(QString());
#if QT_CONFIG(tooltip)
        btn_max_->setToolTip(QCoreApplication::translate("CustomTitleBarClass", "\346\234\200\345\244\247\345\214\226", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_max_->setText(QString());
#if QT_CONFIG(tooltip)
        btn_close_->setToolTip(QCoreApplication::translate("CustomTitleBarClass", "\345\205\263\351\227\255", nullptr));
#endif // QT_CONFIG(tooltip)
        btn_close_->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class CustomTitleBarClass: public Ui_CustomTitleBarClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CUSTOMTITLEBAR_H
