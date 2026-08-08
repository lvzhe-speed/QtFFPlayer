//
// Created by zhe lv on 2025/6/26.
//

#pragma once

#include <QWidget>
#include "widgetrecord.h"
#include "lyricwidget.h"
#include "../PlayMedia/PlayMedia.h"
class musicWidget:public QWidget{
Q_OBJECT
public:
    explicit musicWidget(QWidget* parent= nullptr);
    ~musicWidget();
    QWidget* GetWidget();
    WidgetRecord* recorder();
    LyricWidget* lyricWidget();
private:
    WidgetRecord* m_recorder;
    LyricWidget* m_lyricWidget;

};



