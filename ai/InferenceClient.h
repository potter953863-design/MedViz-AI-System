#pragma once

#include <QObject>
#include <QImage>
#include <QVector>
#include <QRect>
#include <memory>

class RemoteApi;

class InferenceClient : public QObject
{
    Q_OBJECT
public:
    explicit InferenceClient(QObject *parent = nullptr);
    ~InferenceClient() override = default;

    // New interface: run inference on QImage
    void runInference(const QImage &image);

    // Legacy interface (for backward compatibility)
    void run(const QString &modelId, const QString &dicomPath);

    // Set RemoteApi instance (dependency injection)
    void setRemoteApi(RemoteApi *api) { m_remoteApi = api; }

signals:
    // Signal emitted when inference completes with detection boxes
    void inferenceResultBoxes(const QVector<QRect> &boxes, const QVector<QString> &labels, const QVector<double> &confidences);

    // Signal emitted when inference completes with segmentation overlay
    void inferenceResultOverlay(const QImage &overlay);

    // Signal emitted on error
    void inferenceError(const QString &error);

private:
    QByteArray imageToBase64(const QImage &image);
    QImage createOverlayFromMask(const QJsonObject &maskData, int width, int height);
    QVector<QRect> parseDetectionBoxes(const QJsonObject &response);

    RemoteApi *m_remoteApi{nullptr};
};

