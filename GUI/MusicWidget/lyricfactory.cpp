
#include "lyricfactory.h"

#include <QFile>
#include <QTextStream>
#include <QTextCodec>
#include <QDebug>

//////////////////////////////////////////
LyricLine::LyricLine() {
    milliseconds = INT_MAX;
    text = " ";
}

LyricLine::LyricLine(int m, QString t) {
    milliseconds = m;
    text = t;
}

int LyricLine::getmilliseconds() const {
    return milliseconds;
}

QString LyricLine::gettext() const {
    return text;
}

/////////////////////////////////////////
/// \brief LyricFactoory::LyricFactoory
/// \param parent
/////////////////////////////////////////////

LyricFactory::LyricFactory(QObject *parent) :
    QObject(parent)
{
    m_currentIndex = 0;
}





bool LyricFactory::LoadLyricFile(const QString &fileName)
{
    clearData();
    setcurrentIndex(0);
    QFile flyric(fileName);
    if (!flyric.open(QIODevice::ReadOnly | QIODevice::Text)) {
        lyricData.clear();
        return false;
    }
    bool ok;
    QString textLine;
    QTextStream sin(& flyric);
    sin.setCodec("GBK");

    const QRegExp rx("\\[(\\d+):(\\d+(\\.\\d+)?)\\]"); //用来查找时间标签的正则表达式
    int pos = rx.indexIn(sin.readLine());//返回第一个匹配项的位置，如果没有匹配项则返回-1。

    if (pos == -1) {
        return false;
    }
    //qDebug() << "pos:" << pos;
    //qDebug() << "rx.matchedLength()" << rx.matchedLength();
        int milliseconds;
        while (!sin.atEnd()) {
            textLine = sin.readLine();
            textLine.mid(1, 1).toInt(&ok, 10);
            if (!ok) {
                continue;
            }
            milliseconds = (textLine.mid(1, 2).toInt(&ok) * 60 +
                textLine.mid(4, 2).toInt(&ok)) * 1000 +
                textLine.mid(7, 2).toInt(&ok) * 10;
            textLine = textLine.mid(pos + rx.matchedLength());
            lyricData.append(LyricLine(milliseconds, textLine));
        }
        flyric.close();
        return true;

}

int LyricFactory::findIndex(int position)
{
    if (lyricData.isEmpty()) return 0;

    //bug fix
    if (position == 0) {
        setcurrentIndex(0);
        return 0;
    }

    //bug fix end
    int countless = lyricData.count() - 1, mid = lyricData.count() / 2, diff = mid / 2;
    while (1) {
        if (lyricData.at(mid).getmilliseconds() <= position) {
            if (mid < countless && lyricData.at(mid + 1).getmilliseconds() > position) {
                break;
            } else {
                mid += diff;
            }
        } else {
            mid -= diff;
        }
        diff /= 2;
        if (diff == 0) {
            break;
        }
    }
    setcurrentIndex(mid);
    return mid;
}

void LyricFactory::SetIndex(int position)
{
    // 计算该行停留时间
    if (m_currentIndex + 1 < lyricData.count()) {
        int millSec = lyricData.at(m_currentIndex + 1).getmilliseconds() / 1000;
        if (millSec <= position) {
            m_currentIndex ++;
            emit currentIndexChanged(m_currentIndex);
        }
    }
}

void LyricFactory::setcurrentIndex(const int &i)
{
    if ((i >= 0 && (i < lyricData.count())) && m_currentIndex != i) {
        m_currentIndex = i;
        emit currentIndexChanged(m_currentIndex);
    }
}

QString LyricFactory::getTextline(int index)
{
    if ((index + 1) < lyricData.count()) {
        return lyricData.at(index).gettext();
    }

    return "";
}

QStringList LyricFactory::getLyricTexts()
{
    QStringList strLyrics;
    foreach (LyricLine line, lyricData) {
        strLyrics.append(line.gettext());
    }

    return strLyrics;
}

void LyricFactory::clearData()
{
    lyricData.clear();
    m_currentIndex = 0;
}
