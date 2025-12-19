#include "DicomPlayer.h"
#include "DicomReader.h"
#include <QApplication>
#include <QDebug>
#include <QtMath> // 用于数学计算

DicomPlayer::DicomPlayer(QObject *parent)
    : QObject(parent)
{
    connect(&m_timer, &QTimer::timeout, this, &DicomPlayer::onTick);
    m_timer.setInterval(40); // ~25fps
}

void DicomPlayer::loadSeries(const QString &path)
{
    qDebug() << "DicomPlayer loadSeries from" << path;
    QApplication::setOverrideCursor(Qt::WaitCursor);

    DicomReader reader;
    std::vector<QImage> frames;
    const bool ok = reader.loadSeries(path, frames);

    QApplication::restoreOverrideCursor();

    if (!ok || frames.empty())
    {
        qWarning() << "Failed to load DICOM series" << path;
        m_frames.clear();
        m_currentIndex = 0;
        m_inferenceResults = QJsonArray(); // 清空结果
        m_timer.stop();
        return;
    }

    m_frames = std::move(frames);
    m_currentIndex = 0;
    m_inferenceResults = QJsonArray(); // 清空旧结果

    emit frameReady(m_frames.front());
    play();
}

void DicomPlayer::play()
{
    if (m_frames.empty())
    {
        qDebug() << "No frames loaded";
        return;
    }
    
    if (!m_timer.isActive())
        m_timer.start();
}

void DicomPlayer::pause()
{
    m_timer.stop();
}

void DicomPlayer::onTick()
{
    if (m_frames.empty())
        return;
    m_currentIndex = (m_currentIndex + 1) % static_cast<int>(m_frames.size());
    emit frameReady(m_frames[m_currentIndex]);
}

QImage DicomPlayer::currentFrame() const
{
    if (m_frames.empty() || m_currentIndex < 0 || m_currentIndex >= static_cast<int>(m_frames.size()))
        return QImage();
    return m_frames[m_currentIndex];
}

// 实现设置函数
void DicomPlayer::setInferenceResults(const QJsonArray &results)
{
    m_inferenceResults = results;
    qDebug() << "DicomPlayer stored inference results, count:" << results.size();
}

// 实现获取函数
QJsonArray DicomPlayer::inferenceResults() const
{
    return m_inferenceResults;
}

// 实现数学辅助函数
QPointF DicomPlayer::findClosestPointOnRectBorder(const QRectF& rect, const QPointF& point)
{
    qreal x = qBound(rect.left(), point.x(), rect.right());
    qreal y = qBound(rect.top(), point.y(), rect.bottom());

    if (rect.contains(QPointF(x, y))) {
        qreal dl = qAbs(point.x() - rect.left());
        qreal dr = qAbs(point.x() - rect.right());
        qreal dt = qAbs(point.y() - rect.top());
        qreal db = qAbs(point.y() - rect.bottom());

        qreal minList[] = {dl, dr, dt, db};
        qreal minDist = dl;
        for(int i=1; i<4; ++i) minDist = qMin(minDist, minList[i]);

        if (qFuzzyCompare(minDist, dl)) x = rect.left();
        else if (qFuzzyCompare(minDist, dr)) x = rect.right();
        else if (qFuzzyCompare(minDist, dt)) y = rect.top();
        else y = rect.bottom();
    }

    return QPointF(x, y);
}