#ifndef SETTINGS_H
#define SETTINGS_H

#include <QString>

struct Settings {
    QString inputMask;
    bool deleteInputFiles;
    QString outputPath;
    bool overwrite;

    bool useTimer;
    int intervalMs;

    quint64 xorValue;
};

#endif // SETTINGS_H