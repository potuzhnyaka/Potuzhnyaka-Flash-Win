#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QTabWidget>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QLabel>
#include <QDir>
#include <QColor>
#include <windows.h>
#include <shellapi.h>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    runner = new CommandRunner(this);
    setupUi();

    connect(runner, &CommandRunner::started, this, [this]() {
        btnStop->setEnabled(true);
    });

    connect(runner, &CommandRunner::outputReceived, this, &MainWindow::logMessage);

    connect(runner, &CommandRunner::finished, this, [this](int, bool) {
        btnStop->setEnabled(false);
    });
}

void MainWindow::setupUi() {
    setWindowTitle("Potuzhnyaka Flash v0.1.0 — Windows Edition");
    resize(760, 540);

    QWidget *central = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    QTabWidget *tabs = new QTabWidget(this);

    // ================= TAB 1: ADB & WINDOWS =================
    QWidget *adbTab = new QWidget();
    QVBoxLayout *adbLayout = new QVBoxLayout(adbTab);

    QGroupBox *sysGroup = new QGroupBox("Windows Environment & Drivers");
    QHBoxLayout *sysLayout = new QHBoxLayout(sysGroup);

    QPushButton *btnInstallTools = new QPushButton("Install Platform-Tools (winget)");
    QPushButton *btnInstallDriver = new QPushButton("Install USB Driver (.inf)");
    QPushButton *btnDevMgr = new QPushButton("Device Manager");
    sysLayout->addWidget(btnInstallTools);
    sysLayout->addWidget(btnInstallDriver);
    sysLayout->addWidget(btnDevMgr);

    QGroupBox *adbGroup = new QGroupBox("ADB Actions");
    QGridLayout *adbGrid = new QGridLayout(adbGroup);

    QPushButton *btnAdbCheck = new QPushButton("Check ADB Devices");
    QPushButton *btnRebootBootloader = new QPushButton("Reboot to Bootloader");
    QPushButton *btnRebootRecovery = new QPushButton("Reboot to Recovery");
    QPushButton *btnSideload = new QPushButton("ADB Sideload (.zip)");

    adbGrid->addWidget(btnAdbCheck, 0, 0);
    adbGrid->addWidget(btnRebootBootloader, 0, 1);
    adbGrid->addWidget(btnRebootRecovery, 1, 0);
    adbGrid->addWidget(btnSideload, 1, 1);

    adbLayout->addWidget(sysGroup);
    adbLayout->addWidget(adbGroup);
    adbLayout->addStretch();

    // ================= TAB 2: FASTBOOT =================
    QWidget *fbTab = new QWidget();
    QVBoxLayout *fbLayout = new QVBoxLayout(fbTab);

    // Info & Navigation
    QGroupBox *fbInfoGroup = new QGroupBox("Device State & Navigation");
    QHBoxLayout *fbInfoLayout = new QHBoxLayout(fbInfoGroup);
    QPushButton *btnFbDevices = new QPushButton("Check Fastboot Devices");
    QPushButton *btnFbInfo = new QPushButton("Get Device Info (getvar all)");
    QPushButton *btnFbReboot = new QPushButton("Reboot System");
    fbInfoLayout->addWidget(btnFbDevices);
    fbInfoLayout->addWidget(btnFbInfo);
    fbInfoLayout->addWidget(btnFbReboot);

    // Partition Flashing
    QGroupBox *flashGroup = new QGroupBox("Flash Partition Images (.img)");
    QGridLayout *flashGrid = new QGridLayout(flashGroup);
    QPushButton *btnFlashBoot = new QPushButton("Flash Boot");
    QPushButton *btnFlashInitBoot = new QPushButton("Flash Init_Boot");
    QPushButton *btnFlashRecovery = new QPushButton("Flash Recovery");
    QPushButton *btnFlashSuper = new QPushButton("Flash Super");
    QPushButton *btnFlashVerity = new QPushButton("Flash VBMeta (Disable Verity)");

    flashGrid->addWidget(btnFlashBoot, 0, 0);
    flashGrid->addWidget(btnFlashInitBoot, 0, 1);
    flashGrid->addWidget(btnFlashRecovery, 0, 2);
    flashGrid->addWidget(btnFlashSuper, 1, 0);
    flashGrid->addWidget(btnFlashVerity, 1, 1, 1, 2);

    // Bootloader Control
    QGroupBox *blGroup = new QGroupBox("Bootloader Control (WARNING: Wipes all user data!)");
    QHBoxLayout *blLayout = new QHBoxLayout(blGroup);
    QPushButton *btnUnlock = new QPushButton("Unlock Bootloader");
    QPushButton *btnLock = new QPushButton("Lock Bootloader");
    btnUnlock->setStyleSheet("color: #ff5252; font-weight: bold;");
    btnLock->setStyleSheet("color: #ff5252; font-weight: bold;");
    blLayout->addWidget(btnUnlock);
    blLayout->addWidget(btnLock);

    fbLayout->addWidget(fbInfoGroup);
    fbLayout->addWidget(flashGroup);
    fbLayout->addWidget(blGroup);
    fbLayout->addStretch();

    tabs->addTab(adbTab, "ADB & Windows");
    tabs->addTab(fbTab, "Fastboot");

    // ================= OUTPUT LOG =================
    QLabel *logLabel = new QLabel("Console Output:");
    logOutput = new QTextEdit(this);
    logOutput->setReadOnly(true);
    logOutput->setStyleSheet("background-color: #1e1e1e; color: #e0e0e0; font-family: Consolas, monospace;");

    QHBoxLayout *bottomLayout = new QHBoxLayout();
    QPushButton *btnClearLog = new QPushButton("Clear Log");
    btnStop = new QPushButton("Stop Current Command");
    btnStop->setEnabled(false);
    btnStop->setStyleSheet("QPushButton:enabled { background-color: #c62828; color: white; font-weight: bold; }");

    bottomLayout->addWidget(btnClearLog);
    bottomLayout->addStretch();
    bottomLayout->addWidget(btnStop);

    mainLayout->addWidget(tabs);
    mainLayout->addWidget(logLabel);
    mainLayout->addWidget(logOutput);
    mainLayout->addLayout(bottomLayout);
    setCentralWidget(central);

    // ================= BUTTON CONNECTIONS =================
    // Windows Setup
    connect(btnInstallTools, &QPushButton::clicked, this, [this]() {
        if (runner->isRunning()) {
            QMessageBox::information(this, "Busy", "Another command is currently running.");
            return;
        }
        runner->runSystem("winget", {"install", "--id", "Google.PlatformTools", "-e", "--accept-source-agreements", "--accept-package-agreements"});
    });

    connect(btnInstallDriver, &QPushButton::clicked, this, [this]() {
        QString infFile = QFileDialog::getOpenFileName(this, "Select Android USB Driver (.inf)", "", "Driver INF Files (*.inf)");
        if (infFile.isEmpty()) return;

        QString nativePath = QDir::toNativeSeparators(infFile);
        QString params = QString("/add-driver \"%1\" /install").arg(nativePath);
        logMessage(QString("> pnputil %1 (Admin UAC)").arg(params), "#64b5f6");

        ShellExecuteW(
            nullptr,
            L"runas",
            L"pnputil.exe",
            reinterpret_cast<LPCWSTR>(params.utf16()),
            nullptr,
            SW_SHOWNORMAL
        );
    });

    connect(btnDevMgr, &QPushButton::clicked, this, [this]() {
        logMessage("> Opening Windows Device Manager...", "#64b5f6");
        ShellExecuteW(nullptr, L"open", L"devmgmt.msc", nullptr, nullptr, SW_SHOWNORMAL);
    });

    // ADB
    connect(btnAdbCheck, &QPushButton::clicked, this, [this]() { executeTool("adb", {"devices", "-l"}); });
    connect(btnRebootBootloader, &QPushButton::clicked, this, [this]() { executeTool("adb", {"reboot", "bootloader"}); });
    connect(btnRebootRecovery, &QPushButton::clicked, this, [this]() { executeTool("adb", {"reboot", "recovery"}); });
    connect(btnSideload, &QPushButton::clicked, this, [this]() {
        QString file = QFileDialog::getOpenFileName(this, "Select ZIP Package", "", "ZIP Archives (*.zip)");
        if (!file.isEmpty()) executeTool("adb", {"sideload", QDir::toNativeSeparators(file)});
    });

    // Fastboot
    connect(btnFbDevices, &QPushButton::clicked, this, [this]() { executeTool("fastboot", {"devices"}); });
    connect(btnFbInfo, &QPushButton::clicked, this, [this]() { executeTool("fastboot", {"getvar", "all"}); });
    connect(btnFbReboot, &QPushButton::clicked, this, [this]() { executeTool("fastboot", {"reboot"}); });

    // Partition Flashing
    connect(btnFlashBoot, &QPushButton::clicked, this, [this]() { flashPartition("boot"); });
    connect(btnFlashInitBoot, &QPushButton::clicked, this, [this]() { flashPartition("init_boot"); });
    connect(btnFlashRecovery, &QPushButton::clicked, this, [this]() { flashPartition("recovery"); });
    connect(btnFlashSuper, &QPushButton::clicked, this, [this]() { flashPartition("super"); });
    connect(btnFlashVerity, &QPushButton::clicked, this, [this]() {
        flashPartition("vbmeta", {"--disable-verity", "--disable-verification"});
    });

    // Bootloader Lock/Unlock
    connect(btnUnlock, &QPushButton::clicked, this, [this]() {
        if (QMessageBox::warning(this, "Confirm Unlock",
            "Unlocking the bootloader will WIPE ALL USER DATA on your device. Continue?",
            QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
            executeTool("fastboot", {"flashing", "unlock"});
        }
    });

    connect(btnLock, &QPushButton::clicked, this, [this]() {
        if (QMessageBox::warning(this, "Confirm Lock",
            "Locking the bootloader with custom firmware installed will BRICK your device! Are you sure?",
            QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
            executeTool("fastboot", {"flashing", "lock"});
        }
    });

    // Log & Process Controls
    connect(btnClearLog, &QPushButton::clicked, logOutput, &QTextEdit::clear);
    connect(btnStop, &QPushButton::clicked, runner, &CommandRunner::stop);
}

void MainWindow::executeTool(const QString &toolName, const QStringList &args) {
    if (runner->isRunning()) {
        QMessageBox::information(this, "Busy", "Another command is currently running. Please wait or click 'Stop Current Command'.");
        return;
    }
    runner->runTool(toolName, args);
}

void MainWindow::flashPartition(const QString &partition, const QStringList &extraArgs) {
    QString file = QFileDialog::getOpenFileName(this, QString("Select Image for %1").arg(partition), "", "Image Files (*.img)");
    if (file.isEmpty()) return;

    QStringList args = extraArgs;
    args << "flash" << partition << QDir::toNativeSeparators(file);

    executeTool("fastboot", args);
}
void MainWindow::logMessage(const QString &text, const QString &color) {
logOutput->setTextColor(QColor(color));
logOutput->append(text);
}