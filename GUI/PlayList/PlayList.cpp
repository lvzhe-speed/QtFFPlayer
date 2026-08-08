#include "PlayList.h"
#include <QFile>
#include <QDir>
#include "../PlayMedia//MusicBeans.h"
#include <qDebug>

PlayList::PlayList(QWidget* parent)
	: QWidget(parent)
{
	ui.setupUi(this);

	QFile file(":/GUI/PlayList/playlistStyles.qss");

	if (file.exists()) {

		file.open(QFile::ReadOnly);

		QString styleSheet = QLatin1String(file.readAll());

		this->setStyleSheet(styleSheet);

		file.close();
	}

	ui.listWidget->setStyleSheet("QListWidget::Item{height:70px;border:0px solid gray;}"
		"QListWidget::Item:hover{color:#f6f6f7;border:0px solid gray;}"
		"QListWidget::Item:selected{ color:#f6f6f7;border:0px solid gray;}"
		"QListWidget::Item:selected:active{color:#f6f6f7;border:0px solid gray;}"
	"QListWidget:focus{outline: 0px;}");

    // 播放列表
    m_playList = new QMediaPlaylist(this);
    m_playList->setPlaybackMode(QMediaPlaylist::Loop);
    // 播放列表当前索引发生变化时，更新 QListWidget 选中状态
    connect(m_playList, SIGNAL(currentIndexChanged(int)), this, SLOT(SltCurrMediaChanged(int)));

// 用户点击 QListWidget 的某项时，更新播放列表当前索引
    connect(ui.listWidget, &QListWidget::itemClicked, this, [this](QListWidgetItem* item) {
        int row = ui.listWidget->row(item);  // 获取被点击项的索引
        m_playList->setCurrentIndex(row);    // 设置播放列表的当前索引
    });

}

PlayList::~PlayList()
{
m_playList->clear();
}

QWidget* PlayList::GetWidget()
{
	return this;
}

QMediaPlaylist *PlayList::playList() {
    return m_playList;
}

void PlayList::SltCurrMediaChanged(int index)
{
    ui.listWidget->setCurrentRow(index);
    QListWidgetItem *item = ui.listWidget->currentItem();
    if (nullptr != item) {
        PlayListItem *playItem= qobject_cast<PlayListItem* > (ui.listWidget->itemWidget(item));
        if (playItem!= nullptr) {
            emit signalMediaChanged(playItem->getSongName(), playItem->getSongPath(),playItem->getImage());
        }
    }
}

void PlayList::setPlayListItem(PlayListItem* playItem) {

		QListWidgetItem* item = new QListWidgetItem(ui.listWidget);
		ui.listWidget->addItem(item);
		ui.listWidget->setItemWidget(item, playItem);
}


