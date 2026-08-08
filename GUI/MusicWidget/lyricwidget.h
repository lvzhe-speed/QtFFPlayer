
#ifndef LYRICWIDGET_H
#define LYRICWIDGET_H

#include <QWidget>
#include <QString>
#include <QStringList>
#include "lyricfactory.h"


class LyricWidget : public QWidget
{
    Q_OBJECT
public:
    explicit LyricWidget(QWidget* parent = 0);
    ~LyricWidget();

    void LoadLyricFile(const QString& name, const QString& path);
    void ChangePostion(qint64 postion);
    void ShowErrorString();
    void SetLyricPostion(int postion);
signals:

public slots:

private:
    LyricFactory* m_lyricFactory;
#ifdef AUTO_DOWNLOAD_LYRIC
    NetdownLyric* m_networkLyric;
#endif

    QStringList     m_strLyricLines;
    QString         m_strSongName;

    qreal           m_lineHeight;

    int             m_nCurrentIndex;
    int             m_nStartIndex;
    QString         m_strLyricPath;

    bool            m_bLyricLoad;
    bool            m_bError;
    int             m_nShowCount;
private slots:
    void SltCurrentIndexChanged(int index);
    void SltLoadNetLyric(const QString& file);

protected:
    void paintEvent(QPaintEvent*);
    void drawLyricLines(QPainter* painter);
};

#endif // LYRICWIDGET_H
