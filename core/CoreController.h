#pragma once

#include <memory>
#include <QString>
#include <QObject>
#include <QVector>
#include <QRect>

class FileService;
class DicomPlayer;
class UserManager;
class RemoteApi;
class InferenceClient;

class CoreController : public QObject
{
    Q_OBJECT
public:
    CoreController();
    ~CoreController();

    void openDicom(const QString &path);
    void play();
    void pause();

    void startTraining();
    void runInference();

    // expose player for UI signal/slot wiring
    class DicomPlayer *dicomPlayer() const { return m_dicomPlayer.get(); }
    
    // expose inference client for UI signal/slot wiring
    class InferenceClient *inferenceClient() const { return m_inference.get(); }

private:
    std::unique_ptr<FileService> m_fileService;
    std::unique_ptr<DicomPlayer> m_dicomPlayer;
    std::unique_ptr<UserManager> m_userManager;
    std::unique_ptr<RemoteApi> m_remoteApi;
    std::unique_ptr<InferenceClient> m_inference;
};

