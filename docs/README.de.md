# snipwing

[xiaowenxiao/snipwing](https://github.com/xiaowenxiao/snipwing) · [MIT](../LICENSE) · Based on [sniplite v1.5.2](https://github.com/MrTangLuyao/sniplite/tree/v1.5.2)

[首页](../README.md) · [English](README.en.md) · [简体中文](README.zh-CN.md)

Screenshots, Anmerkungen, angeheftete Bilder und lokale Texterkennung für Windows 10 / 11 x64.

Mit **F1** einen Bereich auswählen. Das kleine Dreieck an Formen und Pfeilen öffnet die Stilvorschau. Ein Klick wählt eine Anmerkung erneut aus. Die Ebenensteuerung bleibt am Ende der Eigenschaftsleiste.

![Formen und Pfeile](../pics/annotate.png)

Verpixeln, Weichzeichnen und Löschen funktionieren offline. Löschen eignet sich für einfache Hintergründe. Die OCR der Auswahl überspringt diese Bereiche. Scrollaufnahmen erfassen den Bildschirm erneut ohne Anmerkungen.

![Verpixeln, Weichzeichnen und Löschen](../pics/privacy.png)

Das optionale OCR-Modul lässt sich in den Einstellungen installieren. Die Erkennung läuft lokal.

## Standard-Tastenkürzel

| Taste | Funktion |
| --- | --- |
| **F1** | Aufnehmen |
| **Shift+F1** | Schnellaufnahme: der Bildschirm unter der Maus direkt in eine Datei (Ordner in den Einstellungen) |
| **F3** | Kopiertes Bild oder kopierten Text anheften |
| **Shift+F3** | Alle Pins aus- / einblenden |
| **F4** | Aufnehmen und Text erkennen (mit dem Texterkennungsmodul) |
| **Shift+F4** | Aufnehmen und Text kopieren |
| **Enter** | Aufnahme kopieren |
| **Ctrl+S** | Aufnahme speichern |
| **Ctrl+T** | Aufnahme anheften |
| **Mittelklick** | Aufnahme anheften |
| **Ctrl+O** | Text der Auswahl erkennen |
| **Ctrl+Shift+C** | Text der Auswahl kopieren |
| **Ctrl+L** | Scrollaufnahme: scrollen, sie wird zusammengesetzt |
| **Esc** | Bearbeitung beenden, Auswahl aufheben oder Aufnahme verlassen |
| **Pfeiltasten**, **W A S D** | Cursor oder Auswahl um 1 Pixel verschieben, mit Shift um 10 |
| **Mausrad** | Bei der Aufnahme: größeres oder kleineres Fenster wählen; auf einem Pin: zoomen |
| **Doppelklick** | Pin schließen |

## Selbst bauen

[w64devkit](https://github.com/skeeto/w64devkit) (oder ein anderes MinGW-w64) installieren, dessen Ordner `bin` in den PATH aufnehmen und `build.bat` ausführen; die Programme entstehen im Ordner `build`. Der Quelltext liegt in `src`: Die schnellen Teile sind Assemblerdateien (`.S`), die gcc mit dem GNU-Assembler übersetzt, der Rest ist C (`.c`). Es wird keine C-Laufzeitbibliothek gelinkt, nur die Systembibliotheken, die Windows mitbringt.

```powershell
.\build.bat
powershell.exe -NoProfile -File .\qa\run.ps1
```

## Lizenz

[MIT](../LICENSE)

## Open Source von Dritten

snipwing selbst nutzt nur die Systembibliotheken von Windows. Das optionale Texterkennungsmodul ist die Arbeit anderer und wird unverändert mit deren Lizenzen oder Links darauf weitergegeben (im Ordner `ocr` des Moduls und auf der [Seite des Moduls](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)):

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) 1.26.0, Copyright (c) Microsoft Corporation, MIT-Lizenz
- Die von ONNX Runtime benötigten Laufzeitbibliotheken von [Microsoft Visual C++](https://learn.microsoft.com/cpp/windows/redistributing-visual-cpp-files) 14.51.36247 (`msvcp140.dll`, `msvcp140_1.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`), Copyright (c) Microsoft Corporation, nicht Open Source: weitergegeben unter den [Lizenzbedingungen](https://visualstudio.microsoft.com/license-terms/) von Microsoft
- Die PP-OCRv6-Modelle von [PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR), Copyright (c) PaddlePaddle Authors, Apache-Lizenz 2.0
- Ihre ONNX-Fassung stammt von [RapidOCR](https://github.com/RapidAI/RapidOCR), Apache-Lizenz 2.0
