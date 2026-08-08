//
// Created by zhe lv on 2025/6/26.
//

#include "musicWidget.h"
#include <QVBoxLayout>
#include <QPainter>

musicWidget::musicWidget(QWidget *parent): QWidget(parent) {

    QHBoxLayout *horLayoutCentor = new QHBoxLayout(parent);
    horLayoutCentor->setContentsMargins(0, 0, 0, 0);
    horLayoutCentor->setSpacing(0);

    m_recorder = new WidgetRecord(this);
    m_recorder->setMinimumSize(320, 320);
    horLayoutCentor->addWidget(m_recorder, 1);

    m_lyricWidget = new LyricWidget(this);
    horLayoutCentor->addWidget(m_lyricWidget, 1);

}

musicWidget::~musicWidget() {

}

QWidget *musicWidget::GetWidget() {
    return this;
}

WidgetRecord *musicWidget::recorder() {
    return m_recorder;
}

LyricWidget *musicWidget::lyricWidget() {
    return m_lyricWidget;
}


