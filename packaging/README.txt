Birdie {version}
MSFS 2024 的 HUD 叠加层 · A HUD overlay for Microsoft Flight Simulator 2024
{repo}

(English below)

======================================================================
中文
======================================================================

需要
  - Microsoft Flight Simulator 2024，全屏、无边框、窗口化都可以（VR 下看不到 HUD）
  - 驾驶舱镜头：默认读 ChasePlane（HUD 跟着它的驾驶舱视角摆位置）；没有 ChasePlane 的话，
    在 细调 → 镜头来源 改用 MSFS 原生镜头（Beta）
  - Windows 10 / 11（64 位）。设置窗口用 Microsoft Edge WebView2，Windows 11 自带；
    没有的话设置会在浏览器里打开

安装
  1. 把整个压缩包解压到一个固定的文件夹，例如 D:\Birdie。不要在压缩包里直接双击运行。
  2. 双击 Birdie.exe。第一次运行会打开设置窗口，可以顺便装上游戏内面板（可选）。
  3. 如果 Windows 提示"Windows 已保护你的电脑"：点"更多信息"→"仍要运行"。
     Birdie 是个人开源项目，没有买代码签名证书。

使用
  - 详细说明（每个符号、设置、快捷键）：同一文件夹里的 Birdie-Manual-zh-CN.pdf。
  - 托盘里的小鸟：单击打开设置，右键是菜单。
  - 显示 / 隐藏 HUD：Ctrl+Alt+Insert（设置 → 细调 → 快捷键 里可以改）。
  - 进驾驶舱视角就能看到 HUD；想起飞滑跑时才出现，在 设置 → 细调 → 自动显示 / 隐藏 里打开。

游戏内面板（可选）
  - 装上后，模拟器顶部工具栏里有小鸟，飞行中不用切出去也能调设置。
  - 设置 → 细调 → 游戏内面板：安装 / 更新 / 移除 / 打开文件夹。
    Birdie 从 UserCfg.opt 自动找 Community 文件夹（商店版和 Steam 版都行）；找不到时可以自己选。
  - 装好后要重启一次模拟器。
  - Birdie 升级后，启动时会自动把已装的面板换成新版本。
  - 用插件管理工具（链接到 Community）的话：设置里"导出到别处…"，
    或者命令行 Birdie.exe --export-panel <文件夹>。

升级
  退出 Birdie（托盘右键 → 退出），用新版本的文件覆盖原来的文件夹，再启动。设置会保留。

卸载
  1. 装过游戏内面板的话：设置 → 细调 → 游戏内面板 → 移除。
  2. 开过"随 Windows 启动"的话先关掉，然后退出 Birdie。
  3. 删除 Birdie 所在的文件夹。设置和日志在 %APPDATA%\Birdie，也可以一起删掉。
     开过地形的话，下载的高程数据在 %LOCALAPPDATA%\Birdie\dem（设置里可以改位置），也可以删掉。

出问题时
  - 日志：%APPDATA%\Birdie\birdie.log（设置 → 细调 → 日志 可以直接打开）。反馈问题时请附上它。
  - 反馈：{repo}/issues

作者
  Birdie by Naux.

许可
  Copyright (C) 2026 Naux.
  Birdie 是自由软件，按 GNU 通用公共许可证第 3 版（GPL-3.0）并附 §7(b)/(c) 署名保留条款发布，
  见 LICENSE.txt 与 NOTICE.txt；不提供任何担保。衍生作品或嵌入 Birdie 原创代码/功能的软件，
  须在源码声明与界面法律声明中保留作者 Naux 的署名。
  源代码：{repo}
  第三方组件的许可见 THIRD_PARTY_NOTICES.md 和 licenses 文件夹。
  地形（默认关）用的高程数据由 Birdie 在你的电脑上下载，不随软件分发：
  produced using Copernicus WorldDEM-30 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH
  2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved.
  Copernicus 计划的主管机构对这些数据的任何使用均不承担责任。只用于模拟飞行，不能用于真实导航。
  Microsoft Flight Simulator、ChasePlane、FlyByWire、FSLabs、Fenix、Airbus 是各自所有者的商标；
  Birdie 与它们没有关联，也没有得到它们的认可。

======================================================================
English
======================================================================

Requirements
  - Microsoft Flight Simulator 2024: full screen, borderless or windowed (the HUD does not show in VR)
  - A cockpit camera: ChasePlane by default (the HUD follows its cockpit view); without ChasePlane,
    use the MSFS native camera (beta) in Fine tuning → Camera source
  - Windows 10 / 11, 64-bit. The settings window uses Microsoft Edge WebView2 (part of Windows 11);
    without it the settings open in your browser

Install
  1. Extract the whole zip to a folder of its own, e.g. D:\Birdie. Do not run it from inside the zip.
  2. Run Birdie.exe. The first time, its settings window opens and offers the in-sim panel (optional).
  3. If Windows says "Windows protected your PC": click "More info", then "Run anyway".
     Birdie is a personal open-source project without a code-signing certificate.

Use
  - The full manual (every symbol, setting and hotkey): Birdie-Manual-en.pdf in this folder.
  - The bird in the tray: click for the settings, right-click for the menu.
  - Show / hide the HUD: Ctrl+Alt+Insert (change it under Settings > Fine tuning > Hotkeys).
  - Use the cockpit view and the HUD is there; to have it wait for the take-off roll, turn that on
    under Settings > Fine tuning > Show / hide by itself.

In-sim panel (optional)
  - Puts the bird in the sim's top toolbar, to adjust things without leaving the flight.
  - Settings > Fine tuning > In-sim panel: install / update / remove / open folder.
    Birdie finds the Community folder from UserCfg.opt (Microsoft Store and Steam); if it cannot,
    choose it yourself.
  - Restart the sim once after installing.
  - After an upgrade, Birdie replaces an installed panel with the new version when it starts.
  - Add-on managers (linked into Community): use "Export elsewhere..." in the settings,
    or run Birdie.exe --export-panel <folder>.

Upgrade
  Quit Birdie (tray > right-click > Quit), copy the new files over the old folder, start it again.
  Your settings stay.

Uninstall
  1. If you installed the in-sim panel: Settings > Fine tuning > In-sim panel > Remove.
  2. Turn off "Start with Windows" if you turned it on, then quit Birdie.
  3. Delete Birdie's folder. Settings and the log live in %APPDATA%\Birdie; delete that too if you like.
     If you used terrain, the downloaded heights are in %LOCALAPPDATA%\Birdie\dem (unless you moved them).

When something goes wrong
  - Log: %APPDATA%\Birdie\birdie.log (Settings > Fine tuning > Log opens it). Please attach it to reports.
  - Reports: {repo}/issues

Credits
  Birdie by Naux.

License
  Copyright (C) 2026 Naux.
  Birdie is free software under the GNU General Public License, version 3 (GPL-3.0) with §7(b)/(c)
  author-attribution terms, see LICENSE.txt and NOTICE.txt; it comes with no warranty. Derivative
  works or software embedding Birdie's original code or features must preserve author credit to Naux
  in source notices and Appropriate Legal Notices. Source code: {repo}
  Third-party licenses: THIRD_PARTY_NOTICES.md and the licenses folder.
  Terrain (off by default) uses heights that Birdie downloads on your computer; none ship with it:
  produced using Copernicus WorldDEM-30 © DLR e.V. 2010-2014 and © Airbus Defence and Space GmbH
  2014-2018 provided under COPERNICUS by the European Union and ESA; all rights reserved.
  The organisations in charge of the Copernicus programme by law or by delegation do not incur any
  liability for any use of the Copernicus WorldDEM-30. For flight simulation only, not for navigation.
  Microsoft Flight Simulator, ChasePlane, FlyByWire, FSLabs, Fenix and Airbus are trademarks of their
  owners. Birdie is not affiliated with or endorsed by any of them.
