#include "CommandRunner.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>

CommandRunner::CommandRunner(QObject *parent) : QObject(parent) {
    process = new QProcess(this);

    connect(process, &QProcess::started, this, &CommandRunner::started);

    connect(process, &QProcess::readyReadStandardOutput, this, [this]() {
        QString out = QString::fromLocal8Bit(process->readAllStandardOutput()).trimmed();
        if (!out.isEmpty()) {
            emit outputReceived(out, "#e0e0e0");
        }
    });

    connect(process, &QProcess::readyReadStandardError, this, [this]() {
        QString err = QString::fromLocal8Bit(process->readAllStandardError()).trimmed();
        if (!err.isEmpty()) {
            emit outputReceived(err, "#ffb74d");
        }
    });

    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this](int exitCode, QProcess::ExitStatus status) {
        bool crashed = (status != QProcess::NormalExit);
        if (!crashed) {
            emit outputReceived(QString("--- Command finished (exit code: %1) ---\n").arg(exitCode), "#81c784");
        } else {
            emit outputReceived("--- Command terminated ---\n", "#ff5252");
        }
        emit finished(exitCode, crashed);
    });

    connect(process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError) {
        emit outputReceived(QString("[Error] Failed to run command: %1\n").arg(process->errorString()), "#ff5252");
        emit finished(-1, true);
    });
}

CommandRunner::~CommandRunner() {
    stop();
}

bool CommandRunner::isRunning() const {
    return process->state() != QProcess::NotRunning;
}

QString CommandRunner::resolveToolPath(const QString &toolName) const {
    QString exeName = toolName.endsWith(".exe") ? toolName : toolName + ".exe";
    QString appDir = QCoreApplication::applicationDirPath();

    // 1. Проверяем папку platform-tools рядом с .exe
    QString bundledPath = QDir(appDir).filePath("platform-tools/" + exeName);
    if (QFile::exists(bundledPath)) {
        return bundledPath;
    }

    // 2. Проверяем прямо рядом с .exe
    QString localPath = QDir(appDir).filePath(exeName);
    if (QFile::exists(localPath)) {
        return localPath;
    }

    // 3. Иначе надеемся, что прописано в системном PATH
    return exeName;
}

void CommandRunner::runTool(const QString &toolName, const QStringList &args) {
    if (isRunning()) return;

    QString fullPath = resolveToolPath(toolName);
    emit outputReceived(QString("> %1 %2").arg(toolName, args.join(" ")), "#64b5f6");
    process->start(fullPath, args);
}

void CommandRunner::runSystem(const QString &program, const QStringList &args) {
    if (isRunning()) return;

    emit outputReceived(QString("> %1 %2").arg(program, args.join(" ")), "#64b5f6");
    process->start(program, args);
}

void CommandRunner::stop() {
    if (isRunning()) {
        emit outputReceived("[!] Stopping process...", "#ff5252");
        process->terminate();
        if (!process->waitForFinished(1500)) {
            process->kill();
        }
    }
}
