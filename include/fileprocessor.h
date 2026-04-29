#ifndef FILEPROCESSOR_H
#define FILEPROCESSOR_H

#include <QString>

class FileProcessor
{
public:
    static bool processFile(const QString& inputPath, const QString& outputPath, quint64 xorValue);
};

#endif // FILEPROCESSOR_H