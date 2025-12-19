#include "DicomReader.h"

#include <QDir>
#include <QFileInfo>
#include <QImage>
#include <QDebug>
#include <QPainter>
#include <QPen>
#include <QFont>
#include <algorithm>

#ifdef MEDVIZ_HAS_DCMTK
// 引入 DCMTK 核心头文件
#include <dcmtk/config/osconfig.h>
#include <dcmtk/dcmdata/dctk.h>
#include <dcmtk/dcmdata/dcfilefo.h> // DcmFileFormat
#include <dcmtk/dcmimgle/dcmimage.h> // DicomImage
#endif

namespace
{
    // 用于排序和存储的辅助结构
    struct FrameItem
    {
        int instance{0};
        double slice{0.0};
        QImage image;
    };
} // namespace

bool DicomReader::loadSeries(const QString &folderPath, std::vector<QImage> &outFrames)
{
    qDebug() << "[DicomReader] loadSeries called with path:" << folderPath;

#ifndef MEDVIZ_HAS_DCMTK
    // ==========================================
    // 没有启用 DCMTK 时的回退逻辑 (显示错误图片)
    // ==========================================
    qWarning() << "========================================";
    qWarning() << "[DicomReader] ERROR: DCMTK not available!";
    qWarning() << "========================================";
    
    QImage placeholder(512, 512, QImage::Format_RGB32);
    placeholder.fill(Qt::darkGray);
    QPainter painter(&placeholder);
    painter.setPen(QPen(Qt::white, 3));
    painter.setFont(QFont("Arial", 24, QFont::Bold));
    painter.drawText(placeholder.rect(), Qt::AlignCenter, 
                     "DCMTK Not Available\nPlease install DCMTK");
    painter.end();
    outFrames.clear();
    outFrames.push_back(placeholder);
    return false;

#else
    // ==========================================
    // 启用 DCMTK 时的真实加载逻辑
    // ==========================================
    qDebug() << "[DicomReader] DCMTK is available, proceeding to load DICOM files";
    outFrames.clear();
    
    QDir dir(folderPath);
    if (!dir.exists()) {
        qWarning() << "[DicomReader] Directory does not exist:" << folderPath;
        return false;
    }

    // 1. 读取目录下所有文件 (移除后缀过滤器，支持无后缀文件)
    const auto files = dir.entryInfoList(QDir::Files | QDir::NoSymLinks, QDir::Name);
    
    if (files.isEmpty()) {
        qWarning() << "[DicomReader] No files found in:" << folderPath;
        return false;
    }
    
    qDebug() << "[DicomReader] Found" << files.size() << "candidate files in directory";

    std::vector<FrameItem> items;
    items.reserve(files.size());

    int successCount = 0;

    for (const QFileInfo &info : files)
    {
        const auto path = info.absoluteFilePath();
        
        // 2. 尝试加载文件
        DcmFileFormat file;
        OFCondition loadResult = file.loadFile(path.toStdString().c_str());
        
        // 如果加载失败，说明不是 DICOM 文件，静默跳过
        if (loadResult.bad()) {
            continue;
        }

        DcmDataset *dataset = file.getDataset();

        Sint32 instanceNumber = 0;
        if (dataset->findAndGetSint32(DCM_InstanceNumber, instanceNumber).bad())
            instanceNumber = 0;

        double sliceLocation = 0.0;
        dataset->findAndGetFloat64(DCM_SliceLocation, sliceLocation);

        // 3. 创建 DicomImage 对象
        std::unique_ptr<DicomImage> dcmImage(new DicomImage(path.toStdString().c_str()));
        if (dcmImage->getStatus() != EIS_Normal) {
            qWarning() << "DicomImage cannot process" << info.fileName();
            continue;
        }

        const auto width = static_cast<int>(dcmImage->getWidth());
        const auto height = static_cast<int>(dcmImage->getHeight());

        // ---------------------------------------------------------
        // 【关键修改】: 强制应用软组织窗 (Soft Tissue Window)
        // ---------------------------------------------------------
        // 解决“灰蒙蒙”的问题，使图像对比度更适合人眼观察
        // Window Center (窗位) = 50
        // Window Width  (窗宽) = 400
        dcmImage->setWindow(50, 400); 
        // ---------------------------------------------------------

        // 4. 获取渲染数据 (8位灰度)
        const Uint8 *pixelData = static_cast<const Uint8 *>(dcmImage->getOutputData(8, 0, 1));
        if (!pixelData) continue;

        QImage img(width, height, QImage::Format_Grayscale8);
        const size_t bytes = static_cast<size_t>(width) * static_cast<size_t>(height);
        
        if (img.sizeInBytes() >= bytes) {
             std::copy(pixelData, pixelData + bytes, img.bits());
        } else {
             continue;
        }

        FrameItem item;
        item.instance = static_cast<int>(instanceNumber);
        item.slice = sliceLocation;
        item.image = img;
        items.push_back(std::move(item));
        successCount++;
    }

    if (items.empty()) {
        qWarning() << "[DicomReader] Found files but none were valid DICOM images.";
        return false;
    }

    // 5. 排序
    std::sort(items.begin(), items.end(), [](const FrameItem &a, const FrameItem &b) {
        if (a.instance != b.instance) return a.instance < b.instance;
        return a.slice < b.slice;
    });

    outFrames.reserve(items.size());
    for (auto &item : items)
        outFrames.emplace_back(std::move(item.image));

    qDebug() << "[DicomReader] Successfully loaded" << outFrames.size() << "DICOM frames";
    return true;
#endif
}