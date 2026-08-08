#pragma once

#include <QWidget>
#include "ui_CustomTitleBar.h"

#include <QMouseEvent>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qapplication.h>
#include <qfile.h>
#include <QStack>
#include <memory>
#include <QCursor>

#include "Peeling.h"

#define		AppPath		QCoreApplication::applicationDirPath()

#define		QString2StdString(x)	(QString(x).toStdString())
#define		StdString2QString(x)	(QString::fromLocal8Bit(std::string(x).c_str()))

class CustomTitleBar
	: public QWidget
{
	Q_OBJECT

public:
	explicit CustomTitleBar(QWidget *parent = nullptr);
	~CustomTitleBar();
	void setBtnSkinChecked(bool checked);

signals:

	void SignalForwardAndBackWard(const bool& _flag);
	void SignalPeelingShow(const bool& _flag);

private:

	void mousePressEvent(QMouseEvent* event) override;


    void mouseMoveEvent(QMouseEvent* event) override;


    void paintEvent(QPaintEvent* event) override;


	void InitUi();


	void InitConnect();

public slots:

	void SettingQss(const std::string& _qssFileName);

private:
	Ui::CustomTitleBarClass ui;


	QPoint dragStartPosition_;


	std::string   cur_qss_file_name_;
};
