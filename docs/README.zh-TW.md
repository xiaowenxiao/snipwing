# snipwing

[xiaowenxiao/snipwing](https://github.com/xiaowenxiao/snipwing) · [MIT](../LICENSE) · Based on [sniplite v1.5.2](https://github.com/MrTangLuyao/sniplite/tree/v1.5.2)

[首页](../README.md) · [English](README.en.md) · [简体中文](README.zh-CN.md)

適用於 Windows 10 / 11 x64 的截圖、標註、貼圖與本機文字辨識工具。

按 **F1** 框選範圍。點選形狀或箭頭右下角的小三角形可預覽樣式。點選既有標註即可再次編輯，圖層按鈕固定在屬性列末端。

![形狀與箭頭](../pics/annotate.png)

馬賽克、模糊和智慧擦除皆可離線使用。擦除適合簡單背景，選區文字辨識會略過這三種遮蓋區域。捲動截圖會重新擷取螢幕，不保留原標註。

![遮蓋效果](../pics/privacy.png)

可在偏好設定安裝 OCR 模組。模型下載後，文字辨識在本機執行。

## 預設快速鍵

| 按鍵 | 功能 |
| --- | --- |
| **F1** | 截圖 |
| **Shift+F1** | 快速截圖：滑鼠所在的螢幕直接存成檔案（儲存位置在偏好設定裡設定） |
| **F3** | 把複製的圖片或文字貼到螢幕上 |
| **Shift+F3** | 隱藏 / 顯示所有貼圖 |
| **F4** | 截圖並辨識文字（需要文字辨識模組） |
| **Shift+F4** | 截圖並直接複製文字 |
| **Enter** | 複製截圖 |
| **Ctrl+S** | 儲存截圖 |
| **Ctrl+T** | 把截圖貼到螢幕上 |
| **滑鼠中鍵** | 把截圖貼到螢幕上 |
| **Ctrl+O** | 辨識選取範圍裡的文字 |
| **Ctrl+Shift+C** | 直接複製選取範圍裡的文字 |
| **Ctrl+L** | 長截圖，捲動頁面自動拼接 |
| **Esc** | 結束編輯、取消選取或離開截圖 |
| **方向鍵**、**W A S D** | 把滑鼠或選取範圍移動一個像素，同時按住 Shift 移動十個 |
| **滾輪** | 截圖時換視窗範圍，貼圖時縮放 |
| **點兩下** | 關閉貼圖 |

## 自己編譯

裝好 [w64devkit](https://github.com/skeeto/w64devkit)（或其他 MinGW-w64），把它的 `bin` 資料夾加進 PATH，然後執行 `build.bat`，程式會產生在 `build` 資料夾裡。原始碼在 `src` 裡：要快的部分是組合語言檔案（`.S`），由 gcc 呼叫 GNU 組譯器組譯，其餘是 C 檔案（`.c`）。不連結 C 執行階段程式庫，只用到 Windows 內建的系統程式庫。

```powershell
.\build.bat
powershell.exe -NoProfile -File .\qa\run.ps1
```

## 授權

[MIT](../LICENSE)

## 第三方開源元件

snipwing 本身只用到 Windows 內建的系統程式庫。選用的文字辨識模組是他人的成果，原樣提供，並附帶它們的授權條款或其連結（在模組的 `ocr` 資料夾裡，也在[模組的發布頁](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)）：

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) 1.26.0，Copyright (c) Microsoft Corporation，MIT 授權
- ONNX Runtime 需要的 [Microsoft Visual C++](https://learn.microsoft.com/cpp/windows/redistributing-visual-cpp-files) 執行階段程式庫 14.51.36247（`msvcp140.dll`、`msvcp140_1.dll`、`vcruntime140.dll`、`vcruntime140_1.dll`），Copyright (c) Microsoft Corporation，不是開源軟體，依 Microsoft 的[授權條款](https://visualstudio.microsoft.com/license-terms/)轉散發
- [PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR) 的 PP-OCRv6 模型，Copyright (c) PaddlePaddle Authors，Apache 2.0 授權
- 模型的 ONNX 格式來自 [RapidOCR](https://github.com/RapidAI/RapidOCR)，Apache 2.0 授權
