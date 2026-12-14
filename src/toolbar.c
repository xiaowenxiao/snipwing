/* The painter and hit testing use exactly the same wrapped rows. */
#include "draw.h"
#include "ov_layout.inc"

extern const int *tb_order;
extern int tb_count;
extern int bar_pad, bar_button, bar_icon, bar_separator, bar_gap;

typedef struct { int id; RECT rc; } Item;
_Static_assert(sizeof(Item) == ITEM_BYTES, "toolbar item layout");
_Static_assert(TB_ITEMS - 2 + 2 + 4 + 3 + 8 <= 40, "toolbar scratch buffers");

static int properties(int runs, int *ids)
{
    const int groups[][3] = {
        {PB_SHAPES, B_SHAPE_FIRST, 3},
        {PB_ARROWS, B_ARROW_FIRST, 4}, {PB_PRIVACY, B_PRIVACY_FIRST, 3},
        {PB_SIZES, B_SIZE, 3}, {PB_SPOT, B_SPOT_OPTIONS, 1}, {PB_COLORS, B_COLOR, 8},
        {PB_ORDER, B_FRONT, 2}
    };
    int n = 0;
    for (int i = 0; i < (int)COUNTOF(groups); i++) {
        if (!(runs & groups[i][0]))
            continue;
        if (n)
            ids[n++] = -1;
        for (int j = 0; j < groups[i][2]; j++)
            ids[n++] = groups[i][1] + j;
    }
    return n;
}

/* The corner is part of the tool, not an extra cell. Give its small
 * triangle a generous target while keeping the center a normal click. */
int toolbar_group_hit(const Item *item, int x, int y)
{
    int reach = (bar_button * 2 + 2) / 5;
    if (x >= item->rc.right - reach && y >= item->rc.bottom - reach)
        return item->id == B_GEOMETRY ? B_GEOMETRY_MENU : B_ARROW_MENU;
    return item->id;
}

void toolbar_group_icon(const Surf *s, const Item *item, int style, uint32_t color, int hover)
{
    bool shape = item->id == B_GEOMETRY;
    bool hot = hover == (shape ? B_GEOMETRY_MENU : B_ARROW_MENU);
    float u = bar_button / 30.f;
    float inset = (bar_button - bar_icon) * .5f - u;
    float x = item->rc.left + inset, y = item->rc.top + inset;
    if (shape)
        d_icon(s, IC_RECT + style - T_RECT, x, y, (float)bar_icon, color);
    else
        arrow_icon(s, style, x, y, bar_icon, color);

    float right = item->rc.right - 4*u, bottom = item->rc.bottom - 4*u;
    float side = (hot ? 7.f : 5.f)*u;
    float corner[] = {right-side, bottom, right, bottom-side, right, bottom};
    d_convex(s, corner, 3, color, 255);
}

static int flow(const int *ids, int n, RECT *box, Item *out)
{
    int start = box->left + bar_pad, x = start, y = box->top + bar_pad;
    int end = box->right - bar_pad, widest = start, space = 0, count = 0;
    for (int i = 0; i < n; i++) {
        int id = ids[i];
        if (id < 0) {
            space = bar_separator;
            continue;
        }
        int width = bar_button;
        int need = width;
        if (id == B_FRONT && end - start >= 2 * bar_button)
            need = 2 * bar_button; /* wrap the layer controls together */
        if (x > start && x + space + need > end) {
            x = start;
            y += bar_button;
            space = 0;
        }
        x += space;
        space = 0;
        if (out)
            out[count] = (Item){id, {x, y, x + width, y + bar_button}};
        count++;
        x += width;
        widest = MAXI(widest, x);
    }
    box->right = widest + bar_pad;
    box->bottom = y + bar_button + bar_pad;
    return count;
}

int tb_items(const unsigned char *v, Item *items)
{
    RECT main, props;
    memcpy(&main, v + VIS_TB, sizeof main);
    memcpy(&props, v + VIS_PB, sizeof props);
    if (rect_empty(&main))
        return 0;
    if (v[VIS_PB_RUNS] & PB_COMPACT) {
        items[0] = (Item){B_MORE, main};
        return 1;
    }
    int count = flow(tb_order, tb_count, &main, items);
    if (!rect_empty(&props)) {
        int ids[24], runs;
        memcpy(&runs, v + VIS_PB_RUNS, sizeof runs);
        int n = properties(runs, ids);
        count += flow(ids, n, &props, items + count);
    }
    return count;
}

void toolbar_place(unsigned char *v, const RECT *mon, const RECT *sel)
{
    int runs, ids[24];
    memcpy(&runs, v + VIS_PB_RUNS, sizeof runs);
    int n = properties(runs, ids);
    int x = MAXI(mon->left, sel->left), max_height = mon->bottom - mon->top;
    int minimum = 2 * bar_pad + bar_button;
    RECT main = {x, 0, mon->right, 0};
    RECT props = n ? main : (RECT){0};
    flow(tb_order, tb_count, &main, NULL);
    if (n)
        flow(ids, n, &props, NULL);
    int total = main.bottom + (n ? bar_gap + props.bottom : 0);
    if (mon->right - x < minimum || total > max_height) {
        /* Keep an accessible launcher instead of moving left of the capture. */
        v[VIS_PB_RUNS] |= PB_COMPACT;
        total = bar_button + 2 * bar_pad;
        main = (RECT){x, 0, MINI(mon->right, x + total), total};
        props = (RECT){0};
        n = 0;
    }
    int top = MAXI(mon->top, sel->bottom + bar_gap);
    if (top + total <= mon->bottom) {
        if (n)
            OffsetRect(&props, 0, top + main.bottom + bar_gap);
        OffsetRect(&main, 0, top);
    } else {
        int bottom = MINI(sel->top - bar_gap, mon->bottom);
        if (bottom - total < mon->top)
            bottom = CLAMPI(sel->bottom - bar_gap, mon->top + total, mon->bottom);
        if (n)
            OffsetRect(&props, 0, bottom - total);
        OffsetRect(&main, 0, bottom - main.bottom);
    }
    memcpy(v + VIS_TB, &main, sizeof main);
    memcpy(v + VIS_PB, &props, sizeof props);
}

/* Detach each DIB before Windows draws it. Checked state remains a native
 * menu checkmark, separate from the preview. */
int preview_menu(HWND owner, POINT client, const WCHAR **labels, const int *ids, int count, int checked, bool arrows)
{
    Img icons[4] = {0};
    if (count < 1 || count > (int)COUNTOF(icons))
        return 0;
    HMENU menu = CreatePopupMenu();
    if (!menu)
        return 0;
    ClientToScreen(owner, &client);
    int size = MAXI(18, (int)(22 * dpi_scale_at(client) + .5f));
    for (int i = 0; i < count; i++) {
        AppendMenuW(menu, MF_STRING | (ids[i] == checked ? MF_CHECKED : 0), ids[i], labels[i]);
        if (!img_create(&icons[i], size, size))
            continue;
        Surf surf = surf_img(&icons[i], 0, 0);
        d_fill(&surf, surf.clip, 0);
        if (arrows)
            arrow_icon(&surf, i, 2, 2, size-4, 0xffffff);
        else
            d_icon(&surf, ids[i]-T_RECT+IC_RECT, 2, 2, (float)(size-4), 0xffffff);
        /* Premultiplied alpha using the system menu text color. */
        COLORREF ink = GetSysColor(COLOR_MENUTEXT);
        for (int j = 0; j < size*size; j++) {
            unsigned a = surf.px[j] & 255;
            surf.px[j] = (a << 24) | (GetRValue(ink)*a/255 << 16) |
                         (GetGValue(ink)*a/255 << 8) | (GetBValue(ink)*a/255);
        }
        SelectObject(icons[i].dc, icons[i].old);
        MENUITEMINFOW mi = {sizeof mi};
        mi.fMask = MIIM_BITMAP;
        mi.hbmpItem = icons[i].bmp;
        SetMenuItemInfoW(menu, ids[i], FALSE, &mi);
    }
    int choice = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                client.x, client.y, 0, owner, NULL);
    DestroyMenu(menu);
    for (int i = 0; i < count; i++)
        if (icons[i].bmp)
            img_destroy(&icons[i]);
    return choice;
}

void more_icon(const Surf *s, const RECT *r, uint32_t color)
{
    float x = (r->left + r->right)*.5f, y = (r->top + r->bottom)*.5f;
    float step = MINI(r->right - r->left, bar_button) / 5.f;
    for (int i = -1; i <= 1; i++)
        d_disc(s, x + i*step, y, MAXI(.5f, step*.26f), color, 255);
}

extern const WCHAR *tip_text(int id, int tool);
int toolbar_more(HWND owner, POINT pt, const unsigned char *v)
{
    HMENU menu = CreatePopupMenu();
    if (!menu)
        return 0;
    int ids[24], n = properties(v[VIS_PB_RUNS], ids);
    uint64_t key;
    memcpy(&key, v + VIS_TB_KEY, sizeof key);
    int tool = (int)(key >> 35) & 15;
    for (int i = 0; i < tb_count + n; i++) {
        int id = i < tb_count ? tb_order[i] : ids[i-tb_count];
        if (i == tb_count || id < 0)
            AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
        if (id < 0)
            continue;
        if (id == B_GEOMETRY)
            id = B_GEOMETRY_MENU;
        else if (id == T_ARROW)
            id = B_ARROW_MENU;
        UINT flags = MF_STRING;
        if ((id == B_FRONT || id == B_BACK) && !(key & (1ULL << (id + 4))))
            flags |= MF_GRAYED;
        AppendMenuW(menu, flags, id, tip_text(id, tool));
    }
    ClientToScreen(owner, &pt);
    int choice = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                pt.x, pt.y, 0, owner, NULL);
    DestroyMenu(menu);
    return choice;
}
