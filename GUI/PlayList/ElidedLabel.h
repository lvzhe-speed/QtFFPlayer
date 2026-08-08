#ifndef ELIDEDLABEL_H
#define ELIDEDLABEL_H

#include <QLabel>
#include <QPainter>

class ElidedLabel : public QLabel {
    Q_OBJECT

public:
    explicit ElidedLabel(QWidget* parent = nullptr) : QLabel(parent) {}

protected:
    void paintEvent(QPaintEvent* event) override {
        QPainter painter(this);
        QFontMetrics metrics = painter.fontMetrics();
        QString elidedText = metrics.elidedText(text(), Qt::ElideRight, width());
        painter.drawText(rect(), Qt::AlignLeft, elidedText);
    }
};

#endif // ELIDEDLABEL_H