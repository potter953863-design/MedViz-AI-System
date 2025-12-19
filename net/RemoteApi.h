#pragma once

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QJsonObject>
#include <functional>
#include <memory>

class QNetworkAccessManager;
class QNetworkReply;

class RemoteApi : public QObject
{
    Q_OBJECT
public:
    explicit RemoteApi(QObject *parent = nullptr);
    ~RemoteApi() override;

    void setBaseUrl(const QString &url);
    void setMockMode(bool enabled) { m_useMock = enabled; }
    bool isMockMode() const { return m_useMock; }

    // Training API
    void startTraining(const QString &datasetId, const QString &model);

    // Inference API
    void sendInferenceRequest(
        const QByteArray &imageJson,
        std::function<void(const QJsonObject &)> onSuccess,
        std::function<void(const QString &)> onError);

    // Legacy interface (for backward compatibility)
    void runInference(const QString &modelId, const QString &imagePath);

private slots:
    void onInferenceFinished();

private:
    void generateMockResponse(std::function<void(const QJsonObject &)> onSuccess);

    QString m_baseUrl{"https://paddle.example.com/api"};
    std::unique_ptr<QNetworkAccessManager> m_networkManager;
    bool m_useMock{true}; // Default to mock mode for testing

    // Callback storage for async requests
    std::function<void(const QJsonObject &)> m_currentSuccessCallback;
    std::function<void(const QString &)> m_currentErrorCallback;
    QNetworkReply *m_currentReply{nullptr};
};
