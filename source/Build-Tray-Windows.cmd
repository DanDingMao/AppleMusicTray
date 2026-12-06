@echo off
setlocal
cd /d "%~dp0"
where cl.exe >nul 2>nul
if errorlevel 1 (
  echo Open an x64 Native Tools Command Prompt for Visual Studio 2022,
  echo then run this script again. Install Desktop development with C++ if needed.
  pause
  exit /b 1
)
cl /nologo /O2 /W4 /DUNICODE /D_UNICODE TrayMain.c /Fe:AppleMusicTray-MSVC.exe /link /SUBSYSTEM:WINDOWS /MACHINE:X64 user32.lib shell32.lib advapi32.lib kernel32.lib combase.lib ole32.lib oleaut32.lib gdi32.lib
if errorlevel 1 exit /b 1
echo Built AppleMusicTray-MSVC.exe
