#include "CoreController.h"

#include <QDebug>
#include <QImage>
#include <QPainter>
#include <QPen>

#include "io/FileService.h"
#include "io/DicomPlayer.h"
#include "net/RemoteApi.h"
#include "ai/InferenceClient.h"
#include "UserManager.h"

CoreController::CoreController()
    : m_fileService(std::make_unique<FileService>()),
      m_dicomPlayer(std::make_unique<DicomPlayer>()),
      m_userManager(std::make_unique<UserManager>()),
      m_remoteApi(std::make_unique<RemoteApi>()),
      m_inference(std::make_unique<InferenceClient>())
{
    // Connect InferenceClient to RemoteApi
    m_inference->setRemoteApi(m_remoteApi.get());

    // Connect inference result signals (will be forwarded to UI if needed)
    connect(m_inference.get(), &InferenceClient::inferenceResultBoxes,
            this, [](const QVector<QRect> &boxes, const QVector<QString> &labels, const QVector<double> &confidences) {
                qDebug() << "[CoreController] Inference completed: boxes count =" << boxes.size();
                for (int i = 0; i < boxes.size(); ++i)
                {
                    qDebug() << "  Box" << i << ":" << boxes[i] << "label:" << labels[i] << "confidence:" << confidences[i];
                }
            });

    connect(m_inference.get(), &InferenceClient::inferenceResultOverlay,
            this, [](const QImage &overlay) {
                qDebug() << "[CoreController] Inference completed: overlay size" << overlay.size();
            });

    connect(m_inference.get(), &InferenceClient::inferenceError,
            this, [](const QString &error) {
                qWarning() << "[CoreController] Inference error:" << error;
            });

    qDebug() << "CoreController initialized";
}

CoreController::~CoreController() = default;

void CoreController::openDicom(const QString &path)
{
    qDebug() << "[CoreController] openDicom called with path:" << path;
    m_fileService->open(path);
    m_dicomPlayer->loadSeries(path);
}

void CoreController::play()
{
    m_dicomPlayer->play();
}

void CoreController::pause()
{
    m_dicomPlayer->pause();
}

void CoreController::startTraining()
{
    m_remoteApi->startTraining("mock-dataset", "u-net");
}

void CoreController::runInference()
{
    // Get current frame from DicomPlayer
    QImage currentImage = m_dicomPlayer->currentFrame();
    
    // If no DICOM image loaded, create a test image for demonstration
    if (currentImage.isNull())
    {
        qDebug() << "[CoreController] No DICOM image loaded, creating test image for inference";
        // Create a 512x512 grayscale test image with some patterns
        currentImage = QImage(512, 512, QImage::Format_Grayscale8);
        currentImage.fill(128); // Gray background
        
        // Draw some test patterns to simulate medical image
        QPainter painter(&currentImage);
        painter.setPen(QPen(Qt::white, 2));
        // Draw some circles (simulating lesions/regions of interest)
        painter.drawEllipse(100, 100, 80, 80);
        painter.drawEllipse(300, 200, 60, 60);
        painter.drawEllipse(200, 350, 70, 70);
        painter.end();
        
        qDebug() << "[CoreController] Created test image" << currentImage.size();
    }

    qDebug() << "[CoreController] Running inference on image" << currentImage.size();
    m_inference->runInference(currentImage);
}

