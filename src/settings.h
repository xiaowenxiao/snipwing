/* Preferences window. Runs as `snipz.exe --settings` so its DLLs (comctl32,
 * COM, shell) never load into the background process. */
#pragma once
#include "common.h"

/* Window properties that mark the two dialogs for ipc_find_dialog. */
#define SETTINGS_MARK L"snipz.settings"
#define SHORTCUTS_MARK L"snipz.shortcuts"

int settings_main(HINSTANCE inst, const WCHAR *page); /* `snipz.exe --settings [update|ocr]` */
/* main.c, in the background program: open that window; page: NULL, "update" or "ocr". */
bool settings_open(const WCHAR *page);
int shortcuts_main(HINSTANCE inst); /* `snipz.exe --shortcuts`: the short shortcut list */
