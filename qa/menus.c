/* Verify real native menu contents before the modal tracking loop. */
#include "draw.h"

int expected_checks, menu_result, menu_error, menu_count;
static int inspect_menu(HMENU menu)
{
    int n = GetMenuItemCount(menu), checked = 0;
    menu_count++;
    if (n != 3 && n != 4)
        menu_error = 94;
    for (int i = 0; i < n; i++) {
        MENUITEMINFOW info = {sizeof info};
        info.fMask = MIIM_BITMAP | MIIM_STATE | MIIM_ID;
        BITMAP bmp;
        if (!GetMenuItemInfoW(menu, i, TRUE, &info) || !info.hbmpItem ||
            !GetObjectW(info.hbmpItem, sizeof bmp, &bmp) || !bmp.bmBits) {
            menu_error = 95;
            return 0;
        }
        int visible = 0;
        for (int j = 0; j < bmp.bmWidth * bmp.bmHeight; j++)
            if (((uint32_t *)bmp.bmBits)[j] >> 24)
                visible++;
        if (!visible)
            menu_error = 96;
        if (info.fState & MFS_CHECKED)
            checked = info.wID;
    }
    if (checked != expected_checks)
        menu_error = 97;
    return menu_result;
}

#define TrackPopupMenu(menu, ...) inspect_menu(menu)
#include "toolbar.c"
