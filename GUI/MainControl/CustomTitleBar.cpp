#include "CustomTitleBar.h"
#include <QAction>
#include <qpushbutton.h>
CustomTitleBar::CustomTitleBar(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);

    InitUi();

    InitConnect();
}

CustomTitleBar::~CustomTitleBar()
{}

// 初始化
void CustomTitleBar::InitUi()
{
    setFixedHeight(75);

    // 将鼠标追踪设置为真，以便在拖动时正常工作
    setMouseTracking(true);

    // 搜索框
    QAction* actionSearch = new QAction(ui.edit_search_);
    actionSearch->setIcon(QIcon(":/res/search.png"));
    actionSearch->setChecked(false);
    ui.edit_search_->addAction(actionSearch, QLineEdit::LeadingPosition);

    ui.btn_skin_->setIcon(QIcon(":/res/title_bar/skin.png"));
    ui.btn_back_->setIcon(QIcon(":/res/title_bar/back.png"));
    ui.btn_forward_->setIcon(QIcon(":/res/title_bar/forward.png"));
    ui.btn_close_->setIcon(QIcon(":/res/title_bar/close.png"));
    ui.btn_max_->setIcon(QIcon(":/res/title_bar/maximize.png"));
    ui.btn_min_->setIcon(QIcon(":/res/title_bar/mini.png"));
    ui.btn_head_->setIcon(QIcon(":/res/title_bar/profile.png"));
    ui.btn_login_->setIcon(QIcon(":/res/title_bar/deloperator.png"));
    ui.btn_msg_->setIcon(QIcon(":/res/title_bar/message.png"));
    ui.btn_mini_->setIcon(QIcon(":/res/title_bar/hide.png"));
    ui.btn_setting_->setIcon(QIcon(":/res/title_bar/setting.png"));
    ui.btn_speech_->setIcon(QIcon(":/res/title_bar/ASR.png"));
    ui.btn_vip_->setIcon(QIcon(":/res/title_bar/vip.png"));
    ui.label->setPixmap(QPixmap(":/res/title_bar/title.png"));

    SettingQss("title_bar_black.qss");
}

// 初始化连接
void CustomTitleBar::InitConnect()
{
    // 最小化
    connect(ui.btn_min_, &QPushButton::clicked, [this]() {
        parentWidget()->showMinimized();
    });

    // 最大化
    connect(ui.btn_max_, &QPushButton::clicked, [this]() {
        parentWidget()->isMaximized() ? parentWidget()->showNormal() : parentWidget()->showMaximized();
    });

    // 关闭
    connect(ui.btn_close_, &QPushButton::clicked, [this]() {
        parentWidget()->close();
    });

    // 前一个
	connect(ui.btn_back_, &QPushButton::clicked, [this]() {
		emit SignalForwardAndBackWard(true);
	});

    // 后一个
	connect(ui.btn_forward_, &QPushButton::clicked, [this]() {
		emit SignalForwardAndBackWard(false);
	});

	connect(ui.btn_skin_, &QPushButton::clicked, [this](bool checked) {
        emit SignalPeelingShow(checked);
	});

}

void CustomTitleBar::setBtnSkinChecked(bool checked) {

    ui.btn_skin_->setChecked(checked);
}

// 设置qss
void CustomTitleBar::SettingQss(const std::string& _qssFileName)
{
	QString filePath = AppPath + "/../GUI/MainControl/" + StdString2QString(_qssFileName);
	QFile qssFile(filePath);
	if (!qssFile.open(QFile::ReadOnly | QFile::Text))
		return;
	QString qss = StdString2QString(qssFile.readAll());

	ui.btn_back_->setStyleSheet(qss);
	ui.btn_forward_->setStyleSheet(qss);
	ui.edit_search_->setStyleSheet(qss);
	ui.btn_speech_->setStyleSheet(qss);
	ui.btn_head_->setStyleSheet(qss);
	ui.btn_login_->setStyleSheet(qss);
	ui.btn_vip_->setStyleSheet(qss);
	ui.btn_skin_->setStyleSheet(qss);
	ui.btn_setting_->setStyleSheet(qss);
	ui.btn_msg_->setStyleSheet(qss);
	ui.btn_mini_->setStyleSheet(qss);
	ui.btn_min_->setStyleSheet(qss);
	ui.btn_max_->setStyleSheet(qss);
	ui.btn_close_->setStyleSheet(qss);

	qssFile.close();

    cur_qss_file_name_ = _qssFileName;

    update();
}

// 鼠标按下事件
void CustomTitleBar::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) 
    {
        // 记录鼠标按下时的初始位置
        dragStartPosition_ = event->globalPos() - parentWidget()->geometry().topLeft();
    }
}

// 鼠标移动事件，用于实现拖动效果
void CustomTitleBar::mouseMoveEvent(QMouseEvent* event)
{
    if (event->buttons() & Qt::LeftButton) {

        QWidget* pWindow = this->window();

        if (pWindow->isMaximized()) //界面最大时，先还原再移动
        {
            pWindow->showNormal();

            //防止鼠标指针在界面之外
            dragStartPosition_ = QPoint(200, 10);
            pWindow->move(event->globalPos().x() - 200, event->globalPos().y());
        }
        else
        {
            QPoint movePot = event->globalPos() - dragStartPosition_;
            pWindow->move(movePot);
        }
    }
}

// 绘制自定义标题栏的背景
void CustomTitleBar::paintEvent(QPaintEvent* event)
{
    // 在这里绘制标题栏的背景
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if(cur_qss_file_name_ == "title_bar_red.qss")
        painter.fillRect(rect(), QColor("#EC4141"));  // 设置背景颜色为红色
	else if (cur_qss_file_name_ == "title_bar_pink.qss")
		painter.fillRect(rect(), QColor("#FBA7C7"));
	else if (cur_qss_file_name_ == "title_bar_black.qss")
		painter.fillRect(rect(), QColor("#222225"));
	else if (cur_qss_file_name_ == "title_bar_blue.qss")
		painter.fillRect(rect(), QColor("#66C0FD"));
	else if (cur_qss_file_name_ == "title_bar_green.qss")
		painter.fillRect(rect(), QColor("#53C576"));
	else if (cur_qss_file_name_ == "title_bar_gold.qss")
		painter.fillRect(rect(), QColor("#FBD180"));
}