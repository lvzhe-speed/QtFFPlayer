#include "Peeling.h"

Peeling::Peeling(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);

	setWindowFlags(Qt::FramelessWindowHint);
	InitConnect();
    ui.btn_black->setIcon(QIcon(":/res/skin_peeler/black.png"));
    ui.btn_blue->setIcon(QIcon(":/res/skin_peeler/blue.png"));
    ui.btn_gold->setIcon(QIcon(":/res/skin_peeler/gold.png"));
    ui.btn_green->setIcon(QIcon(":/res/skin_peeler/green.png"));
    ui.btn_pink->setIcon(QIcon(":/res/skin_peeler/pink.png"));
    ui.btn_red->setIcon(QIcon(":/res/skin_peeler/red.png"));
}

Peeling::~Peeling()
{}

void Peeling::InitConnect()
{
	connect(ui.btn_black, &QPushButton::clicked, [this]() {
		emit SignalSetCustomWidgetQss("title_bar_black.qss");
	});

	connect(ui.btn_red, &QPushButton::clicked, [this]() {
		emit SignalSetCustomWidgetQss("title_bar_red.qss");
	});

	connect(ui.btn_pink, &QPushButton::clicked, [this]() {
		emit SignalSetCustomWidgetQss("title_bar_pink.qss");
	});

	connect(ui.btn_blue, &QPushButton::clicked, [this]() {
		emit SignalSetCustomWidgetQss("title_bar_blue.qss");
	});

	connect(ui.btn_gold, &QPushButton::clicked, [this]() {
		emit SignalSetCustomWidgetQss("title_bar_gold.qss");
	});

	connect(ui.btn_green, &QPushButton::clicked, [this]() {
		emit SignalSetCustomWidgetQss("title_bar_green.qss");
	});
}
