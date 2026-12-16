/* Exercise the real hidden preference pages, isolated from any running snipz.
 * No desktop input, update installation, tray IPC or user settings. */
#include "common.h"
static int confirmations;
static int WINAPI qa_confirm(HWND owner, LPCWSTR body, LPCWSTR title, UINT flags)
{
    if ((flags & MB_YESNO) && wcsstr(body, L"SHA-256")) confirmations++;
    return IDNO;
}
#define ipc_find() ((HWND)NULL)
#define MessageBoxW qa_confirm
#include "../src/settings.c"

static bool contains(HWND page, int id, const WCHAR *needle)
{
    WCHAR text[512];
    GetDlgItemTextW(page, id, text, COUNTOF(text));
    return wcsstr(text, needle) != NULL;
}

/* Compare the actual STATIC control after several messages with a clean paint.
 * Reading its caption alone misses ghost glyphs left by a transparent brush. */
static bool feedback_repaint(HWND page)
{
    HWND label = GetDlgItem(page, IDC_HK_FEEDBACK);
    RECT r;
    Img reused = {0}, clean = {0};
    if (!GetClientRect(label, &r) || r.right < 1 || r.bottom < 1 ||
        !img_create(&reused, r.right, r.bottom) || !img_create(&clean, r.right, r.bottom))
        return false;
    FillRect(reused.dc, &r, GetSysColorBrush(COLOR_WINDOW));
    FillRect(clean.dc, &r, GetSysColorBrush(COLOR_WINDOW));
    hk_feedback(T(H_MISSED), true);
    SendMessageW(label, WM_PRINTCLIENT, (WPARAM)reused.dc, PRF_CLIENT);
    GdiFlush();
    int bytes = r.right * r.bottom * 4;
    bool drew = memcmp(reused.px, clean.px, bytes) != 0;
    hk_feedback(T(H_ALTERNATIVE), true);
    SendMessageW(label, WM_PRINTCLIENT, (WPARAM)reused.dc, PRF_CLIENT);
    hk_feedback(T(H_GUIDE), false);
    SendMessageW(label, WM_PRINTCLIENT, (WPARAM)reused.dc, PRF_CLIENT);
    SendMessageW(label, WM_PRINTCLIENT, (WPARAM)clean.dc, PRF_CLIENT);
    GdiFlush();
    bool equal = !memcmp(reused.px, clean.px, bytes);
    img_destroy(&reused);
    img_destroy(&clean);
    return drew && equal;
}

int settings_tests(HINSTANCE inst)
{
    helper_init(inst);
    config_defaults(&S.cfg);
    S.dlg = CreateWindowW(L"STATIC", L"QA", WS_POPUP, 0, 0, 800, 800, NULL, NULL, inst, NULL);
    HWND page = S.page[PG_HOTKEYS] = lang_dialog_create(inst, IDD_PAGE_HOTKEYS, S.dlg, page_proc);
    HWND u = S.page[PG_UPDATE] = lang_dialog_create(inst, IDD_PAGE_UPDATE, S.dlg, page_proc);
    if (!page || !u || !GetDlgItem(page, IDC_HK_STATE8) || !GetDlgItem(u, IDC_U_BAR)) return 213;

    if (!feedback_repaint(page)) return 232;
    UINT mod = MOD_CONTROL | MOD_SHIFT;
    bool alternative = hk_available(MOD_CONTROL | MOD_ALT, 'C');
    if (suggest_copy_key(HK_LOCAL_COPY, mod, 'C') != alternative) return 227;
    S.cfg.vk[HK_OCR] = 'C';
    S.cfg.mod[HK_OCR] = MOD_CONTROL | MOD_ALT;
    if (suggest_copy_key(HK_LOCAL_COPY, mod, 'C')) return 228;
    config_defaults(&S.cfg);
    if (!hk_available(mod, 'C')) {
        hk_refresh();
        if (S.state[HK_LOCAL_COPY] || !S.hk_warning) return 229;
        if (alternative && S.state[HK_LOCAL_OCR] && !contains(page, IDC_HK_FEEDBACK, L"Ctrl+Alt+C")) return 230;
    }
    UINT vk = VK_F23;
    while (vk >= VK_F13 && !RegisterHotKey(NULL, 51, mod, vk)) vk--;
    if (vk < VK_F13) return 214;
    S.cfg.vk[HK_LOCAL_COPY] = vk;
    show_hotkeys();
    hk_refresh();
    if (S.state[HK_LOCAL_COPY] || !S.hk_warning) return 215;
    UnregisterHotKey(NULL, 51);
    hk_refresh();
    if (S.state[HK_LOCAL_COPY] != 1 || !RegisterHotKey(NULL, 51, mod, vk)) return 216;

    HWND field = GetDlgItem(page, IDC_HK_FIELD7);
    HkField *f = (HkField *)GetWindowLongPtrW(field, GWLP_USERDATA);
    if (!f) return 217;
    hk_record(field, f, true);
    SendMessageW(field, WM_TIMER, 1, 0);
    if (!f->rec || !contains(page, IDC_HK_FEEDBACK, T(H_MISSED))) return 218;
    /* Simulate a key-down intercepted by another app, leaving just a key-up. */
    hk_feedback(T(H_GUIDE), false);
    SendMessageW(field, WM_KEYUP, 'C', 0);
    if (!S.hk_warning || !f->rec) return 219;
    S.cfg.vk[HK_LOCAL_COPY] = 0;
    f->vk = vk;
    f->mod = mod;
    hk_record(field, f, false);
    if (f->vk != 'C' || f->mod != MOD_SHIFT || S.cfg.vk[HK_LOCAL_OCR] != 'C' || !S.hk_warning) return 220;
    UnregisterHotKey(NULL, 51);
    if (hotkey_conflict(HK_LOCAL_COPY, mod, vk) || !hotkey_conflict(HK_LOCAL_COPY, MOD_SHIFT, 'C')) return 221;

    lstrcpyW(g_upd.tag, L"v26.1216.64759");
    upd_checked(UPD_NEWER);
    if (!contains(u, IDC_U_STATUS, g_upd.tag) || !contains(u, IDC_U_TIME, T(U_CHECKED_AT))) return 222;
    S.busy = true;
    upd_fetched(true);
    if (confirmations != 1 || S.busy || S.installing || !IsWindowEnabled(GetDlgItem(u, IDC_U_INSTALL))) return 223;
    upd_checked(UPD_ERROR);
    if (!contains(u, IDC_U_STATUS, T(U_NOT_READY)) || !contains(u, IDC_U_CHECK, T(U_RETRY))) return 224;
    g_upd.tag[0] = 0;
    upd_checked(UPD_ERROR);
    if (!contains(u, IDC_U_STATUS, T(U_NET_FAILED))) return 225;
    lstrcpyW(g_upd.tag, SNIPZ_VERSION);
    upd_checked(UPD_LATEST);
    if (!contains(u, IDC_U_STATUS, T(U_LATEST)) || IsWindowEnabled(GetDlgItem(u, IDC_U_INSTALL))) return 226;
    DestroyWindow(S.dlg);
    return 0;
}
