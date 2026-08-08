#ifndef SCROLLINGTEXTITEM_H
#define SCROLLINGTEXTITEM_H


#include <QGraphicsTextItem>
#include <QTimer>
#include<QTextDocument>
#include<qDebug>
#include<QPainter>
class ScrollingTextItem : public QGraphicsTextItem {
    Q_OBJECT

public:
    explicit ScrollingTextItem(QGraphicsItem* parent = nullptr)
        : QGraphicsTextItem(parent), scrollSpeed(2), scrollOffset(0), width(0), textWidth(0) {
        //qDebug() << "ScrollingTextItem";
    }
    ~ScrollingTextItem() {
        if (timer) {
            timer->stop();
            delete timer;
            timer = nullptr;
        }
    }

    void setTextAndWidth(const QString& songtext, const QString& singertext, qreal targetWidth) {
        QString htmlContent = QString(
            "<span href='https://example.com/song_link' style='text-decoration:none; color:#525a6c; font-size:18px; font-family:Arial;'>%1</a>"
            " - "
            "<span href='https://example.com/artist_link' style='text-decoration:none; color:#9197a1; font-size:12px; font-family:Times New Roman;'>%2</a> "
        ).arg(songtext, singertext);
        setHtml(htmlContent);
        setOpenExternalLinks(true);
        width = targetWidth;
        textWidth = document()->size().width();
        setTextWidth(textWidth);
        // Begin scrolling only if text is wider than the provided width
        scrollOffset = 0;
        if (textWidth > width) {
            QString space = QString("&nbsp;").repeated(4);    // ����4�������� ;ʵ��
            QString concatenatedHtml = "<div style='white-space: nowrap;'>" + htmlContent + space+htmlContent  + "</div>";
            setHtml(concatenatedHtml);
            setOpenExternalLinks(true);
            textWidth = document()->size().width();
            setTextWidth(textWidth);
            startScrolling();
        }
        else {
            stopScrolling();
        }
    }


public slots:
    void scrollText() {
        scrollOffset -= scrollSpeed;
        if (scrollOffset < -textWidth/2) {
            scrollOffset = 0;
        }
        QGraphicsTextItem::update();
    }


protected:
    void paint(QPainter* painter, const QStyleOptionGraphicsItem* option, QWidget* widget) override {
        painter->translate(scrollOffset, 0);
        QGraphicsTextItem::paint(painter, option, widget);
        document()->drawContents(painter);
    }
private:
    void startScrolling() {
        if (!timer) {
            timer = new QTimer(this);
            QGraphicsTextItem::connect(timer, &QTimer::timeout, this, &ScrollingTextItem::scrollText);
        }
        timer->start(100);
    }

    void stopScrolling() {
        if (timer) {
            timer->stop();
        }
    }

    QTimer* timer = nullptr;
    qreal width;
    int textWidth;
    qreal scrollOffset;
    int scrollSpeed;
};

#endif // SCROLLINGTEXTBROWSER_H