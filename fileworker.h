#ifndef FILEWORKER_H
#define FILEWORKER_H

#include <QObject>
#include "settings.h"

class FileWorker : public QObject
{
    Q_OBJECT

public:
    explicit FileWorker(const Settings& settings);

signals:
    void log(QString message);
    void finished();

public slots:
    void process();

private:
    Settings m_settings;
};

#endif // FILEWORKER_H