# snipwing

[xiaowenxiao/snipwing](https://github.com/xiaowenxiao/snipwing) · [MIT](../LICENSE) · Based on [sniplite v1.5.2](https://github.com/MrTangLuyao/sniplite/tree/v1.5.2)

[首页](../README.md) · [English](README.en.md) · [简体中文](README.zh-CN.md)

Capturas, anotaciones, imágenes fijadas y reconocimiento de texto local en Windows 10 / 11 x64.

Pulsa **F1** para seleccionar un área. El triángulo de las formas y flechas muestra los estilos. Haz clic en una anotación para editarla. Los controles de capas permanecen al final de la barra de propiedades.

![Formas y flechas](../pics/annotate.png)

El mosaico, el desenfoque y el borrado funcionan sin conexión. El borrado es adecuado para fondos sencillos. El OCR de la selección omite estos rectángulos. La captura con desplazamiento vuelve a capturar la pantalla sin anotaciones.

![Mosaico, desenfoque y borrado](../pics/privacy.png)

Instala el módulo OCR opcional en Ajustes. El reconocimiento se realiza en tu equipo.

## Atajos predeterminados

| Tecla | Qué hace |
| --- | --- |
| **F1** | Capturar |
| **Shift+F1** | Captura rápida: la pantalla donde está el ratón, directamente a un archivo (la carpeta se elige en los ajustes) |
| **F3** | Fijar en pantalla la imagen o el texto copiado |
| **Shift+F3** | Ocultar / mostrar todas las imágenes fijadas |
| **F4** | Capturar y leer el texto (con el módulo de reconocimiento de texto) |
| **Shift+F4** | Capturar y copiar el texto |
| **Enter** | Copiar la captura |
| **Ctrl+S** | Guardar la captura |
| **Ctrl+T** | Fijar la captura en pantalla |
| **Clic central** | Fijar la captura en pantalla |
| **Ctrl+O** | Reconocer el texto de la selección |
| **Ctrl+Shift+C** | Copiar el texto de la selección |
| **Ctrl+L** | Captura con desplazamiento: desplaza y se une sola |
| **Esc** | Finalizar la edición, deseleccionar o salir de la captura |
| **Flechas**, **W A S D** | Mover el cursor o la selección un píxel; con Shift, diez |
| **Rueda** | Al capturar: elegir una ventana mayor o menor; sobre una imagen fijada: zoom |
| **Doble clic** | Cerrar una imagen fijada |

## Compilarlo tú mismo

Instala [w64devkit](https://github.com/skeeto/w64devkit) (u otro MinGW-w64), añade su carpeta `bin` al PATH y ejecuta `build.bat`; los programas aparecen en la carpeta `build`. El código está en `src`: las partes rápidas son archivos en ensamblador (`.S`), ensamblados por gcc con el ensamblador de GNU, y el resto es C (`.c`). No se enlaza el runtime de C, solo las bibliotecas del sistema que trae Windows.

```powershell
.\build.bat
powershell.exe -NoProfile -File .\qa\run.ps1
```

## Licencia

[MIT](../LICENSE)

## Software libre de terceros

snipwing en sí solo usa las bibliotecas del sistema de Windows. El módulo opcional de reconocimiento de texto es obra de otros y se distribuye sin cambios, con sus licencias o enlaces a ellas (en la carpeta `ocr` del módulo y en la [página del módulo](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)):

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) 1.26.0, Copyright (c) Microsoft Corporation, licencia MIT
- El runtime de [Microsoft Visual C++](https://learn.microsoft.com/cpp/windows/redistributing-visual-cpp-files) 14.51.36247 que ONNX Runtime necesita (`msvcp140.dll`, `msvcp140_1.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`), Copyright (c) Microsoft Corporation, no es de código abierto: se redistribuye según los [términos de licencia](https://visualstudio.microsoft.com/license-terms/) de Microsoft
- Los modelos PP-OCRv6 de [PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR), Copyright (c) PaddlePaddle Authors, licencia Apache 2.0
- Su versión ONNX procede de [RapidOCR](https://github.com/RapidAI/RapidOCR), licencia Apache 2.0
