; Mission Pre — Windows installer (Inno Setup 6)
; After a Release build:  iscc installer\windows\MissionPre.iss
; Creates dist\MissionPre-1.0.0-Windows-Setup.exe

#define AppName "Mission Pre"
#define AppVersion "1.0.0"
#define Company "Humble Bexar Audio"
#define BuildDir "..\..\build\MissionPre_artefacts\Release"

[Setup]
AppId={{6C1E2A57-3B7D-4E0F-9A51-8D3B2C4E7F15}
AppName={#AppName}
AppVersion={#AppVersion}
AppPublisher={#Company}
AppPublisherURL=https://humblebexaraudio.com
DefaultDirName={autopf}\{#Company}\{#AppName}
DefaultGroupName={#Company}\{#AppName}
DisableProgramGroupPage=yes
OutputDir=..\..\dist
OutputBaseFilename=MissionPre-{#AppVersion}-Windows-Setup
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
WizardStyle=modern
InfoBeforeFile=before.txt
InfoAfterFile=after.txt
UninstallDisplayName={#AppName} ({#Company})
MinVersion=10.0

[Types]
Name: "full"; Description: "Full installation"
Name: "custom"; Description: "Custom installation"; Flags: iscustom

[Components]
Name: "vst3"; Description: "VST3 plug-in (Ableton Live, Cubase, Reaper, Studio One, FL Studio, Bitwig...)"; Types: full custom; Flags: fixed
Name: "standalone"; Description: "Standalone app"; Types: full
Name: "guide"; Description: "User Guide (PDF)"; Types: full custom

[Files]
Source: "{#BuildDir}\VST3\Mission Pre.vst3\*"; DestDir: "{commoncf64}\VST3\Mission Pre.vst3"; Components: vst3; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#BuildDir}\Standalone\Mission Pre.exe"; DestDir: "{app}"; Components: standalone; Flags: ignoreversion
Source: "..\..\docs\Mission Pre User Guide.pdf"; DestDir: "{app}"; Components: guide; Flags: ignoreversion

[Icons]
Name: "{group}\Mission Pre User Guide"; Filename: "{app}\Mission Pre User Guide.pdf"; Components: guide
Name: "{group}\Mission Pre (Standalone)"; Filename: "{app}\Mission Pre.exe"; Components: standalone
Name: "{group}\Uninstall Mission Pre"; Filename: "{uninstallexe}"

[Run]
Filename: "{app}\Mission Pre User Guide.pdf"; Description: "Open the user guide"; Flags: postinstall shellexec skipifsilent unchecked; Components: guide
