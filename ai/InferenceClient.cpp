#include "InferenceClient.h"
#include "net/RemoteApi.h"

#include <QDebug>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QBuffer>
// 【注意】这里绝对不能包含 QPainter 头文件，如果你的文件里还有，说明没覆盖干净

InferenceClient::InferenceClient(QObject *parent)
    : QObject(parent)
{
    qDebug() << "[InferenceClient] Initialized";
}

void InferenceClient::run(const QString &modelId, const QString &dicomPath)
{
    // Legacy interface
}

void InferenceClient::runInference(const QImage &image)
{
    if (!m_remoteApi) {
        emit inferenceError("RemoteApi not initialized");
        return;
    }

    // 1. 转 Base64
    QByteArray base64Image = imageToBase64(image);

    // 2. 组装 JSON
    QJsonObject requestJson;
    requestJson["image"] = QString::fromLatin1(base64Image);
    requestJson["image_format"] = "png";
    requestJson["model_id"] = "paddle-picodet-seg";

    QJsonDocument doc(requestJson);
    QByteArray jsonData = doc.toJson(QJsonDocument::Compact);

    // 3. 发送请求
    m_remoteApi->sendInferenceRequest(
        jsonData,
        [this](const QJsonObject &response) {
            QString status = response["status"].toString();
            if (status != "success") {
                emit inferenceError(response["message"].toString());
                return;
            }

            // 4. 解析结果
            
            // A. 解析红框 (Boxes)
            if (response.contains("boxes")) {
                QVector<QRect> boxes;
                QVector<QString> labels;
                QVector<double> confidences;

                QJsonArray boxesArray = response["boxes"].toArray();
                for (const QJsonValue &val : boxesArray) {
                    QJsonObject box = val.toObject();
                    boxes.append(QRect(box["x"].toInt(), box["y"].toInt(), box["w"].toInt(), box["h"].toInt()));
                    labels.append(box["class"].toString());
                    confidences.append(box["confidence"].toDouble());
                }
                
                if (!boxes.isEmpty()) {
                    emit inferenceResultBoxes(boxes, labels, confidences);
                }
            }

            // B. 解析红色填充图 (Overlay) - 关键点！
            if (response.contains("overlay")) {
                QString base64Str = response["overlay"].toString();
                if (!base64Str.isEmpty()) {
                    QByteArray imgData = QByteArray::fromBase64(base64Str.toUtf8());
                    QImage overlay;
                    // 直接加载图片数据，不需要 QPainter 画
                    if (overlay.loadFromData(imgData)) {
                        qDebug() << "[InferenceClient] Decoded overlay size:" << overlay.size();
                        emit inferenceResultOverlay(overlay);
                    } else {
                        qWarning() << "[InferenceClient] Failed to decode overlay image";
                    }
                }
            }
        },
        [this](const QString &error) {
            emit inferenceError(error);
        });
}

QByteArray InferenceClient::imageToBase64(const QImage &image)
{
    QByteArray byteArray;
    QBuffer buffer(&byteArray);
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer, "PNG");
    return byteArray.toBase64();
}

// 辅助函数：只解析框 (如果有需要的话)
QVector<QRect> InferenceClient::parseDetectionBoxes(const QJsonObject &response)
{
    QVector<QRect> boxes;
    if (response.contains("boxes")) {
        QJsonArray boxesArray = response["boxes"].toArray();
        for (const QJsonValue &val : boxesArray) {
            QJsonObject box = val.toObject();
            boxes.append(QRect(box["x"].toInt(), box["y"].toInt(), box["w"].toInt(), box["h"].toInt()));
        }
    }
    return boxes;
}