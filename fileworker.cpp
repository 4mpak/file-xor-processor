#include "fileworker.h"
#include "fileprocessor.h"
#include <QDir>
#include <QFileInfoList>

FileWorker::FileWorker(const Settings& settings)
    : m_settings(settings)
{}

void FileWorker::process()
{
    QDir dir(m_settings.outputPath);
    QStringList filters;
    filters << m_settings.inputMask;

    QFileInfoList files = dir.entryInfoList(filters, QDir::Files);
    int total = files.size();
    int current = 0;

    for (const QFileInfo& file : files) {

        if (file.fileName().contains("_out")){
            continue;
        }

        QString inputPath = file.absoluteFilePath();
        QString baseName = file.completeBaseName();
        QString extension = file.suffix();
        QString outputFileName = baseName + "_out." + extension;
        QString outputPath = dir.filePath(outputFileName);

        if (!m_settings.overwrite) {
            int counter = 1;
            while (QFile::exists(outputPath)) {
                outputFileName = baseName + "_out_" + QString::number(counter) + "." + extension;
                outputPath = dir.filePath(outputFileName);
                counter++;
            }
        }
        bool result = FileProcessor::processFile(inputPath, outputPath, m_settings.xorValue);

        if (result){
            emit log("Processed: " + file.fileName());
        }
        else{
            emit log("Error: " + file.fileName());
        }

        if (result && m_settings.deleteInputFiles) {
            QFile::remove(inputPath);
        }
        current++;
    }

    emit finished();
}