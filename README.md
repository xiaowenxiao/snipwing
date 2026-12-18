<div align="center">

<img src="pics/cover.svg" width="100%" alt="snipz · 闪截">

### 轻若无物，快如闪电。

**snipz 闪截** · Windows 10 / 11 x64<br>
截图标注、贴图、滚动长截图与本地 OCR

<a href="https://github.com/xiaowenxiao/snipz/releases/download/v26.1218.50731/snipz_26.1218.50731_win_setup_amd64.exe"><img src="pics/setup.svg" width="208" alt="下载安装版 · 437 KiB"></a> <a href="https://github.com/xiaowenxiao/snipz/releases/download/v26.1218.50731/snipz_26.1218.50731_portable_x64.exe"><img src="pics/portable.svg" width="208" alt="下载便携版 · 353.5 KiB"></a>

[最新版](https://github.com/xiaowenxiao/snipz/releases/latest) · [使用指南](docs/README.zh-CN.md) · [English](docs/README.en.md) · [反馈](https://github.com/xiaowenxiao/snipz/issues) · [MIT](LICENSE)

</div>

<p align="center">
  <img src="pics/annotate.gif" width="100%" alt="标注演示：在周报图表中框出周五的数据，再从工具栏选择箭头指向它">
</p>

<p align="center">
  <kbd>F1</kbd> 框选 → 标注 → <kbd>Enter</kbd> 复制 · <a href="pics/annotate.png">静态图</a>
</p>

## 框选之后

- **标出重点**　点工具图标直接画，点右下角小三角即可预览形状和四种箭头。
- **聚光灯**　选中任意矩形或椭圆框，单独调整描边颜色和粗细。新框沿用上次手动选择的颜色。
- **贴在屏幕上**　按 <kbd>Ctrl</kbd> + <kbd>T</kbd>，切换窗口时仍能对照原图。滚轮缩放，双击关闭。
- **截完整页**　按 <kbd>Ctrl</kbd> + <kbd>L</kbd>，手动滚动页面，snipz 自动拼接。
- **提取文字和表格**　框选后或选中贴图时，按 <kbd>Shift</kbd> + <kbd>C</kbd> 查看识别结果，按 <kbd>Ctrl</kbd> + <kbd>Shift</kbd> + <kbd>C</kbd> 直接复制文字。表格可复制到电子表格或转成 Markdown。
- **保存图片**　按 <kbd>Ctrl</kbd> + <kbd>S</kbd> 另存。复制或保存失败时，选区仍在，可以重试。

**需要改标注时**，单击即可移动或调整大小，双击文字继续输入。按住 <kbd>Ctrl</kbd> 还能在已有标注上叠加新标注。[查看全部快捷键 →](docs/README.zh-CN.md#默认快捷键)

## 同一块区域，三种遮盖效果

按 <kbd>Ctrl</kbd> + <kbd>7</kbd> 选择遮盖工具，拖出矩形。导出前，随时可以点回原来的矩形切换效果，位置和范围都会保留。

![同一示例邮箱的三种处理结果。马赛克将文字像素化，模糊将边缘柔化，智能擦除用周围底色填充。](pics/privacy.png)

**马赛克**和**模糊**各有三档强度。**智能擦除**根据边缘颜色填充，适合纯色或渐变背景，复杂纹理可能留下痕迹。三种效果都在本机完成，选区 OCR 会跳过这些矩形。

> [!IMPORTANT]
> **先截长图，再遮盖。** 切换到长截图会重新抓取屏幕，原有标注和遮盖会消失。分享前请检查导出的图片，尤其是账号、密钥等敏感内容。

## 轻量常驻

| 便携版 | 安装包 | 空闲专用工作集（旧版实测） |
| :---: | :---: | :---: |
| **353.5 KiB** | **437 KiB** | **约 18.8 MiB** |

- **原生实现**　C 和 x86-64 汇编直接调用 Windows 接口。截图、标注、贴图无需安装 OCR 模型。
- **快速捕获**　后台线程提前初始化图形设备。支持 DXGI 时在 GPU 上合成画面，无法捕获的屏幕可回退到 GDI。
- **按需识别**　OCR 在独立进程中运行。关闭识别面板且没有待处理任务后，辅助进程空闲约 30 秒自动退出。

<details>
<summary><b>查看内存和 CPU 测试条件</b></summary>

在一台 Windows x64 电脑上测试 [v26.1215.40319](https://github.com/xiaowenxiao/snipz/releases/tag/v26.1215.40319)，使用 DXGI，开启托盘，关闭全局热键，无贴图和 OCR 进程。

连续观察 32 秒，每 4 秒采样一次，未观察到主进程 CPU 时间增长。末次采样的总工作集约为 44.2 MiB，其中专用工作集约为 18.8 MiB。两项无需相加。实际占用随屏幕分辨率和操作变化，空闲值不代表长截图或 OCR 的峰值。

</details>

## 安装与更新

- **日常使用选安装版**，包含命令行工具、开机启动选项和 OCR 模块管理。
- **临时使用选便携版**，下载 EXE 即可运行。

首页按钮对应 [v26.1218.50731](https://github.com/xiaowenxiao/snipz/releases/tag/v26.1218.50731)。两种版本均不含模型，当前 EXE 未做 Windows 数字签名。可从同一发布页下载 `SHA256SUMS.txt` 核对文件。

<details>
<summary><b>怎么安装 OCR？截图会上传吗？</b></summary>

安装版打开「首选项 → 文字识别」，按需选择 Tiny、Small 或 Medium。首次下载需要联网。模型就绪后在本机识别，无需上传截图。[OCR 模块来源与许可](THIRD_PARTY_NOTICES.md)

</details>

<details>
<summary><b>怎么检查更新？旧版怎么迁移？</b></summary>

右键托盘图标选择「检查更新」，也可以打开「首选项 → 更新」。默认开启自动检查。启用托盘时，启动约 1 分钟后检查，此后每 24 小时检查一次，只提示，不自动安装。

- 安装版可先查看「更新日志」。点击「下载更新」后校验 SHA-256，经你确认再安装和重启。重启前请保存贴图。
- 便携版点击「前往下载」，退出后替换原文件。
- 从旧品牌迁移时，请先备份配置与 OCR 文件，退出旧版并关闭其开机启动，再按[迁移说明](https://github.com/xiaowenxiao/snipz/releases/tag/v26.1215.40319)手动安装一次，避免热键冲突。

</details>

<details>
<summary><b>如何使用命令行？</b></summary>

在安装目录打开 PowerShell，运行以下命令查看帮助、启动截图或查询版本。

```powershell
.\snipz.com --help
.\snipz.com capture
.\snipz.com update --json
```

需要安装检测到的新版时，运行 `.\snipz.com update --install`。

</details>

## 参与开发

欢迎[提交问题](https://github.com/xiaowenxiao/snipz/issues/new/choose)或[发起 Pull Request](https://github.com/xiaowenxiao/snipz/compare)。反馈显示问题时，请附上 Windows 版本、显示器缩放比例和复现步骤。分享截图前请先遮盖个人信息。

<details>
<summary><b>从源码构建、测试和打包</b></summary>

安装 [w64devkit](https://github.com/skeeto/w64devkit)，将其 `bin` 目录加入 PATH，在仓库根目录运行以下命令。

```powershell
.\build.bat
powershell.exe -NoProfile -File .\qa\run.ps1
.\pack.bat
```

- **构建**　主程序 `snipz.exe`、命令行工具 `snipz.com` 和安装包 `snipz_win_setup_amd64.exe` 输出到 `build/`。
- **测试**　使用合成数据，示例图位于 `build/qa/`。首页动图用程序的绘制代码生成，鼠标轨迹为演示模拟。
- **发布**　使用 `vYY.MMDD.SSSSS` 标签。将 `build/release/v<版本号>/` 中的两个 EXE、`LICENSE.txt` 和 `SHA256SUMS.txt` 上传到草稿，核对后发布为最新正式版。同步更新首页下载链接与体积。

</details>

## 来源与许可

snipz 由 [xiaowenxiao](https://github.com/xiaowenxiao) 独立维护，基于 [MrTangLuyao/sniplite v1.5.2](https://github.com/MrTangLuyao/sniplite/tree/v1.5.2) 开发。感谢 LouieTang 和原项目贡献者在截图、贴图与原生渲染方面的工作。

本分支扩展了矩形遮盖、标注二次编辑、箭头样式、工具栏交互和 OCR 设置。主程序、命令行工具与安装包均内嵌 [MIT 许可及版权声明](LICENSE)。[上游 OCR 基础模块](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)中的模型和运行库遵循[各自的许可条款](THIRD_PARTY_NOTICES.md)。

---

<p align="center">
  <a href="docs/README.zh-CN.md">简体中文</a> · <a href="docs/README.zh-TW.md">繁體中文</a> · <a href="docs/README.en.md">English</a> · <a href="docs/README.ja.md">日本語</a> · <a href="docs/README.ko.md">한국어</a> · <a href="docs/README.fr.md">Français</a> · <a href="docs/README.de.md">Deutsch</a> · <a href="docs/README.es.md">Español</a>
</p>
