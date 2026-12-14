<div align="center">

<img src="pics/icon.png" width="72" alt="snipwing">

# snipwing

**轻量常驻，极速截图。** 一次框选，完成标注、贴图或本地文字识别。

Windows 10 / 11 x64 · 便携版仅 **361.5 KiB** · 免安装运行

[下载最新版（便携版 / 安装包）](https://github.com/xiaowenxiao/snipwing/releases/latest)

[使用指南](docs/README.zh-CN.md) · [English](docs/README.en.md) · [繁體中文](docs/README.zh-TW.md) · [日本語](docs/README.ja.md) · [한국어](docs/README.ko.md) · [Français](docs/README.fr.md) · [Deutsch](docs/README.de.md) · [Español](docs/README.es.md)

</div>

**便携版** 下载文件名含 `portable` 的 EXE 即可运行。**安装版** 选择含 `win_setup` 的 EXE，包含命令行工具。请先退出占用相同快捷键的截图软件。

按 **F1** 框选，画个箭头，按 **Enter** 就能复制到剪贴板。要对照原图工作，按 **Ctrl+T** 把选区贴在屏幕上。想留一份文件，按 **Ctrl+S** 保存。全程无需打开其他编辑器。

![用矩形和箭头标出图表中的重点，选区下方是左对齐的工具栏和箭头属性栏](pics/annotate.png)

## 为什么轻，快在哪里

- **体积小**　核心用 C 和 x86-64 汇编编写，直接调用 Windows 原生接口。只用截图、标注和贴图时，无需下载 OCR 模型。
- **截图响应快**　后台线程提前初始化图形设备。按下快捷键后，支持 DXGI 的屏幕可直接在 GPU 上合成截图画面，减少等待像素回传到内存的时间。DXGI 无法捕获的屏幕可回退到 GDI。
- **空闲时少占资源**　主线程等待系统消息，无需循环轮询。文字识别由独立进程按需处理，关闭识别面板且没有待处理任务后，辅助进程空闲约 30 秒会自动退出。

### 体积与内存实测

| 项目 | 本机实测 |
| --- | --- |
| 便携版 / 安装包 | 361.5 KiB / 464 KiB，均不含可选 OCR 模型 |
| 主进程内存（托盘空闲） | 专用工作集约 18.8 MiB，总工作集约 44.3 MiB |
| 空闲 CPU 活动 | 连续观察 32 秒，每 4 秒采样一次，未观察到主进程 CPU 时间增长 |

文件体积采用 v26.1214.66503 的发布包。内存和 CPU 数据来自 v26.1214.65068 便携版，在一台 Windows x64 电脑上运行，使用 DXGI，测试时关闭全局热键，无贴图、无 OCR 进程。总工作集已包含专用工作集，两项无需相加。实际占用会随屏幕分辨率、贴图数量和操作变化，表中数据不代表长截图或 OCR 的峰值。

## 标注与二次编辑

- **形状和箭头**　点击图标直接使用，点击右下角小三角展开预览。属性栏可切换矩形、椭圆、聚光灯和四种箭头样式。
- **重新编辑**　单击已有标注可移动或调整大小，双击文字继续输入。置顶、置底固定在属性栏末尾。
- **遮盖与擦除**　选中矩形可在马赛克、模糊和智能擦除之间切换。智能擦除根据周围像素填充，适合纯色或简单渐变背景。

![同一段示例文字经过马赛克、模糊和智能擦除后的效果](pics/privacy.png)

## 常用操作

| 快捷键 | 功能 |
| --- | --- |
| **F3** / **Shift+F3** | 贴出剪贴板中的图片或文字 / 隐藏或显示全部贴图 |
| **Ctrl+L** | 滚动页面，自动拼接长截图 |
| **Ctrl+O** / **Ctrl+Shift+C** | 识别选区文字和表格 / 直接复制识别结果 |
| **Ctrl+Z** / **Ctrl+Y** | 撤销 / 重做 |
| **Esc** | 结束当前编辑、取消选中或退出截图 |

OCR 模块可在首选项中安装。模型就绪后，识别在本机完成，选区 OCR 会跳过三种遮盖区域。切换长截图会重新抓取屏幕，已有标注和遮盖不会带入。

## 在线更新

右键托盘图标选择 **检查更新**，或打开 **首选项 → 更新**。默认开启自动检查，启用托盘时启动约 1 分钟后检查一次，此后每 24 小时检查一次。后台检查只提示，不会自动安装。

- **安装版**　点击「立即更新」，程序从 [GitHub 正式版](https://github.com/xiaowenxiao/snipwing/releases/latest) 下载安装包，核对同一版本的 SHA-256 后再安装并重启。请先保存贴图。
- **便携版**　点击「前往下载」，下载新版 `portable_x64.exe`，退出后替换原文件。
- **命令行**　安装版可运行 `snipwing.com update --json` 检查版本，或用 `snipwing.com update --install` 安装新版。

从早期未启用更新的版本升级，请先手动下载安装一次。此后可以在首选项中随时关闭自动检查。

## 构建与测试

安装 [w64devkit](https://github.com/skeeto/w64devkit)，将其 `bin` 目录加入 PATH，在仓库根目录运行：

```powershell
.\build.bat
powershell.exe -NoProfile -File .\qa\run.ps1
.\pack.bat
```

便携版 `snipwing.exe`、命令行工具 `snipwing.com` 和安装包 `snipwing_win_setup_amd64.exe` 输出到 `build/`。测试使用合成数据，示例图输出到 `build/qa/`。

运行 `pack.bat` 后，可在 `build/release/v<版本号>/` 找到两个带版本号的 EXE、MIT 许可和 SHA-256 校验文件。发布时使用 `vYY.MMDD.SSSSS` 标签，先将版本化的两个 EXE、`LICENSE.txt` 和 `SHA256SUMS.txt` 上传至草稿，再发布为最新正式版。

## 项目来源与许可

**snipwing** 由 [xiaowenxiao](https://github.com/xiaowenxiao) 独立维护，基于 [MrTangLuyao/sniplite v1.5.2](https://github.com/MrTangLuyao/sniplite/tree/v1.5.2) 开发。感谢 LouieTang 和原项目贡献者在原生截图、贴图与渲染方面的工作。

本分支扩展了矩形隐私处理、标注二次编辑、箭头样式、工具栏交互和 OCR 设置。两个项目独立发布，使用不同的安装目录与配置文件。问题请提交到 [snipwing Issues](https://github.com/xiaowenxiao/snipwing/issues)。

主程序、命令行工具和安装包均内嵌 [MIT 许可及版权声明](LICENSE)，可在首选项的「关于」页查看。可选 OCR 基础模块从[上游发布页](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2) 下载，模型与运行库遵循[各自的许可条款](THIRD_PARTY_NOTICES.md)。
