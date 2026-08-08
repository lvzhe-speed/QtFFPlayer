#ifndef MYSLIDER_H
#define MYSLIDER_H

#include <QObject>
#include <QSlider>



class mySlider :public QSlider
{
    Q_OBJECT
public:
    mySlider( QWidget* parent = nullptr);
    ~mySlider();

signals:
    void SliderDraggingUpdateTime(int);
protected:
    void mousePressEvent(QMouseEvent* event)override;//����
    void mouseMoveEvent(QMouseEvent* event)override;
    void mouseReleaseEvent(QMouseEvent* event)override;
    void paintEvent(QPaintEvent* event) override;
    bool eventFilter(QObject* obj, QEvent* event) override;
private:
    bool m_dragging;
    QRect gethandleRect();
};


#endif
