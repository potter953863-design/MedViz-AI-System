#include "FileService.h"
#include <QDebug>

void FileService::open(const QString &path)
{
    qDebug() << "FileService open:" << path;
}

