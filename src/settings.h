/* Preferences window. Runs as `snipwing.exe --settings` so its DLLs (comctl32,
 * COM, shell) never load into the background process. */
#pragma once
#include "common.h"

/* Window properties that mark the two dialogs for ipc_find_dialog. */
#define SETTINGS_MARK L"snipwing.settings"
#define SHORTCUTS_MARK L"snipwing.shortcuts"

int settings_main(HINSTANCE inst, const WCHAR *page); /* `snipwing.exe --settings [update|ocr]` */
/* main.c, in the background program: open that window; page: NULL, "update" or "ocr". */
bool settings_open(const WCHAR *page);
int shortcuts_main(HINSTANCE inst); /* `snipwing.exe --shortcuts`: the short shortcut list */
