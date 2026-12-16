# snipz 使用指南

[返回首页](../README.md) · [English](README.en.md)

## 截图与标注

按 **F1** 拖出选区。工具栏默认与选区左下角对齐，右侧空间不足时换行，底部空间不足时移至上方。靠近屏幕右边缘时可从“更多”菜单选择工具。

![新版形状与箭头按钮](../pics/annotate.png)

- 点击形状或箭头按钮右下角的小三角，查看带名称的图标菜单。也可以直接点属性栏里的预览。
- 单击标注重新选中，拖动控制点调整范围。按住 **Ctrl** 可在已有标注上绘制新标注。双击文字可继续编辑。
- 层级按钮固定在属性栏末尾。只有一个标注、未选中对象或正在拖动时，相应按钮会置灰。
- 在首选项的截图页，可分别设置记住工具栏选择、自动启用上次工具、禁用滚轮调整粗细和字号。

## 马赛克、模糊和智能擦除

按 **Ctrl+7** 启用遮盖工具，选择模式并拖出矩形。单击原矩形后可以换模式、移动或调整大小。右键也可以打开模式菜单。

![三种离线效果对比](../pics/privacy.png)

马赛克和模糊支持三档强度。智能擦除使用边缘颜色估算背景，复杂纹理上可能留下痕迹。当前编辑器中的选区 OCR 会跳过所有遮盖矩形。导出后的普通图片不保留这些可编辑区域。

## 长截图与文字识别

- 框选滚动区域后按 **Ctrl+L**，手动滚动页面。切换前若已有标注，会提示确认。长截图重新抓取原始画面，遮盖内容会重新出现。
- 在首选项中安装 OCR 模块，可选 Tiny、Small、Medium。首次下载需要网络，识别在本机运行。表格结果可复制到电子表格或转为 Markdown。
- 复制或保存截图失败时，保留截图供重试。若剪贴板被占用，也可另存为文件。

## 默认快捷键

「控制」页用红框和红叉标出已被占用或系统保留的快捷键。录入时若只收到修饰键，界面会提示重试。按 Esc 保留原组合，按 Backspace 清除。

文字识别快捷键仅在框选完成后或贴图获得焦点时生效。需要从其他应用直接框选识别时，可在「首选项 → 控制 → 全局快捷键」单独设置。升级后旧版的两项全局 OCR 快捷键默认停用。

| 按键 | 作用 |
| --- | --- |
| **F1** | 截图 |
| **Shift+F1** | 快速截屏：鼠标所在的屏幕直接存成文件（保存位置在首选项里设置） |
| **F3** | 把复制的图片或文字贴到屏幕上 |
| **Shift+F3** | 隐藏 / 显示所有贴图 |
| **Enter** | 复制截图 |
| **Ctrl+S** | 保存截图 |
| **Ctrl+T** | 把截图贴到屏幕上 |
| **鼠标中键** | 把截图贴到屏幕上 |
| **Shift+C** | 识别选区里的文字 |
| **Ctrl+Shift+C** | 直接复制选区里的文字 |
| **Ctrl+L** | 长截图，滚动页面自动拼接 |
| **Esc** | 结束编辑、取消选中或退出截图 |
| **方向键**、**W A S D** | 把鼠标或选区挪一个像素，同时按住 Shift 挪十个 |
| **滚轮** | 截图时换窗口范围，贴图时缩放 |
| **双击** | 在截图选区内复制图片，或关闭贴图 |
| **Ctrl+Z** / **Ctrl+Y** | 撤销 / 重做 |

## 更新

在托盘菜单点「检查更新」，或打开「首选项 → 更新」。托盘开启时，自动检查在启动约 1 分钟后执行，此后每 24 小时一次。关闭自动检查仍能手动检查。

点击「更新日志」可查看发布说明。安装版点击「下载更新」后下载并校验 SHA-256，确认后才会安装并重启。取消会丢弃本次下载，重启前请保存贴图。便携版通过「前往下载」打开对应发布页，退出后手动替换便携版 EXE。命令行可使用 `snipz.com update --json` 或 `snipz.com update --install`。

## 自己编译

装好 [w64devkit](https://github.com/skeeto/w64devkit)（或其他 MinGW-w64），把它的 `bin` 文件夹加进 PATH，然后运行 `build.bat`，程序会生成在 `build` 文件夹里。源码在 `src` 里：要快的部分是汇编文件（`.S`），由 gcc 调用 GNU 汇编器编译，其余是 C 文件（`.c`）。不链接 C 运行库，只用到 Windows 自带的系统库。

构建时按北京时间生成 `YY.MMDD.NNNNN` 版本号，末段是当天零点起经过的秒数，补足五位。关于页、命令行和 Windows 文件属性使用同一个版本号。运行 `pack.bat`，在 `build/release/v<版本号>/` 获取两个 EXE、许可证及校验文件。

## 许可证

[snipz](https://github.com/xiaowenxiao/snipz) 由 xiaowenxiao 独立维护，基于 [sniplite v1.5.2](https://github.com/MrTangLuyao/sniplite/tree/v1.5.2) 开发，采用 [MIT](../LICENSE) 许可。

## 第三方开源组件

snipz 本身只用到 Windows 自带的系统库。可选的文字识别模块是别人的成果，原样提供，并附带它们的许可证或许可条款的链接（在模块的 `ocr` 文件夹里，也在[模块的发布页](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)）：

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) 1.26.0，Copyright (c) Microsoft Corporation，MIT 许可证
- ONNX Runtime 需要的 [Microsoft Visual C++](https://learn.microsoft.com/cpp/windows/redistributing-visual-cpp-files) 运行库 14.51.36247（`msvcp140.dll`、`msvcp140_1.dll`、`vcruntime140.dll`、`vcruntime140_1.dll`），Copyright (c) Microsoft Corporation，不是开源软件，按微软的[许可条款](https://visualstudio.microsoft.com/license-terms/)再分发
- [PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR) 的 PP-OCRv6 模型，Copyright (c) PaddlePaddle Authors，Apache 2.0 许可证
- 模型的 ONNX 格式来自 [RapidOCR](https://github.com/RapidAI/RapidOCR)，Apache 2.0 许可证
