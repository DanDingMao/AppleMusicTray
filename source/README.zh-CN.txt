Apple Music Tray 3.0 正式版 | DanDingMao
Windows 11 x64 | 原生 C | 独立 EXE 安装包

安装：默认 Program Files；可选安装路径、开机启动及安装后运行。
支持覆盖升级，自动关闭旧 Tray。保护目录写入时自动申请管理员权限。

功能：启动时联动 Apple Music；双击隐藏/恢复；最小化、关闭到托盘；
右键功能分区及联动退出；0.5 秒悬停显示专辑封面、动态配色、播放进度、
长歌名滚动、淡入淡出、上一首/暂停/下一首及原生迷你播放器入口；
迷你播放器可选置顶和隐藏任务栏图标；15 档高 DPI 图标。

卸载：Windows 设置 → 应用 → 已安装的应用 → Apple Music Tray → 卸载。
先请求 Tray 和经身份验证的 Apple Music 窗口正常关闭，再执行卸载。
任一程序拒绝关闭则中止卸载，不强制杀进程，不删除 Apple Music 或音乐数据。
清理开机启动项、快捷方式及迷你播放器置顶设置；保留 Store 应用注册入口。

3.0：区分升级与卸载退出流程，补充迷你播放器退出、后台线程句柄回收、
定时器清理及启动/退出竞态修复；保留 2.5 的界面和功能。
原生 C，GCC 优化编译；没有 PowerShell、加壳、进程注入或 AM 文件修改。
PE 使用 ASLR/DEP 标记，未进行数字签名；提供 SHA-256 校验文件。
29 组自动化模拟测试通过；测试直接执行生成的 PE 并模拟 Windows API，
不是 Windows 11 Apple Music 实机测试。窗口关闭后若系统保留后台进程，
不会强制终止。当前未具备 MSVC 或真实 Windows 测试环境。
构建：Linux GCC、binutils、Python 3、Pillow；运行 build_release.sh。
