#ifndef COMMANDRUNNER_H
#define COMMANDRUNNER_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QStringList>

class CommandRunner : public QObject {
    Q_OBJECT

public:
    explicit CommandRunner(QObject *parent = nullptr);
    ~CommandRunner();

    bool isRunning() const;
    void runTool(const QString &toolName, const QStringList &args); // adb или fastboot
    void runSystem(const QString &program, const QStringList &args); // winget, cmd и т.д.
    void stop();

signals:
    void started();
    void outputReceived(const QString &text, const QString &color);
    void finished(int exitCode, bool crashed);

private:
    QProcess *process;
    QString resolveToolPath(const QString &toolName) const;
};

#endif // COMMANDRUNNER_H
