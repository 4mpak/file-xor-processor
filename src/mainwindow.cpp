#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "settings.h"
#include <QMessageBox>
#include <QFileInfo>
#include <QDir>
#include <QFileInfoList>
#include "fileworker.h"
#include <QThread>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    timer = new QTimer(this);
    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::onStartClicked);
    connect(ui->stopButton, &QPushButton::clicked, this, &MainWindow::onStopClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

Settings MainWindow::getSettings()
{
    Settings s;

    s.inputMask = ui->maskEdit->text();
    s.deleteInputFiles = ui->deleteCheck->isChecked();
    s.outputPath = ui->outputPathEdit->text();
    s.overwrite = ui->overwriteCheck->isChecked();
    s.useTimer = ui->timerCheck->isChecked();
    s.intervalMs = ui->intervalSpin->value();

    bool ok;
    s.xorValue = ui->xorEdit->text().toULongLong(&ok, 16);

    if (!ok) {
        QMessageBox::warning(this, "Ошибка", "Неверное XOR значение");
    }

    return s;
}

void MainWindow::onStartClicked()
{
    Settings s = getSettings();

    if (s.useTimer) {
        ui->logEdit->append("Timer mode ON");

        connect(timer, &QTimer::timeout, this, [this, s]() {
            workerThread = new QThread();
            FileWorker* worker = new FileWorker(s);
            worker->moveToThread(workerThread);

            connect(workerThread, &QThread::started, worker, &FileWorker::process);
            connect(worker, &FileWorker::log, ui->logEdit, &QTextEdit::append);
            connect(worker, &FileWorker::finished, workerThread, &QThread::quit);
            connect(worker, &FileWorker::finished, worker, &FileWorker::deleteLater);
            connect(workerThread, &QThread::finished, workerThread, &QThread::deleteLater);

            workerThread->start();
        });

        timer->stop();
        timer->start(s.intervalMs);
    }
    else {
        ui->logEdit->append("Single run");

        workerThread = new QThread();
        FileWorker* worker = new FileWorker(s);
        worker->moveToThread(workerThread);

        connect(workerThread, &QThread::started, worker, &FileWorker::process);
        connect(worker, &FileWorker::log, ui->logEdit, &QTextEdit::append);
        connect(worker, &FileWorker::finished, workerThread, &QThread::quit);
        connect(worker, &FileWorker::finished, worker, &FileWorker::deleteLater);
        connect(workerThread, &QThread::finished, workerThread, &QThread::deleteLater);

        workerThread->start();
    }
}

void MainWindow::onStopClicked()
{
    if (timer) {
        timer->stop();
        ui->logEdit->append("Timer stopped");
    }
    if (workerThread && workerThread->isRunning()) {
        workerThread->quit();
        workerThread->wait();
        ui->logEdit->append("Processing stopped");
    }
}
