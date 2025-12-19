#include "MainWindow.h"
// #include "ui_MainWindow.h" // 【修复1】删除此行

#include <QAction>
#include <QFileDialog>
#include <QMenuBar>
#include <QStatusBar>
#include <QToolBar>
#include <QDebug>
#include <QLabel>
#include <QVBoxLayout>
#include <QPixmap>
#include <QPainter>
#include <QPen>
#include <QFont>
#include <QFontMetrics>
#include <QColor>
#include <QEvent>
#include <QtGlobal> 

#include "core/CoreController.h"
#include "io/DicomPlayer.h"
#include "ai/InferenceClient.h"

// --- 静态辅助函数：计算引线连接点 ---
static QPointF getAnchorPoint(const QRectF& rect, const QPointF& externalPoint) {
    qreal x = qBound(rect.left(), externalPoint.x(), rect.right());
    qreal y = qBound(rect.top(), externalPoint.y(), rect.bottom());
    return QPointF(x, y);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      m_core(std::make_unique<CoreController>())
{
    // 【新增】初始化窗宽窗位参数
    m_brightness = 0;
    m_contrast = 1.0;

    buildUi();
    createMenusAndToolbars();
    connectSignals();
    retranslateUi();
    statusBar()->showMessage(m_currentLanguage == Language::Chinese
                                 ? QStringLiteral("就绪")
                                 : QStringLiteral("Ready"));
}

MainWindow::~MainWindow() = default;

void MainWindow::buildUi()
{
    QWidget *central = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(central);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(0);

    m_display = new QLabel(central);
    m_display->setObjectName(QStringLiteral("dicomDisplay"));
    m_display->setAlignment(Qt::AlignCenter);
    m_display->setMinimumSize(320, 240);
    m_display->setScaledContents(true); // 允许图片随窗口缩放

    layout->addWidget(m_display, 1);
    setCentralWidget(central);
}

void MainWindow::createMenusAndToolbars()
{
    // Menus
    m_fileMenu = menuBar()->addMenu(QString());
    m_playbackMenu = menuBar()->addMenu(QString());
    m_aiMenu = menuBar()->addMenu(QString());
    m_languageMenu = menuBar()->addMenu(QString());

    // Actions
    m_actionOpenDicom = new QAction(this);
    m_actionOpenDicom->setShortcut(QKeySequence::Open);
    connect(m_actionOpenDicom, &QAction::triggered, this, &MainWindow::onOpenDicom);
    m_fileMenu->addAction(m_actionOpenDicom);

    m_actionPlay = new QAction(this);
    connect(m_actionPlay, &QAction::triggered, this, &MainWindow::onPlay);
    m_playbackMenu->addAction(m_actionPlay);

    m_actionPause = new QAction(this);
    connect(m_actionPause, &QAction::triggered, this, &MainWindow::onPause);
    m_playbackMenu->addAction(m_actionPause);

    m_actionStartTraining = new QAction(this);
    connect(m_actionStartTraining, &QAction::triggered, this, &MainWindow::onStartTraining);
    m_aiMenu->addAction(m_actionStartTraining);

    m_actionRunInference = new QAction(this);
    connect(m_actionRunInference, &QAction::triggered, this, &MainWindow::onRunInference);
    m_aiMenu->addAction(m_actionRunInference);

    // Language
    m_actionEnglish = new QAction(this);
    m_actionEnglish->setCheckable(true);
    m_actionChinese = new QAction(this);
    m_actionChinese->setCheckable(true);

    connect(m_actionEnglish, &QAction::triggered, this, &MainWindow::setLanguageEnglish);
    connect(m_actionChinese, &QAction::triggered, this, &MainWindow::setLanguageChinese);

    m_languageMenu->addAction(m_actionEnglish);
    m_languageMenu->addAction(m_actionChinese);

    // Toolbar
    m_mainToolBar = addToolBar(QString());
    m_mainToolBar->setMovable(false);
    m_mainToolBar->setFloatable(false);
    m_mainToolBar->addAction(m_actionOpenDicom);
    m_mainToolBar->addAction(m_actionPlay);
    m_mainToolBar->addAction(m_actionPause);
    m_mainToolBar->addAction(m_actionStartTraining);
    m_mainToolBar->addAction(m_actionRunInference);
}

void MainWindow::connectSignals()
{
    if (auto player = m_core->dicomPlayer()) {
        connect(player, &DicomPlayer::frameReady, this, &MainWindow::updateDisplay);
    }

    if (auto inference = inferenceClient()) {
        connect(inference, &InferenceClient::inferenceResultBoxes,
                this, &MainWindow::onInferenceBoxes);
        connect(inference, &InferenceClient::inferenceResultOverlay,
                this, &MainWindow::onInferenceOverlay);
        connect(inference, &InferenceClient::inferenceError,
                this, &MainWindow::onInferenceError);
    }
}

InferenceClient* MainWindow::inferenceClient() const
{
    return m_core->inferenceClient();
}

void MainWindow::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::LanguageChange) {
        retranslateUi();
    }
    QMainWindow::changeEvent(event);
}

void MainWindow::setLanguageEnglish()
{
    m_currentLanguage = Language::English;
    m_actionEnglish->setChecked(true);
    m_actionChinese->setChecked(false);
    retranslateUi();
}

void MainWindow::setLanguageChinese()
{
    m_currentLanguage = Language::Chinese;
    m_actionEnglish->setChecked(false);
    m_actionChinese->setChecked(true);
    retranslateUi();
}

void MainWindow::retranslateUi()
{
    const bool isChinese = (m_currentLanguage == Language::Chinese);

    if (isChinese)
        setWindowTitle(QStringLiteral("智能医学影像可视化系统"));
    else
        setWindowTitle(QStringLiteral("Intelligent Medical Image Visualization System"));

    if (m_fileMenu) m_fileMenu->setTitle(isChinese ? QStringLiteral("文件(&F)") : QStringLiteral("&File"));
    if (m_playbackMenu) m_playbackMenu->setTitle(isChinese ? QStringLiteral("播放(&P)") : QStringLiteral("&Playback"));
    if (m_aiMenu) m_aiMenu->setTitle(isChinese ? QStringLiteral("智能分析(&A)") : QStringLiteral("&AI"));
    if (m_languageMenu) m_languageMenu->setTitle(isChinese ? QStringLiteral("语言(&L)") : QStringLiteral("Language"));

    if (m_actionOpenDicom) m_actionOpenDicom->setText(isChinese ? QStringLiteral("打开 DICOM 文件夹...") : QStringLiteral("Open DICOM Folder..."));
    if (m_actionPlay) m_actionPlay->setText(isChinese ? QStringLiteral("播放") : QStringLiteral("Play"));
    if (m_actionPause) m_actionPause->setText(isChinese ? QStringLiteral("暂停") : QStringLiteral("Pause"));
    if (m_actionStartTraining) m_actionStartTraining->setText(isChinese ? QStringLiteral("开始训练") : QStringLiteral("Start Training"));
    if (m_actionRunInference) m_actionRunInference->setText(isChinese ? QStringLiteral("运行推理") : QStringLiteral("Run Inference"));
    if (m_actionEnglish) m_actionEnglish->setText(isChinese ? QStringLiteral("英文") : QStringLiteral("English"));
    if (m_actionChinese) m_actionChinese->setText(isChinese ? QStringLiteral("简体中文") : QStringLiteral("Chinese (Simplified)"));
    if (m_mainToolBar) m_mainToolBar->setWindowTitle(isChinese ? QStringLiteral("主工具栏") : QStringLiteral("Main Toolbar"));
}

void MainWindow::onOpenDicom()
{
    // 【修复2】显式转换 Flags，解决编译错误
    QFileDialog::Options options = QFileDialog::Options(QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

    const QString dir = QFileDialog::getExistingDirectory(
        this,
        m_currentLanguage == Language::Chinese
            ? QStringLiteral("选择 DICOM 文件夹")
            : QStringLiteral("Select DICOM Folder"),
        QString(),
        options); 
        
    if (dir.isEmpty())
        return;
    openDicomFolder(dir);
}

void MainWindow::openDicomFolder(const QString &path)
{
    if (path.isEmpty()) return;
    qDebug() << "[MainWindow] openDicomFolder called with path:" << path;
    m_core->openDicom(path);

    const QString msg = (m_currentLanguage == Language::Chinese)
                            ? QStringLiteral("已打开 %1").arg(path)
                            : QStringLiteral("Opened %1").arg(path);
    statusBar()->showMessage(msg, 3000);
}

void MainWindow::onPlay()
{
    m_core->play();
    statusBar()->showMessage((m_currentLanguage == Language::Chinese) ? QStringLiteral("开始播放") : QStringLiteral("Playback started"), 2000);
}

void MainWindow::onPause()
{
    m_core->pause();
    statusBar()->showMessage((m_currentLanguage == Language::Chinese) ? QStringLiteral("播放已暂停") : QStringLiteral("Playback paused"), 2000);
}

void MainWindow::onStartTraining()
{
    m_core->startTraining();
    statusBar()->showMessage((m_currentLanguage == Language::Chinese) ? QStringLiteral("已发送训练请求") : QStringLiteral("Training request sent"), 2000);
}

void MainWindow::onRunInference()
{
    m_detectionBoxes.clear();
    m_detectionLabels.clear();
    m_detectionConfidences.clear();
    m_segmentationOverlay = QImage();
    
    renderDisplay();

    m_core->runInference();
    statusBar()->showMessage((m_currentLanguage == Language::Chinese) ? QStringLiteral("已发送推理请求") : QStringLiteral("Inference request sent"), 2000);
}

void MainWindow::updateDisplay(const QImage &img)
{
    if (!m_display || img.isNull()) return;
    m_baseImage = img;
    renderDisplay();
}

void MainWindow::onInferenceBoxes(const QVector<QRect> &boxes, const QVector<QString> &labels, const QVector<double> &confidences)
{
    qDebug() << "[MainWindow] Received detection boxes:" << boxes.size();
    m_detectionBoxes = boxes;
    m_detectionLabels = labels;
    m_detectionConfidences = confidences;
    renderDisplay();
    
    const QString msg = (m_currentLanguage == Language::Chinese)
                            ? QStringLiteral("推理完成：发现 %1 个目标").arg(boxes.size())
                            : QStringLiteral("Inference: %1 detections found").arg(boxes.size());
    statusBar()->showMessage(msg, 3000);
}

void MainWindow::onInferenceOverlay(const QImage &overlay)
{
    qDebug() << "[MainWindow] Received overlay size:" << overlay.size();
    m_segmentationOverlay = overlay;
    renderDisplay();
    statusBar()->showMessage((m_currentLanguage == Language::Chinese) ? QStringLiteral("推理完成：已应用分割结果") : QStringLiteral("Inference: Segmentation overlay applied"), 3000);
}

void MainWindow::onInferenceError(const QString &error)
{
    qWarning() << "[MainWindow] Inference error:" << error;
    statusBar()->showMessage((m_currentLanguage == Language::Chinese) ? QStringLiteral("推理错误：%1").arg(error) : QStringLiteral("Inference error: %1").arg(error), 5000);
}

// ================= 鼠标交互逻辑 (调窗) =================

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    // 按下左键开始调窗
    if (event->button() == Qt::LeftButton) {
        m_isMousePressed = true;
        m_lastMousePos = event->pos(); 
        setCursor(Qt::SizeAllCursor);  // 变成十字光标
    }
    QMainWindow::mousePressEvent(event);
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if (m_isMousePressed) {
        QPoint delta = event->pos() - m_lastMousePos;
        m_lastMousePos = event->pos();

        // 灵敏度
        double sensitivity = 0.01; 
        
        // 左右拖动调整对比度 (Contrast)
        m_contrast += delta.x() * sensitivity;
        
        // 上下拖动调整亮度 (Brightness)
        m_brightness -= delta.y(); 

        // 限制范围
        if (m_contrast < 0.1) m_contrast = 0.1;
        if (m_contrast > 5.0) m_contrast = 5.0;
        if (m_brightness < -150) m_brightness = -150;
        if (m_brightness > 150) m_brightness = 150;

        renderDisplay(); // 立即刷新
    }
    QMainWindow::mouseMoveEvent(event);
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_isMousePressed = false;
        setCursor(Qt::ArrowCursor); 
    }
    QMainWindow::mouseReleaseEvent(event);
}

// ================= 图像处理 (应用亮度和对比度) =================

QImage MainWindow::applyWindowLevel(const QImage &origin)
{
    if (origin.isNull()) return QImage();

    // 如果参数是默认值，直接返回原图，节省性能
    if (qAbs(m_contrast - 1.0) < 0.001 && qAbs(m_brightness) < 0.001) {
        return origin;
    }

    QImage out = origin;
    
    // 确保格式正确
    if (out.format() != QImage::Format_RGB32 && out.format() != QImage::Format_ARGB32) {
        out = out.convertToFormat(QImage::Format_RGB32);
    }

    // 预计算查找表 (LUT) 性能优化
    quint8 lut[256];
    for (int i = 0; i < 256; ++i) {
        // 公式：New = (Old - 128) * Contrast + 128 + Brightness
        double val = (i - 128.0) * m_contrast + 128.0 + m_brightness;
        
        if (val < 0) val = 0;
        if (val > 255) val = 255;
        lut[i] = static_cast<quint8>(val);
    }

    // 像素处理
    int height = out.height();
    int width = out.width();
    
    for (int y = 0; y < height; ++y) {
        QRgb *line = reinterpret_cast<QRgb*>(out.scanLine(y));
        for (int x = 0; x < width; ++x) {
            int r = qRed(line[x]);
            int g = qGreen(line[x]);
            int b = qBlue(line[x]);
            line[x] = qRgb(lut[r], lut[g], lut[b]);
        }
    }

    return out;
}

// ================= 核心渲染函数 =================

void MainWindow::renderDisplay()
{
    if (!m_display || m_baseImage.isNull()) return;

    // 【关键修改】使用处理过的图像（应用了窗宽窗位）作为底图
    QImage displayImage = applyWindowLevel(m_baseImage);

    if (displayImage.format() != QImage::Format_RGB32 && displayImage.format() != QImage::Format_ARGB32) {
        displayImage = displayImage.convertToFormat(QImage::Format_RGB32);
    }

    QPainter painter(&displayImage);
    painter.setRenderHint(QPainter::Antialiasing);

    // 绘制 Segmentation Overlay
    if (!m_segmentationOverlay.isNull()) {
        QImage overlay = m_segmentationOverlay.scaled(displayImage.size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        painter.setOpacity(0.5); 
        painter.drawImage(0, 0, overlay);
        painter.setOpacity(1.0); 
    }

    // 绘制 Detection Boxes & Labels
    if (!m_detectionBoxes.isEmpty()) {
        QPen penBox(Qt::red, 2);
        QPen penLeader(Qt::yellow, 1);
        
        int imgH = displayImage.height();
        int fontSize = qMax(10, int(imgH * 0.025)); 
        
        QFont font("Arial");
        font.setPixelSize(fontSize);
        font.setBold(true);
        painter.setFont(font);
        QFontMetrics fm(font);

        QPointF imgCenter(displayImage.width() / 2.0, displayImage.height() / 2.0);

        for (int i = 0; i < m_detectionBoxes.size(); ++i) {
            QRect targetRectInt = m_detectionBoxes[i];
            QRectF targetRect(targetRectInt);

            QString rawLabel = i < m_detectionLabels.size() ? m_detectionLabels[i] : "Unknown";
            double confidence = i < m_detectionConfidences.size() ? m_detectionConfidences[i] : 0.0;

            QString displayLabel = rawLabel;
            if (rawLabel.contains("Density", Qt::CaseInsensitive)) displayLabel = "ROI"; 
            else if (rawLabel.contains("Nodule", Qt::CaseInsensitive)) displayLabel = "Nodule";
            else if (rawLabel.length() > 6) displayLabel = rawLabel.left(6);

            QString labelText = QString("%1 %2%").arg(displayLabel).arg(int(confidence * 100));

            int padding = 2;
            QRect textRect = fm.boundingRect(labelText);
            textRect.adjust(-padding, -padding, padding, padding);

            double offsetX = displayImage.width() * 0.15;
            double offsetY = displayImage.height() * 0.15;
            bool isLeft = targetRect.center().x() < imgCenter.x();
            bool isTop = targetRect.center().y() < imgCenter.y();
            
            QPointF labelPos = targetRect.center();
            labelPos.rx() += isLeft ? -offsetX : offsetX;
            labelPos.ry() += isTop ? -offsetY : offsetY;

            labelPos.rx() -= textRect.width() / 2.0;
            labelPos.ry() -= textRect.height() / 2.0;

            labelPos.setX(qBound(0.0, labelPos.x(), (double)displayImage.width() - textRect.width()));
            labelPos.setY(qBound(0.0, labelPos.y(), (double)displayImage.height() - textRect.height()));

            QRectF finalLabelRect(labelPos, textRect.size());

            // 绘制框
            painter.setPen(penBox);
            painter.setBrush(Qt::NoBrush);
            painter.drawRect(targetRect);

            // 绘制引线
            painter.setPen(penLeader);
            QPointF startPt = getAnchorPoint(targetRect, finalLabelRect.center());
            QPointF endPt = getAnchorPoint(finalLabelRect, startPt);
            painter.drawLine(startPt, endPt);
            
            painter.setBrush(Qt::yellow);
            painter.drawEllipse(startPt, 2, 2);

            // 绘制文字
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(0, 0, 0, 180));
            painter.drawRoundedRect(finalLabelRect, 2, 2);

            painter.setPen(Qt::white);
            painter.drawText(finalLabelRect, Qt::AlignCenter, labelText);
        }
    }

    painter.end();
    m_display->setPixmap(QPixmap::fromImage(displayImage));
}