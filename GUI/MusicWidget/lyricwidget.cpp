
#include "lyricwidget.h"
#include <QApplication>
#include <QPainter>
#include <QDebug>

#define LYRIC_LINE_HEIGHT       44

LyricWidget::LyricWidget(QWidget* parent) : QWidget(parent)
{
    m_nShowCount = 10;
    m_bLyricLoad = true;
    m_bError = false;


    m_strSongName = tr(u8"加载中...");
    m_nCurrentIndex = 0;

    // 歌词处理
    m_lyricFactory = new LyricFactory(this);
    connect(m_lyricFactory, SIGNAL(currentIndexChanged(int)), this, SLOT(SltCurrentIndexChanged(int)));
#ifdef AUTO_DOWNLOAD_LYRIC
    // 网络更新歌词
    m_networkLyric = new NetdownLyric(this);
    connect(m_networkLyric, SIGNAL(signalDownFinished(QString)), this, SLOT(SltLoadNetLyric(QString)));
#endif
}

LyricWidget::~LyricWidget()
{

}

void LyricWidget::LoadLyricFile(const QString& name, const QString& path)
{
    m_strSongName = name;
    m_strLyricPath = path;
    m_strLyricPath.remove(m_strLyricPath.length() - 4, 4);
    m_strLyricPath.append(".lrc");

    m_strLyricLines.clear();
    m_nStartIndex = 0;
    m_nCurrentIndex = 0;
    m_bLyricLoad = m_lyricFactory->LoadLyricFile(m_strLyricPath);
    qDebug() << "load lrc" << m_bLyricLoad << m_strSongName << m_strLyricPath;
    if (m_bLyricLoad)
    {
        m_bError = false;
        m_strLyricLines = m_lyricFactory->getLyricTexts();
    }
    else {
        QString strSong = name;;
        if (m_strSongName.contains("-")) {
            QStringList strConfig = m_strSongName.split("-");
            strSong = strConfig.at(0);
        }

        strSong.remove(" ");
#ifdef AUTO_DOWNLOAD_LYRIC
        m_networkLyric->searchNetLyric(strSong, name);
#endif
    }
    this->update();
}

void LyricWidget::ChangePostion(qint64 postion)
{
    m_lyricFactory->SetIndex(postion / 1000);
}

void LyricWidget::ShowErrorString()
{
    m_strLyricLines.clear();
    m_bError = true;
}

void LyricWidget::SetLyricPostion(int postion)
{
    if (!m_bLyricLoad) return;
    m_lyricFactory->findIndex(postion);
}

void LyricWidget::SltCurrentIndexChanged(int index)
{
    m_nStartIndex = (index < (m_nShowCount / 2)) ? 0 : (index - (m_nShowCount / 2));
    m_nCurrentIndex = index;
    this->update();
}

void LyricWidget::SltLoadNetLyric(const QString& file)
{
    qDebug() << "file" << file;
    m_strLyricLines.clear();
    m_nStartIndex = 0;
    m_nCurrentIndex = 0;
    m_bLyricLoad = m_lyricFactory->LoadLyricFile(m_strLyricPath + file + ".lrc");
    if (m_bLyricLoad)
    {
        m_bError = false;
        m_strLyricLines = m_lyricFactory->getLyricTexts();
    }
    this->update();
}


void LyricWidget::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.fillRect(0, 0, this->width(), this->height(), Qt::transparent);

    QFont font;
    font.setPixelSize(24);
    font.setBold(true);
    painter.setFont(font);
    painter.setPen("#80FFFF");
    painter.drawText(0, 0, this->width(), 52, Qt::AlignCenter, u8"歌曲：" + m_strSongName);

    font.setPixelSize(20);
    font.setBold(false);
    painter.setFont(font);
    if (m_strLyricLines.isEmpty()) {
        painter.setPen("#25242a");
        QRect rect(0, 60, this->width(), this->height() - 52);
        if (m_bError) {
            painter.drawText(rect, Qt::AlignCenter, tr(u8"音乐文件格式解析错误"));
        }
        else {
            painter.drawText(rect, Qt::AlignCenter,
                             m_bLyricLoad ? tr(u8"正在加载歌曲...") :
                             tr(u8"未找到歌词文件"));
        }
    }
    else {
        drawLyricLines(&painter);
    }
}

void LyricWidget::drawLyricLines(QPainter* painter)
{
    painter->save();
    QTextOption option;
    option.setWrapMode(QTextOption::WordWrap);
    option.setAlignment(Qt::AlignCenter);

    QRect rect(0, 0, this->width(), 52);
    int index = 0;
    for (int i = 0; i < m_nShowCount; i++) {
        rect = QRect(rect.left(), rect.bottom(), rect.width(), LYRIC_LINE_HEIGHT);
        index = m_nStartIndex + i;
        QString strText = index < m_strLyricLines.size() ? m_strLyricLines.at(index) : "";
        painter->setPen(index == m_nCurrentIndex ? Qt::green : QColor("#25242a"));
        painter->drawText(rect, strText, option);
    }
    painter->restore();
}
