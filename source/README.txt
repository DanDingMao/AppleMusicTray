Apple Music Tray 3.0 — DanDingMao
Windows 11 x64 | Native C | Standalone installer

Installation
Run AppleMusicTray_v3.0_Setup.exe. The default directory is Program Files.
Choose optional startup and launch settings. The installer requests UAC when
needed to write protected directories. Upgrades retain the existing directory.

Features
- Start Apple Music automatically if necessary.
- Double-click the tray icon to hide or restore the main window.
- Minimize and close to tray; grouped context menu; optional startup.
- Hover for 500 ms to show album art, artwork-based colors, metadata, progress,
  scrolling titles, animated controls and fade-in/fade-out.
- Previous, play/pause, next and native MiniPlayer shortcut.
- Optional MiniPlayer always on top and taskbar hiding.
- Exit Apple Music closes both Apple Music windows and Tray.

Uninstallation
Use Windows Settings > Apps > Installed apps > Apple Music Tray > Uninstall.
The uninstaller requests ordinary closure of Tray and remaining verified Apple
Music windows before deleting managed files. If an app refuses to close, it
stops rather than forcibly terminating it. Apple Music and its data are not
uninstalled. Startup entry, tray-specific setting and shortcut are cleaned up.
The Store application's registered Start menu entry is not modified.

3.0 release
Separate upgrade and uninstall shutdown paths; handle remaining MiniPlayer;
release completed background worker handles even after hover ends; fix shutdown
timer cleanup and launch/exit race. Existing 2.5 visual behavior retained.
No process injection, Apple Music file modifications, network requests,
PowerShell, third-party runtime, or executable packing.
Unsigned; SHA-256 checksum supplied. PE flags include ASLR and DEP.
Build uses GCC/binutils cross-generation, not MSVC. No Windows real-machine
testing was available for this release. 29 automated mocked Win32/WinRT scenarios
execute the generated PE binaries; see TestResults.txt. Actual window behavior
depends on Apple Music and Windows versions. If an app remains resident after
its windows close, no forced process termination is performed.

Build: Linux GCC, binutils, Python 3, Pillow. Run build_release.sh.
