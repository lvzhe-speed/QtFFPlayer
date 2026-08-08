/********************************************************************************
** Form generated from reading UI file 'Peeling.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_PEELING_H
#define UI_PEELING_H

#include <QtCore/QVariant>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_PeelingClass
{
public:
    QGridLayout *gridLayout;
    QTabWidget *tabWidget;
    QWidget *tab;
    QPushButton *btn_black;
    QPushButton *btn_red;
    QPushButton *btn_pink;
    QPushButton *btn_blue;
    QPushButton *btn_green;
    QPushButton *btn_gold;

    void setupUi(QWidget *PeelingClass)
    {
        if (PeelingClass->objectName().isEmpty())
            PeelingClass->setObjectName(QString::fromUtf8("PeelingClass"));
        PeelingClass->resize(411, 344);
        PeelingClass->setStyleSheet(QString::fromUtf8("background-color: rgb(255, 255, 255);"));
        gridLayout = new QGridLayout(PeelingClass);
        gridLayout->setSpacing(0);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(5, 5, 5, 5);
        tabWidget = new QTabWidget(PeelingClass);
        tabWidget->setObjectName(QString::fromUtf8("tabWidget"));
        tabWidget->setStyleSheet(QString::fromUtf8("QTabBar::tab { \n"
"	background-color: rgb(255, 255, 255);\n"
"	font: 6pt \"\345\256\213\344\275\223\";\n"
"	border: none;\n"
"	margin-right: 20px;\n"
"	margin-left: 2px;\n"
"	min-width: 100px;\n"
"	min-height: 40px;\n"
"	padding-bottom: -1px;\n"
"}\n"
"QTabBar::tab:selected { \n"
"	border-bottom: 5px solid red;\n"
"	font-weight: bold;\n"
"	font: 14pt \"\351\273\221\344\275\223\";\n"
"}\n"
"QTabWidget::pane {\n"
"	border: none;\n"
"}"));
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        btn_black = new QPushButton(tab);
        btn_black->setObjectName(QString::fromUtf8("btn_black"));
        btn_black->setGeometry(QRect(10, 10, 115, 115));
        btn_black->setCursor(QCursor(Qt::PointingHandCursor));
        btn_black->setStyleSheet(QString::fromUtf8("background-color: rgb(0, 0, 0);\n"
"border-radius:10px;"));
        QIcon icon;
        icon.addFile(QString::fromUtf8("../../res/\346\215\242\350\202\244/black.png"), QSize(), QIcon::Normal, QIcon::Off);
        btn_black->setIcon(icon);
        btn_black->setIconSize(QSize(115, 115));
        btn_black->setCheckable(true);
        btn_red = new QPushButton(tab);
        btn_red->setObjectName(QString::fromUtf8("btn_red"));
        btn_red->setGeometry(QRect(145, 10, 115, 115));
        btn_red->setCursor(QCursor(Qt::PointingHandCursor));
        btn_red->setStyleSheet(QString::fromUtf8("border-radius:10px;\n"
"background-color: rgb(236, 65, 65);"));
        QIcon icon1;
        icon1.addFile(QString::fromUtf8("../../res/\346\215\242\350\202\244/red.png"), QSize(), QIcon::Normal, QIcon::Off);
        btn_red->setIcon(icon1);
        btn_red->setIconSize(QSize(115, 115));
        btn_red->setCheckable(true);
        btn_pink = new QPushButton(tab);
        btn_pink->setObjectName(QString::fromUtf8("btn_pink"));
        btn_pink->setGeometry(QRect(280, 10, 115, 115));
        btn_pink->setCursor(QCursor(Qt::PointingHandCursor));
        btn_pink->setStyleSheet(QString::fromUtf8("background-color: rgb(236, 147, 184);\n"
"border-radius:10px;"));
        QIcon icon2;
        icon2.addFile(QString::fromUtf8("../../res/\346\215\242\350\202\244/pink.png"), QSize(), QIcon::Normal, QIcon::Off);
        btn_pink->setIcon(icon2);
        btn_pink->setIconSize(QSize(115, 115));
        btn_pink->setCheckable(true);
        btn_blue = new QPushButton(tab);
        btn_blue->setObjectName(QString::fromUtf8("btn_blue"));
        btn_blue->setGeometry(QRect(10, 150, 115, 115));
        btn_blue->setCursor(QCursor(Qt::PointingHandCursor));
        btn_blue->setStyleSheet(QString::fromUtf8("border-radius:10px;\n"
"background-color: rgb(135, 216, 254);"));
        QIcon icon3;
        icon3.addFile(QString::fromUtf8("../../res/\346\215\242\350\202\244/blue.png"), QSize(), QIcon::Normal, QIcon::Off);
        btn_blue->setIcon(icon3);
        btn_blue->setIconSize(QSize(115, 115));
        btn_blue->setCheckable(true);
        btn_green = new QPushButton(tab);
        btn_green->setObjectName(QString::fromUtf8("btn_green"));
        btn_green->setGeometry(QRect(145, 150, 115, 115));
        btn_green->setCursor(QCursor(Qt::PointingHandCursor));
        btn_green->setStyleSheet(QString::fromUtf8("border-radius:10px;"));
        QIcon icon4;
        icon4.addFile(QString::fromUtf8("../../res/\346\215\242\350\202\244/green.png"), QSize(), QIcon::Normal, QIcon::Off);
        btn_green->setIcon(icon4);
        btn_green->setIconSize(QSize(115, 115));
        btn_green->setCheckable(true);
        btn_gold = new QPushButton(tab);
        btn_gold->setObjectName(QString::fromUtf8("btn_gold"));
        btn_gold->setGeometry(QRect(280, 150, 115, 115));
        btn_gold->setCursor(QCursor(Qt::PointingHandCursor));
        btn_gold->setStyleSheet(QString::fromUtf8("border-radius:10px;"));
        QIcon icon5;
        icon5.addFile(QString::fromUtf8("../../res/\346\215\242\350\202\244/gold.png"), QSize(), QIcon::Normal, QIcon::Off);
        btn_gold->setIcon(icon5);
        btn_gold->setIconSize(QSize(115, 115));
        btn_gold->setCheckable(true);
        tabWidget->addTab(tab, QString());

        gridLayout->addWidget(tabWidget, 0, 0, 1, 1);


        retranslateUi(PeelingClass);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(PeelingClass);
    } // setupUi

    void retranslateUi(QWidget *PeelingClass)
    {
        PeelingClass->setWindowTitle(QCoreApplication::translate("PeelingClass", "Peeling", nullptr));
        btn_black->setText(QString());
        btn_red->setText(QString());
        btn_pink->setText(QString());
        btn_blue->setText(QString());
        btn_green->setText(QString());
        btn_gold->setText(QString());
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("PeelingClass", "\344\270\273\351\242\230", nullptr));
    } // retranslateUi

};

namespace Ui {
    class PeelingClass: public Ui_PeelingClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_PEELING_H
