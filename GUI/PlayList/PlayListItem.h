#pragma once
#include "ui_ListItem.h"
class PlayListItem
	: public QWidget
{
	Q_OBJECT

public:
	PlayListItem(QWidget* parent = nullptr);
    PlayListItem(const QString &path, const QString &name,QWidget* parent= nullptr);
    PlayListItem(const QString &path, const QString &name,const QImage &image,QWidget* parent= nullptr);
	~PlayListItem();

	void setSongCover(const QString &path);
	void setSongName(const QString& name);
	void setSingersName(const QString& name);
	void setSongDurationTime(const QString& time);
    void setSongPath(const QString &path);

	QString getSongName();
	QString getSingersName();
	QString getSongDurationTime();
    QString getSongPath();
    QImage getImage();

private:
	Ui::ListItemClass ui;
    QString m_strPath;
    QImage m_image;
protected:
	virtual bool eventFilter(QObject* watched, QEvent* event)override;
};
