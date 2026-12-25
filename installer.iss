[Setup]
AppName=Potuzhnyaka Flash
AppVersion=0.1.0
AppPublisher=Potuzhnyaka
AppPublisherURL=https://github.com
DefaultDirName={autopf}\Potuzhnyaka Flash
DefaultGroupName=Potuzhnyaka Flash
OutputDir=installer_output
OutputBaseFilename=PotuzhnyakaFlash-Setup-v0.1.0
SetupIconFile=assets\icon.ico
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=lowest

[Tasks]
Name: "desktopicon"; Description: "Create a &desktop shortcut"; GroupDescription: "Additional shortcuts:"

[Files]
Source: "release_package\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\Potuzhnyaka Flash"; Filename: "{app}\PotuzhnyakaFlash.exe"
Name: "{autodesktop}\Potuzhnyaka Flash"; Filename: "{app}\PotuzhnyakaFlash.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\PotuzhnyakaFlash.exe"; Description: "Launch Potuzhnyaka Flash"; Flags: nowait postinstall skipifsilent
