#pragma once

#include <QObject>
#include <QImage>
#include <QTimer>
#include <vector>
#include <QJsonArray> // 【关键】必须包含这个头文件
#include <QRectF>     
#include <QPointF>    

class DicomPlayer : public QObject
{
    Q_OBJECT
public:
    explicit DicomPlayer(QObject *parent = nullptr);
    ~DicomPlayer() override = default;

    void loadSeries(const QString &path);
    void play();
    void pause();

    // Get current frame for display
    QImage currentFrame() const;

    // 【新增】设置当前帧的 AI 推理结果
    void setInferenceResults(const QJsonArray &results);
    
    // 【新增】获取当前的 AI 结果
    QJsonArray inferenceResults() const;

    // 【新增】静态辅助工具：计算引线连接点
    static QPointF findClosestPointOnRectBorder(const QRectF& rect, const QPointF& point);

signals:
    void frameReady(const QImage &frame);

private slots:
    void onTick();

private:
    std::vector<QImage> m_frames;
    QTimer m_timer;
    int m_currentIndex{0};
    
    // 【关键】新增成员变量，报错就是因为找不到它
    QJsonArray m_inferenceResults; 
};