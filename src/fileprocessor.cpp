#include "fileprocessor.h"
#include <QFile>

bool FileProcessor::processFile(const QString& inputPath,
                                const QString& outputPath,
                                quint64 xorValue)
{
    QFile inFile(inputPath);
    QFile outFile(outputPath);

    if (!inFile.open(QIODevice::ReadOnly)){
        return false;
    }

    if (!outFile.open(QIODevice::WriteOnly)){
        return false;
    }

    const int bufferSize = 4096;
    char buffer[bufferSize];

    while (!inFile.atEnd()) {
        qint64 bytesRead = inFile.read(buffer, bufferSize);

        for (qint64 i = 0; i < bytesRead; i++) {
            buffer[i] ^= ((char*)&xorValue)[i % 8];
        }
        outFile.write(buffer, bytesRead);
    }
    inFile.close();
    outFile.close();

    return true;
}