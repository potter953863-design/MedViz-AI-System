#pragma once

#include <QImage>
#include <QString>
#include <vector>

class DicomReader
{
public:
    bool loadSeries(const QString &folderPath, std::vector<QImage> &outFrames);
};

