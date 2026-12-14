# snipwing

[xiaowenxiao/snipwing](https://github.com/xiaowenxiao/snipwing) · [MIT](../LICENSE) · Based on [sniplite v1.5.2](https://github.com/MrTangLuyao/sniplite/tree/v1.5.2)

[首页](../README.md) · [English](README.en.md) · [简体中文](README.zh-CN.md)

Windows 10 / 11 x64용 화면 캡처, 주석, 고정 및 로컬 문자 인식 도구입니다.

**F1** 키로 영역을 선택합니다. 도형이나 화살표 오른쪽 아래의 삼각형을 누르면 스타일을 미리 볼 수 있습니다. 주석을 클릭해 다시 편집할 수 있으며 순서 변경 버튼은 속성 표시줄 끝에 고정됩니다.

![도형 및 화살표](../pics/annotate.png)

모자이크, 흐림, 지우기는 오프라인으로 동작합니다. 지우기는 단순한 배경에 적합합니다. 선택 영역 OCR은 가려진 사각형을 제외합니다. 스크롤 캡처는 주석 없이 화면을 다시 캡처합니다.

![모자이크, 흐림, 지우기](../pics/privacy.png)

설정에서 OCR 모듈을 설치하면 로컬에서 문자를 인식합니다.

## 기본 단축키

| 키 | 동작 |
| --- | --- |
| **F1** | 캡처 |
| **Shift+F1** | 빠른 캡처: 마우스가 있는 화면을 바로 파일로 저장 (저장 위치는 설정에서 지정) |
| **F3** | 복사한 이미지나 텍스트를 화면에 고정 |
| **Shift+F3** | 고정 이미지 모두 숨기기 / 표시 |
| **F4** | 캡처하고 텍스트 인식 (텍스트 인식 모듈 필요) |
| **Shift+F4** | 캡처하고 텍스트 바로 복사 |
| **Enter** | 캡처 복사 |
| **Ctrl+S** | 캡처 저장 |
| **Ctrl+T** | 캡처를 화면에 고정 |
| **가운데 클릭** | 캡처를 화면에 고정 |
| **Ctrl+O** | 선택 영역의 텍스트 인식 |
| **Ctrl+Shift+C** | 선택 영역의 텍스트 바로 복사 |
| **Ctrl+L** | 스크롤 캡처 (스크롤하면 자동으로 이어 붙임) |
| **Esc** | 편집 종료, 선택 해제 또는 캡처 종료 |
| **방향키**, **W A S D** | 커서나 선택 영역을 1픽셀 이동, Shift를 누른 채로는 10픽셀 |
| **휠** | 캡처 중에는 선택할 창 범위 변경, 고정 이미지에서는 확대/축소 |
| **더블클릭** | 고정 이미지 닫기 |

## 직접 빌드하기

[w64devkit](https://github.com/skeeto/w64devkit)(또는 다른 MinGW-w64)을 설치하고 `bin` 폴더를 PATH에 추가한 뒤 `build.bat`을 실행하면 `build` 폴더에 프로그램이 만들어집니다. 소스는 `src`에 있습니다. 빨라야 하는 부분은 어셈블리 파일(`.S`)이며 gcc가 GNU 어셈블러로 어셈블하고, 나머지는 C 파일(`.c`)입니다. C 런타임은 링크하지 않고 Windows에 기본으로 들어 있는 시스템 라이브러리만 씁니다.

```powershell
.\build.bat
powershell.exe -NoProfile -File .\qa\run.ps1
```

## 라이선스

[MIT](../LICENSE)

## 서드파티 오픈 소스

snipwing 자체는 Windows에 기본으로 들어 있는 시스템 라이브러리만 씁니다. 선택 사항인 텍스트 인식 모듈은 다른 분들의 작업물이며, 수정 없이 라이선스와 함께 제공합니다(라이선스 또는 그 링크는 모듈의 `ocr` 폴더와 [모듈 릴리스 페이지](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)에 있습니다).

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) 1.26.0, Copyright (c) Microsoft Corporation, MIT 라이선스
- ONNX Runtime에 필요한 [Microsoft Visual C++](https://learn.microsoft.com/cpp/windows/redistributing-visual-cpp-files) 런타임 14.51.36247(`msvcp140.dll`, `msvcp140_1.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`), Copyright (c) Microsoft Corporation, 오픈 소스가 아니며 Microsoft의 [라이선스 조건](https://visualstudio.microsoft.com/license-terms/)에 따라 재배포
- [PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR)의 PP-OCRv6 모델, Copyright (c) PaddlePaddle Authors, Apache License 2.0
- 모델의 ONNX 형식은 [RapidOCR](https://github.com/RapidAI/RapidOCR)에서 제공, Apache License 2.0
