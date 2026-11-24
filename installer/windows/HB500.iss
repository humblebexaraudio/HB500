; HB500 — Windows installer (Inno Setup 6)
; After a Release build:  iscc installer\windows\HB500.iss
; Creates dist\HB500-1.1.0-Windows-Setup.exe

#define AppName "HB500"
#define AppVersion "1.1.0"
#define Company "Humble Bexar Audio"
#define BuildDir "..\..\build\HB500_artefacts\Release"

[Setup]
AppId={{B5E0C3A1-7D24-4F6B-8E19-2A6C9D4F0B73}
AppName={#AppName}
AppVersion={#AppVersion}
AppPublisher={#Company}
AppPublisherURL=https://humblebexaraudio.com
DefaultDirName={autopf}\{#Company}\{#AppName}
DefaultGroupName={#Company}\{#AppName}
DisableProgramGroupPage=yes
OutputDir=..\..\dist
OutputBaseFilename=HB500-{#AppVersion}-Windows-Setup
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
Source: "{#BuildDir}\VST3\HB500.vst3\*"; DestDir: "{commoncf64}\VST3\HB500.vst3"; Components: vst3; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#BuildDir}\Standalone\HB500.exe"; DestDir: "{app}"; Components: standalone; Flags: ignoreversion
Source: "..\..\docs\HB500 User Guide.pdf"; DestDir: "{app}"; Components: guide; Flags: ignoreversion

[Icons]
Name: "{group}\HB500 User Guide"; Filename: "{app}\HB500 User Guide.pdf"; Components: guide
Name: "{group}\HB500 (Standalone)"; Filename: "{app}\HB500.exe"; Components: standalone
Name: "{group}\Uninstall HB500"; Filename: "{uninstallexe}"

[Run]
Filename: "{app}\HB500 User Guide.pdf"; Description: "Open the user guide"; Flags: postinstall shellexec skipifsilent unchecked; Components: guide
