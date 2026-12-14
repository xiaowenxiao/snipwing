# snipwing

[xiaowenxiao/snipwing](https://github.com/xiaowenxiao/snipwing) · [MIT](../LICENSE) · Based on [sniplite v1.5.2](https://github.com/MrTangLuyao/sniplite/tree/v1.5.2)

[首页](../README.md) · [English](README.en.md) · [简体中文](README.zh-CN.md)

Capture, annotate, pin and recognize text on Windows 10 and 11 (x64).

Press **F1** to select an area. Click the corner triangle on the shape or arrow tool for previews. Select an annotation to move or restyle it. Layer controls stay at the end of the property bar.

![Shapes and arrows](../pics/annotate.png)

Mosaic, blur and erase work offline. Erase samples the edges of a rectangle and works best on simple backgrounds. Selection OCR skips these rectangles. Scrolling capture starts from the screen again, without annotations.

![Mosaic, blur and erase](../pics/privacy.png)

Install the optional OCR module in Settings. Once the models are installed, recognition runs locally.

## Default shortcuts

| Key | What it does |
| --- | --- |
| **F1** | Capture |
| **Shift+F1** | Quick capture: the screen under the mouse straight into a file (the folder is set in Settings) |
| **F3** | Pin the copied image or text to the screen |
| **Shift+F3** | Hide / show all pins |
| **F4** | Capture and read the text (with the text recognition module) |
| **Shift+F4** | Capture and copy the text |
| **Enter** | Copy the capture |
| **Ctrl+S** | Save the capture |
| **Ctrl+T** | Pin the capture to the screen |
| **Middle click** | Pin the capture to the screen |
| **Ctrl+O** | Recognize the text of the selection |
| **Ctrl+Shift+C** | Copy the text of the selection |
| **Ctrl+L** | Long screenshot: scroll, and it is stitched |
| **Esc** | Finish editing, deselect or leave capture |
| **Arrow keys**, **W A S D** | Move the cursor or the selection by one pixel; with Shift, by ten |
| **Wheel** | Capturing: pick a bigger or smaller window; on a pin: zoom |
| **Double-click** | Copy the capture inside the selection, or close a pin |

## Build it yourself

Install [w64devkit](https://github.com/skeeto/w64devkit) (or another MinGW-w64), add its `bin` folder to PATH and run `build.bat`; the programs appear in the `build` folder. The source is in `src`: the fast parts are assembly files (`.S`), assembled by gcc with the GNU assembler, the rest is C (`.c`). No C runtime is linked, only the system libraries that come with Windows.

```powershell
.\build.bat
powershell.exe -NoProfile -File .\qa\run.ps1
```

## License

[MIT](../LICENSE)

## Third-party open source

snipwing itself uses nothing but the system libraries of Windows. The optional text recognition module is the work of others, passed on unchanged with their licenses (they, or links to them, are in the module's `ocr` folder and on the [module's release page](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)):

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) 1.26.0, Copyright (c) Microsoft Corporation, MIT License
- The [Microsoft Visual C++](https://learn.microsoft.com/cpp/windows/redistributing-visual-cpp-files) runtime 14.51.36247 that ONNX Runtime needs (`msvcp140.dll`, `msvcp140_1.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`), Copyright (c) Microsoft Corporation, not open source: redistributed under Microsoft's [license terms](https://visualstudio.microsoft.com/license-terms/)
- The PP-OCRv6 models of [PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR), Copyright (c) PaddlePaddle Authors, Apache License 2.0
- Their ONNX form comes from [RapidOCR](https://github.com/RapidAI/RapidOCR), Apache License 2.0
