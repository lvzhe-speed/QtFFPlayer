#include"PlayListItem.h"
#include<QFile>
PlayListItem::PlayListItem(QWidget* parent)
	:QWidget(parent)
{
	ui.setupUi(this);
	ui.coverlable->setPixmap(QString(":/res/ic_cd.png"));
    m_image= QImage();
	QFile file(":/GUI/PlayList/listItemStyles.qss");

	if (file.exists()) {

		file.open(QFile::ReadOnly);

		QString styleSheet = QLatin1String(file.readAll());

		this->setStyleSheet(styleSheet);

		file.close();
	}

	ui.likeButton->setCheckable(true);
	ui.stackedWidget->setCurrentIndex(0);

	installEventFilter(this);
}

PlayListItem::PlayListItem(const QString &path, const QString &name,QWidget* parent)
        : QWidget(parent), m_strPath(path) // 使用初始化列表
{
    ui.setupUi(this);
    ui.coverlable->setPixmap(QString(":/res/ic_cd.png"));
    m_image= QImage();
    QFile file(":/GUI/PlayList/listItemStyles.qss");

    if (file.exists()) {
        file.open(QFile::ReadOnly);
        QString styleSheet = QLatin1String(file.readAll());
        this->setStyleSheet(styleSheet);
        file.close();
    }

    ui.likeButton->setCheckable(true);
    ui.stackedWidget->setCurrentIndex(0);

    installEventFilter(this);

    setSongName(name);
}

PlayListItem::PlayListItem(const QString &path, const QString &name, const QImage &image, QWidget *parent) {
    ui.setupUi(this);
    ui.coverlable->setPixmap(QPixmap::fromImage(image));
    m_image=image;
    QFile file(":/GUI/PlayList/listItemStyles.qss");

    if (file.exists()) {
        file.open(QFile::ReadOnly);
        QString styleSheet = QLatin1String(file.readAll());
        this->setStyleSheet(styleSheet);
        file.close();
    }

    ui.likeButton->setCheckable(true);
    ui.stackedWidget->setCurrentIndex(0);

    installEventFilter(this);

    setSongName(name);
}

PlayListItem::~PlayListItem()
{

}

void PlayListItem::setSongCover(const QString& path)
{
	ui.coverlable->setPixmap(path);
}

void PlayListItem::setSongName(const QString& name)
{
	ui.songlabel->setText(name);
	ui.songlabel_hover->setText(name);
}

void PlayListItem::setSingersName(const QString& name)
{
	ui.singerlabel->setText(name);
	ui.singerlabel_hover->setText(name);
}


void PlayListItem::setSongDurationTime(const QString& time)
{
	ui.timelabel->setText(time);
}

QString PlayListItem::getSongName()
{
	return ui.songlabel->text();
}

QString PlayListItem::getSingersName()
{
	return ui.singerlabel->text();
}

QString PlayListItem::getSongDurationTime()
{
	return ui.timelabel->text();
}


bool PlayListItem::eventFilter(QObject* watched, QEvent* event) {
	if (event->type() == QEvent::Enter) {
		ui.stackedWidget->setCurrentIndex(1);
	}
	else if (event->type() == QEvent::Leave) {
		ui.stackedWidget->setCurrentIndex(0);
	}
	return QWidget::eventFilter(watched, event);
}

void PlayListItem::setSongPath(const QString &path) {
m_strPath=path;
}

QString PlayListItem::getSongPath() {
    return m_strPath;
}

QImage PlayListItem::getImage() {
    return m_image;
}




