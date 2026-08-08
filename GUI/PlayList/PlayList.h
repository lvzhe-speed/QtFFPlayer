#pragma once
#include "ui_PlayList.h"
#include "PlayListItem.h"
#include <QMediaPlaylist>
class PlayList
	: public QWidget
{
	Q_OBJECT

public:
	PlayList(QWidget *parent=nullptr);
	~PlayList();
	QWidget* GetWidget();
    QMediaPlaylist *playList();
    void setPlayListItem(PlayListItem* playItem);
private:
	Ui::PlayListClass ui;
    QMediaPlaylist *m_playList;
private slots:
    void SltCurrMediaChanged(int index);

signals:
    void signalMediaChanged(const QString &fileName, const QString &filePath,const QImage &image);
};