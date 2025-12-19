#include "RemoteApi.h"

#include <QDebug>
#include <QUrl>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include <QRandomGenerator>
#include <QJsonParseError>

RemoteApi::RemoteApi(QObject *parent)
    : QObject(parent),
      m_networkManager(std::make_unique<QNetworkAccessManager>(this))
{
    // 【修改点 1】: 将基础 URL 指向本地 Python Flask 服务器
    m_baseUrl = "http://127.0.0.1:5000";
    
    // 【修改点 2】: 关闭 Mock 模式，强制使用真实网络请求
    m_useMock = false; 

    qDebug() << "[RemoteApi] Initialized with base URL:" << m_baseUrl;
    qDebug() << "[RemoteApi] Mock mode:" << (m_useMock ? "ON" : "OFF");
}

RemoteApi::~RemoteApi() = default;

void RemoteApi::setBaseUrl(const QString &url)
{
    m_baseUrl = url;
    qDebug() << "[RemoteApi] Base URL set to:" << m_baseUrl;
}

void RemoteApi::startTraining(const QString &datasetId, const QString &model)
{
    qDebug() << "[RemoteApi] startTraining" << datasetId << model << "url:" << m_baseUrl;
    
    if (m_useMock)
    {
        qDebug() << "[RemoteApi] Mock mode: Training request would be sent to" << m_baseUrl << "/train";
        return;
    }

    // 简单的真实训练请求实现 (发送给 Python)
    if (!m_networkManager) return;

    QUrl url(m_baseUrl + "/train");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    QJsonObject json;
    json["dataset_id"] = datasetId;
    json["model"] = model;
    
    // 发送请求但不阻塞等待结果 (Fire and forget for demo)
    m_networkManager->post(request, QJsonDocument(json).toJson());
    qDebug() << "[RemoteApi] Sent real training request to" << url.toString();
}

void RemoteApi::runInference(const QString &modelId, const QString &imagePath)
{
    qDebug() << "[RemoteApi] runInference (legacy)" << modelId << imagePath;
    // Legacy interface - kept for backward compatibility
}

void RemoteApi::sendInferenceRequest(
    const QByteArray &imageJson,
    std::function<void(const QJsonObject &)> onSuccess,
    std::function<void(const QString &)> onError)
{
    // 1. 检查 Mock 模式
    // 因为构造函数里设为了 false，这里会跳过
    if (m_useMock)
    {
        qDebug() << "[RemoteApi] Mock mode: Simulating inference request...";
        m_currentSuccessCallback = onSuccess;
        m_currentErrorCallback = onError;

        QTimer::singleShot(1000, this, [this]() {
            generateMockResponse(m_currentSuccessCallback);
        });
        return;
    }

    // 2. 真实网络请求 (Real network request)
    // 程序将执行到这里
    if (!m_networkManager)
    {
        if (onError)
            onError("Network manager not initialized");
        return;
    }

    // Store callbacks
    m_currentSuccessCallback = onSuccess;
    m_currentErrorCallback = onError;

    // Construct request URL
    QUrl url(m_baseUrl + "/inference");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Accept", "application/json");

    // Send POST request
    m_currentReply = m_networkManager->post(request, imageJson);

    // Connect finished signal
    connect(m_currentReply, &QNetworkReply::finished, this, &RemoteApi::onInferenceFinished);
    connect(m_currentReply, &QNetworkReply::errorOccurred, this, [this, onError](QNetworkReply::NetworkError error) {
        if (onError)
        {
            QString errorMsg = QString("Network error: %1").arg(error);
            qWarning() << "[RemoteApi]" << errorMsg;
            onError(errorMsg);
        }
    });

    qDebug() << "[RemoteApi] Sending REAL inference request to" << url.toString();
}

void RemoteApi::onInferenceFinished()
{
    if (!m_currentReply)
        return;

    if (m_currentReply->error() != QNetworkReply::NoError)
    {
        QString errorString = m_currentReply->errorString();
        qWarning() << "[RemoteApi] Request failed:" << errorString;
        if (m_currentErrorCallback)
            m_currentErrorCallback(errorString);
        m_currentReply->deleteLater();
        m_currentReply = nullptr;
        return;
    }

    // Read response
    QByteArray responseData = m_currentReply->readAll();
    qDebug() << "[RemoteApi] Received response:" << responseData;

    // Parse JSON
    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(responseData, &parseError);
    if (parseError.error != QJsonParseError::NoError)
    {
        QString errorMsg = QString("JSON parse error: %1").arg(parseError.errorString());
        qWarning() << "[RemoteApi]" << errorMsg;
        if (m_currentErrorCallback)
            m_currentErrorCallback(errorMsg);
    }
    else if (doc.isObject())
    {
        QJsonObject result = doc.object();
        if (m_currentSuccessCallback)
            m_currentSuccessCallback(result);
    }
    else
    {
        if (m_currentErrorCallback)
            m_currentErrorCallback("Invalid JSON response format");
    }

    m_currentReply->deleteLater();
    m_currentReply = nullptr;
}

// 这个函数保留作为备用，但现在不会被调用
void RemoteApi::generateMockResponse(std::function<void(const QJsonObject &)> onSuccess)
{
    QJsonObject response;
    bool useDetection = true;

    if (useDetection)
    {
        QJsonArray boxes;
        int numBoxes = QRandomGenerator::global()->bounded(1, 4); 

        for (int i = 0; i < numBoxes; ++i)
        {
            QJsonObject box;
            box["x"] = 50 + QRandomGenerator::global()->bounded(300);
            box["y"] = 50 + QRandomGenerator::global()->bounded(300);
            box["w"] = 100 + QRandomGenerator::global()->bounded(150);
            box["h"] = 100 + QRandomGenerator::global()->bounded(150);
            box["confidence"] = 0.8 + QRandomGenerator::global()->generateDouble() * 0.2;
            box["class"] = QString("lesion_%1").arg(i + 1);
            boxes.append(box);
        }

        response["type"] = "detection";
        response["boxes"] = boxes;
        response["image_width"] = 512;
        response["image_height"] = 512;
    }
    else
    {
        QJsonObject mask;
        mask["format"] = "rle";
        mask["size"] = QJsonArray({512, 512});
        mask["data"] = QString("mock_rle_data_placeholder");

        response["type"] = "segmentation";
        response["mask"] = mask;
        response["image_width"] = 512;
        response["image_height"] = 512;
    }

    response["status"] = "success";
    response["model_id"] = "mock-model-v1";
    response["processing_time_ms"] = QRandomGenerator::global()->bounded(100, 500);

    qDebug() << "[RemoteApi] Generated mock response:" << QJsonDocument(response).toJson(QJsonDocument::Compact);

    if (onSuccess)
        onSuccess(response);
}