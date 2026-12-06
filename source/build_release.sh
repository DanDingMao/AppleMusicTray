#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p tray-build
cp TrayMain.c tray-build/AppleMusicTray.c
cp HoverCard.h HoverMedia.h Artwork.h MiniPlayer.h build_cross.py tray-build/
python3 tray-build/build_cross.py
python3 add_resources.py tray-build/AppleMusicTray.exe payload.exe 'Apple Music Tray'
python3 make_payload.py
python3 build_cross.py
python3 add_resources.py AppleMusicTray.exe AppleMusicTray_v3.0_Setup.exe 'Apple Music Tray Setup'
gcc -O2 TestNativeSetup.c -o test_setup
gcc -O2 TestTray.c -o test_tray
for i in $(seq 0 14); do ./test_setup AppleMusicTray_v3.0_Setup.exe payload.exe "$i"; done
./test_tray payload.exe
./test_tray payload.exe existing
for m in normal other noart slow edge paused control chinese long refresh mini top; do ./test_tray payload.exe existing hover "$m"; done
sha256sum AppleMusicTray_v3.0_Setup.exe
