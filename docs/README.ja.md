# snipwing

[xiaowenxiao/snipwing](https://github.com/xiaowenxiao/snipwing) · [MIT](../LICENSE) · Based on [sniplite v1.5.2](https://github.com/MrTangLuyao/sniplite/tree/v1.5.2)

[首页](../README.md) · [English](README.en.md) · [简体中文](README.zh-CN.md)

Windows 10 / 11 x64 用のスクリーンショット、注釈、ピン留め、文字認識ツール。

**F1** で範囲を選択します。図形や矢印の右下の三角からスタイルを選べます。注釈はクリックで再編集でき、重なり順のボタンはプロパティバーの末尾に固定されます。

![図形と矢印](../pics/annotate.png)

モザイク、ぼかし、消去はオフラインで動作します。消去は単純な背景向けです。選択範囲の OCR はこれらの矩形を除外します。スクロール撮影は注釈なしで画面を再取得します。

![モザイク、ぼかし、消去](../pics/privacy.png)

設定から OCR モジュールをインストールすると、端末内で文字を認識できます。

## 既定のショートカット

| キー | 動作 |
| --- | --- |
| **F1** | キャプチャ |
| **Shift+F1** | クイック撮影：マウスのある画面をそのままファイルに保存（保存先は設定で変更） |
| **F3** | コピーした画像や文字を画面にピン留め |
| **Shift+F3** | すべてのピンを隠す / 表示 |
| **F4** | キャプチャして文字を読み取る（文字認識モジュールが必要） |
| **Shift+F4** | キャプチャして文字をそのままコピー |
| **Enter** | キャプチャをコピー |
| **Ctrl+S** | キャプチャを保存 |
| **Ctrl+T** | キャプチャを画面にピン留め |
| **中クリック** | キャプチャを画面にピン留め |
| **Ctrl+O** | 選択範囲の文字を読み取る |
| **Ctrl+Shift+C** | 選択範囲の文字をそのままコピー |
| **Ctrl+L** | スクロールキャプチャ（スクロールすると自動でつなぎます） |
| **Esc** | 編集終了、選択解除、または撮影終了 |
| **矢印キー**、**W A S D** | カーソルまたは選択範囲を 1 ピクセル移動、Shift を押しながらで 10 ピクセル |
| **ホイール** | キャプチャ中は選択するウィンドウの範囲を変更、ピンでは拡大縮小 |
| **ダブルクリック** | ピンを閉じる |

## 自分でビルドする

[w64devkit](https://github.com/skeeto/w64devkit)（またはほかの MinGW-w64）をインストールし、その `bin` フォルダーを PATH に追加して `build.bat` を実行すると、`build` フォルダーにプログラムができます。ソースは `src` にあります。速さが必要な部分はアセンブリファイル（`.S`）で、gcc が GNU アセンブラーでアセンブルし、それ以外は C ファイル（`.c`）です。C ランタイムはリンクせず、Windows 標準のシステムライブラリだけを使います。

```powershell
.\build.bat
powershell.exe -NoProfile -File .\qa\run.ps1
```

## ライセンス

[MIT](../LICENSE)

## サードパーティのオープンソース

snipwing 本体は Windows 標準のシステムライブラリだけを使います。オプションの文字認識モジュールはほかの方々の成果物で、変更を加えず、ライセンスとともに配布しています（ライセンスまたはそのリンクは、モジュールの `ocr` フォルダーと[モジュールのリリースページ](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)にあります）。

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) 1.26.0、Copyright (c) Microsoft Corporation、MIT ライセンス
- ONNX Runtime が必要とする [Microsoft Visual C++](https://learn.microsoft.com/cpp/windows/redistributing-visual-cpp-files) ランタイム 14.51.36247（`msvcp140.dll`、`msvcp140_1.dll`、`vcruntime140.dll`、`vcruntime140_1.dll`）、Copyright (c) Microsoft Corporation、オープンソースではなく、Microsoft の[ライセンス条項](https://visualstudio.microsoft.com/license-terms/)に従って再頒布しています
- [PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR) の PP-OCRv6 モデル、Copyright (c) PaddlePaddle Authors、Apache License 2.0
- モデルの ONNX 形式は [RapidOCR](https://github.com/RapidAI/RapidOCR) によるもの、Apache License 2.0
