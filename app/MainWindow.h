#pragma once

#include <QMainWindow>
#include <QImage>
#include <QVector>
#include <QRect>
#include <memory>
#include <QMouseEvent> // 【新增】必须引入这个处理鼠标

class CoreController;
class QLabel;
class InferenceClient;
class QAction;
class QMenu;
class QToolBar;
class QEvent;

enum class Language
{
    English,
    Chinese
};

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    void openDicomFolder(const QString &path);

protected:
    void changeEvent(QEvent *event) override;

    // 【新增】重写鼠标事件，用于窗宽窗位调节
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void onOpenDicom();
    void onPlay();
    void onPause();
    void onStartTraining();
    void onRunInference();
    void updateDisplay(const QImage &img);

    void onInferenceBoxes(const QVector<QRect> &boxes, const QVector<QString> &labels, const QVector<double> &confidences);
    void onInferenceOverlay(const QImage &overlay);
    void onInferenceError(const QString &error);

    void setLanguageEnglish();
    void setLanguageChinese();

private:
    void buildUi();
    void createMenusAndToolbars();
    void connectSignals();
    void renderDisplay(); 
    void retranslateUi(); 
    
    // 【新增】图像处理辅助函数
    QImage applyWindowLevel(const QImage &origin);

    InferenceClient* inferenceClient() const;

    std::unique_ptr<CoreController> m_core;

    QLabel *m_display{nullptr};

    QMenu *m_fileMenu{nullptr};
    QMenu *m_playbackMenu{nullptr};
    QMenu *m_aiMenu{nullptr};
    QMenu *m_languageMenu{nullptr};

    QToolBar *m_mainToolBar{nullptr};

    QAction *m_actionOpenDicom{nullptr};
    QAction *m_actionPlay{nullptr};
    QAction *m_actionPause{nullptr};
    QAction *m_actionStartTraining{nullptr};
    QAction *m_actionRunInference{nullptr};
    QAction *m_actionEnglish{nullptr};
    QAction *m_actionChinese{nullptr};

    Language m_currentLanguage{Language::English};

    QImage m_baseImage;           
    QImage m_segmentationOverlay;    
    QVector<QRect> m_detectionBoxes; 
    QVector<QString> m_detectionLabels;   
    QVector<double> m_detectionConfidences;

    // 【新增】窗宽窗位调节变量
    bool m_isMousePressed = false;   
    QPoint m_lastMousePos;           
    double m_brightness = 0;         // 亮度 (模拟窗位 Level)
    double m_contrast = 1.0;         // 对比度 (模拟窗宽 Width)
};