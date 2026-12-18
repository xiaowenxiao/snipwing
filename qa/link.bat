@echo off
setlocal
set "PATH=%CD%\build\toolchain\bin;%PATH%"
set CF=-Isrc -Ires -include build/build_stamp.h -std=c11 -Os -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers ^
 -D_WIN32_WINNT=0x0A00 -DWINVER=0x0A00 -fno-math-errno -ffunction-sections -fdata-sections -fno-ident
set LDFLAGS=-nostdlib -nostartfiles -e start -s -Wl,--gc-sections -Wl,--nxcompat -Wl,--dynamicbase ^
 -Wl,--high-entropy-va
gcc %CF% -Wl,--subsystem,windows -o build\qa\interaction-test.exe src\start.S build\qa\qa_main.c src\ov_base.S src\ov_edit.S ^
 src\ov_paint.S build\qa\qa_show.S src\ov_input.S src\present.S src\shot.S src\draw.S src\arrow.c qa\menus.c src\spotlight.c src\privacy.c src\pin.c src\image.S ^
 src\config.c qa\settings-test.c src\update.c src\sha256.c src\uninstall.c src\util.c src\ipc.c src\lang.c src\crt.c ^
 src\ocr.c build\qa\qa_ocr.c src\ocr_table.c src\ocr_get.c qa\qa_scroll.c src\snap.c build\snipz.res ^
 qa\overlay-test.c -Wl,--wrap=ocr_panel -Wl,--wrap=ocr_copy -Wl,--wrap=wWinMain -Wl,--wrap=refresh -Wl,--wrap=spotlight_menu -Wl,--wrap=privacy_menu -Wl,--wrap=save_dialog -Wl,--wrap=clip_put_image -Wl,--wrap=also_save %LDFLAGS% -lkernel32 -luser32 -lgdi32 -ldwmapi -limm32 -luuid -lgcc
