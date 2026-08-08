#include "mySlider.h"
#include <QMouseEvent>
#include <QDebug>
#include <QPainter>
#include <QStyle>
#include <QStyleOptionSlider>
#include<QEvent>
#include<QCoreApplication>
mySlider::mySlider(QWidget* parent) :QSlider(parent)
{
    setMouseTracking(true);
    setTracking(false);
    m_dragging = false;
    installEventFilter(this);
}

mySlider::~mySlider()
{


}



void mySlider::mousePressEvent(QMouseEvent* event)
{
    QSlider::mousePressEvent(event);
   // event->accept();
    if (event->button() == Qt::LeftButton)
    {
            int currentX = event->pos().x();
            double per = currentX * 1.0 / this->width();
            int value = per * (this->maximum() - this->minimum()) + this->minimum();
            if (value > maximum()) {
                value = maximum();
            }
            if (value < minimum()) {
                value = minimum();
            }
            this->setValue(value);
            QRect rectHandle = gethandleRect();
            rectHandle.moveCenter(event->pos());
            if (rectHandle.contains(event->pos())) {
                m_dragging = true;
            }
            update();
            emit sliderPressed(); 
    }
}


void mySlider::mouseMoveEvent(QMouseEvent* event) {
        
        QSlider::mouseMoveEvent(event);
        
        if (m_dragging) {
            QRect rectHandle = gethandleRect();
            rectHandle.moveCenter(event->pos());
            if (!rectHandle.contains(event->pos())) {
                qDebug() << "!rectHandle.contains";
            }
            int currentX = event->pos().x();

            double per = currentX * 1.0 / this->width();
            int value = per * (this->maximum() - this->minimum()) + this->minimum();
            if (value > maximum()) {
                
                value = maximum();
            }
            if (value < minimum()) {
                value = minimum();
            }

            this->setValue(value);
            emit SliderDraggingUpdateTime(value);
        }
}


void mySlider::mouseReleaseEvent(QMouseEvent* event) {
    QSlider::mouseReleaseEvent(event);
    m_dragging = false;

    int currentX = event->pos().x();

    double per = currentX * 1.0 / this->width();

    int value = per * (this->maximum() - this->minimum()) + this->minimum();
    if (value > maximum()) {

        value = maximum();
    }
    if (value < minimum()) {
        value = minimum();
    }

    this->setValue(value);
    emit sliderReleased();
}
void mySlider::paintEvent(QPaintEvent* event) {
    QSlider::paintEvent(event);
    if (underMouse() || isSliderDown()) {
        QPainter painter(this);
        QRect handleRect = gethandleRect();
        painter.setPen(Qt::NoPen);
        QColor customColor(240, 240, 240); 
        painter.setBrush(QBrush(customColor));
        painter.drawEllipse(handleRect);
    }
}


bool mySlider::eventFilter(QObject* obj, QEvent* event)  {
    if (obj == this && (event->type() == QEvent::HoverEnter || event->type() == QEvent::HoverLeave)) {
        update();
    }
    return QSlider::eventFilter(obj, event);
}

QRect mySlider::gethandleRect() {
    QStyleOptionSlider opt;
    initStyleOption(&opt);
    QRect handleRect = style()->subControlRect(QStyle::CC_Slider, &opt, QStyle::SC_SliderHandle, this);

    QPoint center = handleRect.center();

    int radius = qMin(handleRect.width(), handleRect.height()) * 6;
    return QRect(center.x() - radius, center.y() - radius, 2 * radius, 2 * radius);
}


