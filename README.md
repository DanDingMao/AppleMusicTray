# Apple Music Tray – Minimize Apple Music to System Tray on Windows 11

**A lightweight, native Windows 11 system tray companion for the official Apple Music app.**

**专为 Windows 11 官方 Apple Music 客户端设计的轻量原生系统托盘工具，支持最小化到托盘、关闭隐藏和迷你播放器。**

[Official website / 产品官网](https://dandingmao.github.io/AppleMusicTray/) · [中文版官网](https://dandingmao.github.io/AppleMusicTray/zh-CN/) · [English](#english) · [简体中文](#简体中文) · [Download / 下载](https://github.com/DanDingMao/AppleMusicTray/releases/latest)

## Interface previews / 界面预览

> Illustrations reconstructed from the v3.0 UI layout, not actual screenshots. Sample track data and fictional artwork. / 根据 v3.0 界面代码绘制的示意图，并非 Windows 实机截图；歌曲信息及封面为虚构示例。

### Now playing / 播放信息悬浮窗

![Now-playing hover card with two artwork-based colors](docs/images/now-playing.svg)

### Tray menu / 托盘右键菜单

![Grouped tray context menu](docs/images/tray-menu.svg)

### Installer / 安装程序

![Native setup window](docs/images/installer.svg)


## English

### Features

- Automatically launches Apple Music when needed.
- Double-click the tray icon to toggle the main window; minimize or close to tray.
- Hover for 0.5 seconds to view live metadata, album artwork, artwork-based colors and playback progress with fade animations and scrolling long titles.
- Previous, play/pause and next controls; shortcut to Apple's native MiniPlayer.
- Optional MiniPlayer always-on-top and taskbar hiding, optional Windows startup.
- High-DPI tray icon, grouped context menu, synchronized Apple Music/Tray exit.
- Standalone native installer with selectable installation folder and clean uninstall.

### Installation and use

1. Download the Windows x64 installer from [Releases](https://github.com/DanDingMao/AppleMusicTray/releases) (or [the versioned installer](dist/AppleMusicTray_v3.0_Setup.exe)).
2. Run Setup and choose the folder and startup options. Administrator approval may be needed for protected installation locations.
3. Use the tray icon next to the clock. If hidden, open the notification-area overflow.
4. To uninstall, use Windows Settings → Apps → Installed apps → Apple Music Tray. The uninstaller requests normal closure of Apple Music and Tray; it does not uninstall Apple Music or remove its library.

### Compatibility and privacy

- Windows 11 x64 with the official Microsoft Store Apple Music app installed; ARM64, Windows 10 and other clients have not been validated.
- Native C and Windows APIs; no .NET, Python, PowerShell or Electron required at runtime.
- No program telemetry or network requests, no process injection and no modifications to Apple Music's files. Track information and playback controls use the Windows media session API.
- The EXE is unsigned. Windows SmartScreen may show a warning. Verify the downloadable [SHA-256 checksum](dist/SHA256.txt) before installation. Never disable security protections.
- MiniPlayer behavior depends on Apple Music and Windows; the main window may briefly appear on some versions. No independent lyrics display or favorite/star control.
- 29 automated mocked API scenarios passed; the developer reports successful local use of v3.0. This is not certification across all Windows builds.

## 简体中文

### 功能

- Apple Music 未启动时自动联动启动。
- 双击托盘图标隐藏/恢复主窗口，支持最小化到托盘、关闭时隐藏。
- 悬停 0.5 秒显示封面、歌曲、歌手、专辑及播放进度；封面联动配色、长歌名滚动、淡入淡出动画。
- 上一首、播放/暂停、下一首，以及原生迷你播放器入口。
- 可选迷你播放器置顶、隐藏其任务栏入口及开机启动。
- 高 DPI 图标、右键功能分组、联动退出。
- 独立 EXE 安装器、自定义安装目录及卸载。

### 安装与使用

1. 从 [Releases](https://github.com/DanDingMao/AppleMusicTray/releases) 下载 x64 安装器，也可使用[版本化安装文件](dist/AppleMusicTray_v3.0_Setup.exe)。
2. 运行安装器，选择目录与启动选项。写入受保护目录时会申请管理员权限。
3. 从任务栏右下角托盘操作；若图标被隐藏，请展开托盘溢出菜单。
4. 卸载：Windows 设置 → 应用 → 已安装的应用 → Apple Music Tray。卸载时尝试正常关闭两者，不会卸载 Apple Music 或删除音乐资料。

### 兼容性、隐私与安全

- 支持 Windows 11 x64，需安装 Microsoft Store 官方 Apple Music。ARM64、Windows 10 及其他客户端未经验证。
- 原生 C 与 Windows API，无需额外运行库、PowerShell、Python 或 Electron。
- 本工具不主动联网、不收集遥测、不注入进程、不修改 Apple Music 文件；通过 Windows 媒体会话读取音乐信息及执行播放控制。
- 安装包未进行数字签名，可能触发 SmartScreen；可核对 [SHA-256 校验值](dist/SHA256.txt)，请勿关闭系统安全防护。
- 迷你播放器兼容性受 Apple Music 和 Windows 版本影响，部分版本仍可能短暂显示主窗口；不提供独立歌词或星标功能。
- 29 组模拟 API 自动化测试通过，开发者已确认 v3.0 在其电脑可正常使用，不代表所有系统版本均已实测。

## Feedback / 问题反馈

Please open a [GitHub Issue](https://github.com/DanDingMao/AppleMusicTray/issues) with Windows build, Apple Music version, Tray version and steps to reproduce. Remove personal information before attaching screenshots or logs.

请提交 Issue，注明 Windows 版本、Apple Music 版本、Tray 版本及复现步骤；截图或日志请先移除个人信息。

## Developer / 开发者

DanDingMao · v3.0 · 2026-12-06

Independent, unofficial companion. Not affiliated with or endorsed by Apple Inc. Apple Music and associated marks belong to their respective owners. The v3.0 source is published for inspection and reproducibility. No open-source license has been selected yet.

本项目为独立第三方辅助工具，并非 Apple 官方产品，亦未获得 Apple 背书。Apple Music 及相关标识归其权利人所有。V3.0 源码已公开，供查阅和复现构建；暂未选择开源许可证。

## Source and build / 源码与构建

The complete v3.0 build inputs are in [source/](source/), including installer, native tray application, media/artwork, build scripts and automated tests. See [build instructions](source/README.txt) or [中文构建说明](source/README.zh-CN.txt).

完整的 V3.0 构建源码、安装器源码、资源生成脚本及测试位于 [source/](source/)。在 Linux x86-64 环境安装 GCC、binutils、Python 3 和 Pillow，进入 source 目录后运行 `bash build_release.sh`。本次从公开源码重新构建，29 组模拟场景通过，生成的安装包 SHA-256 与现有 Release 完全一致。

Rebuilt installer SHA-256: `2ddea25a5c934cfa2950128efe5289350acb65bc70837dab0c74ffa07c111ce1` (identical to the existing published installer in the tested environment).

The original v3.0.0 release tag and binary remain unchanged; the source is now available on the main branch.
