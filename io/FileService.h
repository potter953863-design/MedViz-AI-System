#pragma once

#include <QString>

class FileService
{
public:
    FileService() = default;
    ~FileService() = default;

    void open(const QString &path);
};

