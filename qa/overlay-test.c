#include <stddef.h>
#include "draw.h"
#include "image.h"
#include "ov_layout.inc"

extern unsigned char O[];
extern void choose_privacy_mode(POINT p);
extern void on_rbutton_up(POINT p);
extern void begin_grab(int code, POINT p);
extern void grab_update(POINT p);
extern void end_grab(void);
extern void act_drop(void);
extern void begin_draw(POINT p);
extern void end_draw(void);
extern void pick_set(int i);
extern void pick_clear(void);
extern void undo(void);
extern void redo(void);
extern bool output_image(Img *out);

#include "ocr.h"
#include "config.h"
extern void finish(int);
extern int scroll_tests(void);
int save_mode,warnings,shown,closed,clip_ok,auto_saved;
UINT flags;int answer=IDNO;
int WINAPI qa_message(HWND a,LPCWSTR b,LPCWSTR c,UINT d){warnings++;flags=d;return answer;}
void qa_show(void){shown++;}
void qa_cancel(void){closed++;}
void __wrap_also_save(const uint32_t *p,int w,int h){auto_saved++;}
bool __wrap_clip_put_image(HWND o,const uint32_t *p,int s,int w,int h){return clip_ok;}
bool __wrap_save_dialog(WCHAR *path,int cap){
    if(save_mode<0)return false;
    lstrcpynW(path,save_mode==2?L"build\\qa\\long.png":save_mode?L"build\\qa\\retry.png":L"build\\qa\\missing-folder\\out.png",cap);
    return true;
}
extern void annotation_start(void);
extern void annotation_settings_load(void);
extern void update_scale(void);
extern void place_toolbar(void *);
extern int tb_items(void *, void *);
extern int tb_hit(POINT);
extern void draw_toolbar(const Surf *, RECT, void *);
extern void on_button(int);
extern void on_wheel(int);
extern void on_key(int, LPARAM);
extern int prop_privacy_mode(void);
extern int prop_arrow_style(void);
void __wrap_refresh(void) {}
static int selection;
static int checked_mode;
int __wrap_privacy_menu(HWND owner, POINT p, int mode)
{
    (void)owner;
    (void)p;
    checked_mode = mode;
    return selection;
}

enum { W = 960, H = 540 };
static uint32_t pixels[W * H];
static uint32_t expected[W * H];

static void put_int(size_t off, int value) { memcpy(O + off, &value, sizeof(value)); }

static int get_int(size_t off)
{
    int value;
    memcpy(&value, O + off, sizeof(value));
    return value;
}

static void apply(int mode, RECT r)
{
    selection = mode;
    choose_privacy_mode((POINT){0, 0});
    begin_draw((POINT){r.left, r.top});
    POINT *points;
    memcpy(&points, O + OV_ACT + AN_PT, sizeof(points));
    points[1] = (POINT){r.right - 1, r.bottom - 1};
    end_draw();
    pick_clear();
}

static bool verify(Img *out, const RECT *boxes, int erase_mode)
{
    memcpy(expected, pixels, sizeof(expected));
    Surf target = {expected, W, 0, 0, {0, 0, W, H}};
    d_privacy(&target, &target, boxes[0], 6, PRIVACY_MOSAIC);
    d_privacy(&target, &target, boxes[1], 6, PRIVACY_BLUR);
    d_privacy(&target, &target, boxes[2], 6, erase_mode);
    if (!output_image(out) || out->w != W || out->h != H)
        return false;
    for (int i = 0; i < W * H; i++)
        if ((out->px[i] & 0xffffff) != (expected[i] & 0xffffff))
            return false;
    return true;
}

/* Virtual desktop coordinates are relative to the top-left of the capture. */
/* Compare all button hit boxes, including the layer pair at the end. */
static bool layer_layout(int enabled, bool baseline)
{
    struct Button { int id; RECT rect; };
    static struct Button saved[40];
    static int saved_count;
    struct Button items[40];
    unsigned char *v = O + OV_VIS;
    memset(v, 0, VIS_BYTES);
    place_toolbar(v);
    int n = tb_items(v, items);
    uint64_t key;
    memcpy(&key, v + VIS_TB_KEY, sizeof key);
    if (n < 2 || items[n-2].id != B_FRONT || items[n-1].id != B_BACK ||
        ((key >> (B_FRONT + 4)) & 3) != (unsigned)enabled)
        return false;
    if (baseline) {
        saved_count = n;
        memcpy(saved, items, n * sizeof(*items));
    }
    return n == saved_count && !memcmp(saved, items, n * sizeof(*items));
}

static int layer_tests(void)
{
    RECT sel = {40,25,265,200};
    memcpy(O + OV_SEL, &sel, sizeof sel);
    pick_clear();
    on_button(B_SHAPE_FIRST);
    if (!layer_layout(0, true)) return 101;
    int previous = get_int(OV_NOPS);
    on_button(B_FRONT);
    if (get_int(OV_NOPS) != previous) return 102;
    for (int i = 0; i < 3; i++) {
        pick_clear();
        begin_draw((POINT){60+i*10,50});
        if (!layer_layout(0, false)) return 103;
        POINT *points;
        memcpy(&points, O + OV_ACT + AN_PT, sizeof points);
        points[1] = (POINT){160+i*10,100};
        end_draw();
        if (!layer_layout(2, false)) return 104;
    }
    int top = get_int(OV_NANN)-1;
    pick_set(top-1);
    if (!layer_layout(3, false)) return 105;
    begin_grab(EDGE_R, (POINT){170,70});
    if (!layer_layout(0, false)) return 106;
    grab_update((POINT){177,70});
    if (!layer_layout(0, false)) return 107;
    end_grab();
    if (!layer_layout(3, false)) return 108;
    on_button(B_BACK);
    if (get_int(OV_PICK) != 0 || !layer_layout(1, false)) return 109;
    previous = get_int(OV_NOPS);
    on_button(B_BACK);
    if (get_int(OV_NOPS) != previous) return 110;
    on_button(B_FRONT);
    if (get_int(OV_PICK) != top || !layer_layout(2, false)) return 111;
    pick_clear();
    if (!layer_layout(0, false)) return 112;
    O[OV_TE_ON] = 1;
    on_button(B_BACK);
    if (!O[OV_TE_ON]) return 113;
    O[OV_TE_ON] = 0;
    return 0;
}

extern void qa_set_config(const Config *cfg);
extern const WCHAR *tip_text(int, int);
static int panels, copies;
void __wrap_ocr_panel(void) { panels++; }
bool __wrap_ocr_copy(void) { copies++; return false; }

static int shortcut_tests(void)
{
    Config cfg;
    WCHAR path[MAX_PATH];
    config_path(path, MAX_PATH);
    // The isolated QA executable has its own ini beside it.
    if (!WritePrivateProfileStringW(L"snipz", NULL, NULL, path) ||
        !WritePrivateProfileStringW(L"snipz", L"ocr_hotkey", L"F4", path) ||
        !WritePrivateProfileStringW(L"snipz", L"ocr_copy_hotkey", L"Ctrl+Shift+3", path) ||
        !WritePrivateProfileStringW(L"snipz", L"hotkey", L"F8", path) || !config_load(&cfg))
        return 201;
    if (cfg.vk[HK_OCR] || cfg.vk[HK_OCRCOPY] || cfg.vk[HK_CAPTURE] != VK_F8 ||
        cfg.vk[HK_LOCAL_OCR] != 'C' || cfg.vk[HK_LOCAL_COPY] != 'C') return 202;
    config_defaults(&cfg);
    if (cfg.vk[HK_OCR] || cfg.vk[HK_OCRCOPY] || cfg.vk[HK_LOCAL_OCR] != 'C' ||
        cfg.mod[HK_LOCAL_OCR] != MOD_SHIFT || cfg.vk[HK_LOCAL_COPY] != 'C' ||
        cfg.mod[HK_LOCAL_COPY] != (MOD_CONTROL | MOD_SHIFT)) return 203;
    qa_set_config(&cfg);
    BYTE keys[256] = {0}, old[256];
    if (!GetKeyboardState(old)) return 204;
    put_int(OV_DRAG, DR_NONE);
    put_int(OV_PHASE, PH_SELECT);
    O[OV_LDOWN] = O[OV_HAS_ACT] = O[OV_TE_ON] = 0;
    for (int ctrl = 0; ctrl <= 1; ctrl++) {
        keys[VK_SHIFT] = 128;
        keys[VK_CONTROL] = ctrl ? 128 : 0;
        if (!SetKeyboardState(keys)) return 205;
        put_int(OV_PHASE, PH_SELECT);
        on_key('C', 0);
        put_int(OV_PHASE, PH_EDIT);
        put_int(OV_DRAG, DR_DRAW);
        on_key('C', 0);
        put_int(OV_DRAG, DR_NONE);
        O[OV_TE_ON] = 1;
        on_key('C', 0);
        O[OV_TE_ON] = 0;
        on_key('C', 1u << 30);
        if (panels != ctrl || copies) return 206;
        if (local_ocr_key('C', 0, true) != ctrl + 1) return 207;
        on_key('C', 0);
    }
    if (panels != 1 || copies != 1) return 208;
    cfg.mod[HK_LOCAL_COPY] = MOD_CONTROL | MOD_ALT;
    qa_set_config(&cfg);
    keys[VK_SHIFT] = 0;
    keys[VK_MENU] = 128;
    SetKeyboardState(keys);
    on_key('C', 0);
    if (panels != 1 || copies != 2) return 231;
    keys[VK_MENU] = 0;
    keys[VK_SHIFT] = 128;
    SetKeyboardState(keys);
    cfg.vk[HK_OCR] = VK_F6;
    cfg.vk[HK_LOCAL_OCR] = VK_F4;
    cfg.mod[HK_LOCAL_OCR] = 0;
    cfg.vk[HK_LOCAL_COPY] = cfg.mod[HK_LOCAL_COPY] = 0;
    if (!config_save(&cfg) || !config_load(&cfg) || cfg.vk[HK_OCR] != VK_F6 ||
        cfg.vk[HK_LOCAL_COPY] || cfg.vk[HK_LOCAL_OCR] != VK_F4) return 209;
    qa_set_config(&cfg);
    on_key('C', 0);
    keys[VK_SHIFT] = 0;
    SetKeyboardState(keys);
    on_key('O', 0);
    keys[VK_CONTROL] = 0;
    SetKeyboardState(keys);
    on_key(VK_F4, 0);
    SetKeyboardState(old);
    if (panels != 2 || copies != 2 || closed != 3) return 210;
    const WCHAR *tip = tip_text(B_OCR, 0);
    if (lstrlenW(tip) < 2 || lstrcmpW(tip + lstrlenW(tip) - 2, L"F4")) return 211;
    config_defaults(&cfg);
    qa_set_config(&cfg);
    return config_save(&cfg) ? 0 : 212;
}

static int interaction_tests(void)
{
    Config cfg;
    config_defaults(&cfg);
    if (cfg.disable_wheel || !cfg.auto_update) return 55;
    cfg.auto_update = false;
    if (!config_save(&cfg) || !config_load(&cfg) || cfg.auto_update) return 81;
    cfg.auto_update = true;
    cfg.disable_wheel = true;
    if (!config_save(&cfg) || !config_load(&cfg) || !cfg.disable_wheel || !cfg.auto_update) return 56;
    O[OV_DISABLE_WHEEL] = cfg.disable_wheel;
    put_int(OV_SIZE_IDX, 0);
    on_wheel(120);
    if (get_int(OV_SIZE_IDX) != 0) return 57;
    O[OV_DISABLE_WHEEL] = 0;
    on_wheel(120);
    if (get_int(OV_SIZE_IDX) != 1) return 58;
    pick_set(2);
    int old = get_int(OV_NOPS);
    on_button(B_PRIVACY_FIRST + PRIVACY_ERASE);
    if (get_int(OV_PICK) != 2 || prop_privacy_mode() != PRIVACY_ERASE || get_int(OV_NOPS) != old + 1)
        return 60;
    on_wheel(120);
    on_button(B_PRIVACY_FIRST + PRIVACY_ERASE);
    if (get_int(OV_NOPS) != old + 1)
        return 61;
    on_key(VK_ESCAPE, 0);
    if (!O[OV_ACTIVE] || get_int(OV_PICK) != -1)
        return 62;
    undo();
    pick_set(2);
    if (prop_privacy_mode() != PRIVACY_BLUR)
        return 63;
    pick_clear();
    redo();
    pick_set(2);
    if (prop_privacy_mode() != PRIVACY_ERASE)
        return 64;
    on_button(T_MOSAIC);
    if (get_int(OV_PICK) != -1 || get_int(OV_TOOL) != T_MOSAIC) return 68;
    on_button(T_MOSAIC);
    if (get_int(OV_TOOL) != T_NONE) return 69;
    annotation_settings_load();
    if (get_int(OV_LAST_PRIVACY_MODE) != PRIVACY_ERASE)
        return 65;
    for (int i = 0; i < 4; i++) {
        O[OV_REMEMBER_TOOLBAR] = i & 1;
        O[OV_REMEMBER_TOOL] = (i >> 1);
        put_int(OV_LAST_TOOL, T_ELLIPSE);
        put_int(OV_LAST_GEOMETRY_TOOL, T_SPOT);
        annotation_start();
        if (get_int(OV_GEOMETRY_TOOL) != (i & 2 ? T_ELLIPSE : i & 1 ? T_SPOT : T_RECT))
            return 66;
        put_int(OV_LAST_TOOL, T_MOSAIC);
        annotation_start();
        if (get_int(OV_TOOL) != (i & 2 ? T_MOSAIC : T_NONE) ||
            get_int(OV_PRIVACY_MODE) != (i ? PRIVACY_ERASE : PRIVACY_MOSAIC))
            return 67;
    }
    return 0;
}

static bool group_hits(int id, RECT r)
{
    int menu = id == B_GEOMETRY ? B_GEOMETRY_MENU : B_ARROW_MENU;
    int dx = (r.right-r.left)/4, dy = (r.bottom-r.top)/4;
    return tb_hit((POINT){r.right-dx, r.bottom-dy}) == menu &&
           tb_hit((POINT){r.right-1, r.bottom-1}) == menu &&
           tb_hit((POINT){r.left+dx, r.bottom-1}) == id &&
           tb_hit((POINT){r.right-1, r.top+dy}) == id;
}

static int layout_tests(void)
{
    struct Item { int id; RECT r; } items[40];
    void *vis = O + OV_VIS;
    int base = OV_SHOT + SHOT_TILE;
    put_int(OV_SHOT + SHOT_NTILE, 2);
    put_int(OV_SHOT + SHOT_VX, -1920);
    RECT left = {0, 0, 1920, 1080};
    memcpy(O + base, &left, sizeof left);
    float one = 1;
    memcpy(O + base + TILE_SCALE, &one, sizeof one);
    for (int j = 0; j < 8; j++) {
        int width[] = {1920, 1280, 1080, 720, 1080, 1920, 800, 640};
        float scales[] = {1, 1.25f, 1.5f, 2, 2, 2, 2.5f, 3};
        RECT right = {1920, 200, 1920 + width[j], 1700};
        memcpy(O + base + TILE_BYTES, &right, sizeof right);
        memcpy(O + base + TILE_BYTES + TILE_SCALE, &scales[j], sizeof(float));
        RECT sel = {right.left, 210, right.right, right.bottom};
        memcpy(O + OV_SEL, &sel, sizeof sel);
        RECT positions[3];
        for (int mode = 0; mode <= 2; mode++) {
            put_int(OV_PRIVACY_MODE, mode);
            memset(vis, 0, VIS_BYTES);
            update_scale();
            if (memcmp(O + OV_S, &scales[j], sizeof(float))) return 70;
            place_toolbar(vis);
            int n = tb_items(vis, items);
            if (n != (mode == PRIVACY_ERASE ? 23 : 26)) return 71;
            if (items[0].id != B_GEOMETRY || items[1].id != T_LINE || items[2].id != T_ARROW)
                return 116;
            int mask = 0;
            for (int i = 0; i < n; i++) {
                RECT r = items[i].r;
                if (r.left < right.left || r.right > right.right || r.top < right.top || r.bottom > right.bottom)
                    return 72;
                POINT center = {(r.left + r.right)/2, (r.top + r.bottom)/2};
                if (tb_hit(center) != items[i].id) return 73;
                if ((i == 0 || i == 2) && !group_hits(items[i].id, r)) return 117;
                if (i < 3 && r.right-r.left != r.bottom-r.top) return 118;
                if (items[i].id >= B_PRIVACY_FIRST && items[i].id <= B_PRIVACY_FIRST+2)
                {
                    int k = items[i].id - B_PRIVACY_FIRST;
                    if (mode && !EqualRect(&positions[k], &r)) return 78;
                    positions[k] = r;
                    mask |= 1 << k;
                }
            }
            if (mask != 7) return 74;
            if (j == 1 || j == 7) {
                RECT clip = {right.left, right.bottom - 320, right.right, right.bottom};
                Img im = {0};
                if (!img_create(&im, width[j], 320)) return 75;
                Surf surf = surf_img(&im, clip.left, clip.top);
                d_fill(&surf, clip, 0xdfe6ef);
                draw_toolbar(&surf, clip, vis);
                if (mode == 1 && !image_save(j==1 ? L"build\\qa\\bar.png" : L"build\\qa\\narrow.png",
                                              im.px, im.w, im.w, im.h)) return 76;
                img_destroy(&im);
            }
        }
    }
    /* Bottom right lies above the right monitor, nearer to it than the left. */
    RECT offset = {2120, 0, 2460, 80};
    memcpy(O + OV_SEL, &offset, sizeof offset);
    memset(vis, 0, VIS_BYTES);
    update_scale();
    place_toolbar(vis);
    if (get_int(OV_VIS + VIS_TB + offsetof(RECT, top)) < 200 || get_int(OV_VIS + VIS_PB + offsetof(RECT, top)) < 200)
        return 79;
    memcpy(O + OV_SEL, &left, sizeof left);
    update_scale();
    if (memcmp(O + OV_S, &one, sizeof one)) return 77;
    return 0;
}

static int preview_tests(void)
{
    extern const int *tb_order;
    extern const int kTbPlain[];
    extern int tb_count;
    extern uint32_t ovp_scale_key;
    struct Item { int id; RECT r; } items[40];
    RECT canvas = {0,0,W,H}, sel = {40,25,265,200};
    void *vis = O + OV_VIS;
    put_int(OV_SHOT + SHOT_NTILE, 1);
    put_int(OV_SHOT + SHOT_VX, 0);
    memcpy(O + OV_SHOT + SHOT_TILE + TILE_RC, &canvas, sizeof canvas);
    memcpy(O + OV_SEL, &sel, sizeof sel);
    update_scale();
    for (int k = 0; k < 7; k++) {
        int id = k < 3 ? B_SHAPE_FIRST + k : B_ARROW_FIRST + k - 3;
        on_button(id);
        int tool = k < 2 ? T_RECT+k : k==2 ? T_SPOT : T_ARROW;
        if (get_int(OV_TOOL) != tool || (k>=3 && prop_arrow_style()!=k-3)) return 80;
        memset(vis, 0, VIS_BYTES);
        place_toolbar(vis);
        if (tool == T_SPOT && !(O[OV_VIS+VIS_PB_RUNS] & PB_SIZES)) return 246;
        RECT main, props;
        memcpy(&main, O+OV_VIS+VIS_TB, sizeof main);
        memcpy(&props, O+OV_VIS+VIS_PB, sizeof props);
        if (main.left!=sel.left || props.left!=sel.left || main.top<=sel.bottom || props.top<=main.bottom) return 81;
        int n = tb_items(vis,items), modes=0, menus=0;
        for (int i=0;i<n;i++) {
            int button=items[i].id;
            RECT r=items[i].r;
            if (tb_hit((POINT){(r.left+r.right)/2,(r.top+r.bottom)/2})!=button) return 82;
            if (button>=B_ARROW_FIRST && button<B_ARROW_MENU) modes++;
            if (button==B_GEOMETRY_MENU || button==B_ARROW_MENU) return 119;
            if ((button==B_GEOMETRY || button==T_ARROW) && group_hits(button, r)) menus++;
        }
        if (menus!=2 || modes!=(k<3?3:4)) return 83;
        if (k==0 || k==6) {
            RECT clip={0,140,710,310};
            Img im={0};
            if(!img_create(&im,710,170))return 84;
            Surf surf=surf_img(&im,0,140);
            d_fill(&surf,clip,0xcdd5df);
            d_fill(&surf,sel,0xffffff);
            d_frame(&surf,sel,2,0x1683ff);
            draw_toolbar(&surf,clip,vis);
            if(!image_save(k==0?L"build\\qa\\shapes.png":L"build\\qa\\arrows.png",im.px,im.w,im.w,im.h))return 85;
            img_destroy(&im);
        }
    }
    extern int expected_checks, menu_result, menu_error, menu_count;
    expected_checks = T_SPOT;
    menu_result = T_ELLIPSE;
    POINT shape_corner = {items[0].r.right-4,items[0].r.bottom-4};
    POINT arrow_corner = {items[2].r.right-4,items[2].r.bottom-4};
    on_button(tb_hit(shape_corner));
    if (get_int(OV_TOOL) != T_ELLIPSE) return 98;
    expected_checks = 4;
    menu_result = 0;
    on_button(tb_hit(arrow_corner));
    if (get_int(OV_TOOL) != T_ELLIPSE) return 99;
    menu_result = 4;
    on_button(tb_hit(arrow_corner));
    if (menu_error) return menu_error;
    if (menu_count != 3 || get_int(OV_TOOL) != T_ARROW) return 100;
    int index=get_int(OV_NANN);
    begin_draw((POINT){80,80});
    POINT *points;
    memcpy(&points,O+OV_ACT+AN_PT,sizeof points);
    points[1]=(POINT){180,120};
    end_draw();
    if(get_int(OV_NANN)!=index+1)return 86;
    pick_set(index);
    on_button(B_ARROW_FIRST+1);
    if(prop_arrow_style()!=1 || get_int(OV_PICK)!=index)return 87;
    undo(); pick_set(index);
    if(prop_arrow_style()!=3)return 88;
    pick_clear(); redo(); pick_set(index);
    if(prop_arrow_style()!=1)return 89;
    for(int order=0;order<2;order++) {
        if(order){tb_order=kTbPlain;tb_count=TB_ITEMS-2;ovp_scale_key=~0u;}
        for(int x=0;x<960;x+=7) {
            sel=(RECT){x,10,960,105};
            memcpy(O+OV_SEL,&sel,sizeof sel);
            memset(vis,0,VIS_BYTES);
            place_toolbar(vis);
            int n=tb_items(vis,items);
            if(n!=1 && n!=35-2*order)return 90;
            if(get_int(OV_VIS+VIS_TB)!=x)return 91;
            for(int i=0;i<n;i++) {
                RECT r=items[i].r;
                if(r.left<x || r.right>960 || r.bottom>540 || r.top<0)return 92;
                if(n>1 && (i==0 || i==2) && !group_hits(items[i].id,r))return 120;
                if(tb_hit((POINT){(r.left+r.right)/2,(r.top+r.bottom)/2})!=items[i].id)return 93;
            }
        }
    }
    return 0;
}

/* Render documentation samples with the application drawing code.
 * Only synthetic values enter the screenshots. */
static void label(HDC dc, int x, int y, int size, bool bold, COLORREF color, LPCWSTR value)
{
    HFONT font = CreateFontW(-size,0,0,0,bold ? 600 : 400,0,0,0,DEFAULT_CHARSET,
                             0,0,ANTIALIASED_QUALITY,0,L"Segoe UI");
    HGDIOBJ old = SelectObject(dc,font);
    SetTextColor(dc,color);
    TextOutW(dc,x,y,value,lstrlenW(value));
    SelectObject(dc,old);
    DeleteObject(font);
    GdiFlush();
}

static bool documentation_sample(bool privacy)
{
    Img im = {0};
    if (!img_create(&im,W,500))
        return false;
    Surf s = surf_img(&im,0,0);
    RECT sel = {48,34,912,325};
    float scale = 1.5f;
    memcpy(O + OV_S,&scale,sizeof scale);
    memcpy(O + OV_SEL,&sel,sizeof sel);
    put_int(OV_TOOL,privacy ? T_MOSAIC : T_ARROW);
    put_int(OV_GEOMETRY_TOOL,T_RECT);
    put_int(OV_ARROW_SIZE_IDX,1);
    put_int(OV_ARROW_STYLE,0);
    put_int(OV_PRIVACY_MODE,PRIVACY_BLUR);
    put_int(OV_SIZE_IDX,1);
    d_fill(&s,s.clip,0xdce6f2);
    d_fill(&s,sel,0xffffff);
    SetBkMode(im.dc,TRANSPARENT);
    COLORREF ink = RGB(22,43,70), gray = RGB(80,98,124);
    label(im.dc,84,59,26,true,ink,privacy ? L"Project directory" : L"Weekly signups");
    label(im.dc,749,66,16,true,gray,privacy ? L"DEMO DATA" : L"01 - 07  DEC");
    d_fill(&s,(RECT){84,107,876,109},0xe6edf4);
    if (privacy) {
        LPCWSTR names[] = {L"Mosaic",L"Blur",L"Erase"};
        for (int i=0;i<3;i++) {
            int y = 131+i*62;
            label(im.dc,85,y,19,true,ink,names[i]);
            label(im.dc,255,y,20,false,gray,L"alex@example.org");
            label(im.dc,510,y,20,false,gray,L"\x2192");
            d_fill(&s,(RECT){575,y-6,875,y+36},0xeff4fa);
            label(im.dc,594,y,20,false,ink,L"alex@example.org");
            d_privacy(&s,&s,(RECT){586,y-2,785,y+30},i==0 ? 8 : 5,i);
        }
    } else {
        int heights[] = {64,91,74,103,145,95,118};
        LPCWSTR days[] = {L"Mon",L"Tue",L"Wed",L"Thu",L"Fri",L"Sat",L"Sun"};
        for (int i=0;i<7;i++) {
            int x=108+112*i;
            d_fill(&s,(RECT){x,271-heights[i],x+64,271},i==4 ? 0x1669da : 0x9dcaff);
            label(im.dc,x+15,281,16,true,gray,days[i]);
        }
        d_frame(&s,(RECT){543,118,633,280},4,0xe53935);
        d_arrow(&s,417,142,532,182,4,0xe53935);
    }
    d_frame(&s,sel,2,0x1683ff);
    void *v=O+OV_VIS;
    memset(v,0,VIS_BYTES);
    place_toolbar(v);
    draw_toolbar(&s,s.clip,v);
    bool ok=image_save(privacy ? L"build\\qa\\privacy.png" : L"build\\qa\\annotate.png",
                       im.px,im.w,im.w,im.h);
    img_destroy(&im);
    return ok;
}

static int spot_command, spot_checked;
int __wrap_spotlight_menu(HWND owner, POINT p, int shape, int dim, int outline)
{
    spot_checked = outline;
    return spot_command;
}

static void draw_spot(int x, int shape, int color, int size)
{
    pick_clear();
    put_int(OV_SPOT_SHAPE, shape);
    if (color >= 0) on_button(B_COLOR + color);
    on_button(B_SIZE + size);
    begin_draw((POINT){x, 100});
    POINT *pts;
    memcpy(&pts, O + OV_ACT + AN_PT, sizeof pts);
    pts[1] = (POINT){x + 199, 259};
    end_draw();
    pick_clear();
}

static int spotlight_tests(void)
{
    extern int prop_size_idx(void), prop_color_idx(void);
    extern void annos_reset(void), canvas_free(void);
    put_int(OV_TOOL, T_SPOT);
    put_int(OV_GEOMETRY_TOOL, T_SPOT);
    draw_spot(80, 0, 0, 0);
    draw_spot(380, 1, 4, 2);
    if (get_int(OV_NANN) != 2) return 233;
    pick_set(0);
    if (prop_size_idx() != 0 || prop_color_idx() != 0) return 234;
    on_button(B_COLOR + 3);
    on_button(B_SIZE + 2);
    on_wheel(-120);
    if (prop_size_idx() != 1 || prop_color_idx() != 3) return 235;
    undo();
    pick_set(0);
    if (prop_size_idx() != 2) return 236;
    redo();
    pick_set(0);
    if (prop_size_idx() != 1) return 237;
    spot_command = SPOT_OUTLINE;
    on_button(B_SPOT_OPTIONS);
    if (!spot_checked) return 238;
    Img out = {0};
    pick_clear(); /* finish() commits the selected layer before output_image */
    if (!output_image(&out)) return 247;
    if ((out.px[180*W+80] & 0xffffff) != pixels[180*W+80] ||
        (out.px[180*W+384] & 0xffffff) != 0x1e88e5) return 239;
    img_destroy(&out);
    pick_set(0);
    on_button(B_COLOR + 1); /* orange on an existing frame also sets the next color */
    pick_set(1);
    if (prop_color_idx() != 4 || prop_size_idx() != 2) return 240;
    pick_clear();
    if (prop_color_idx() != 1 || prop_size_idx() != 2) return 241;
    draw_spot(680, 0, -1, 0);
    pick_set(2);
    if (prop_color_idx() != 1) return 249;
    pick_clear();
    if (!output_image(&out)) return 242;
    for (int x = 0; x < 10; x++) {
        uint32_t *row = out.px + 180*W;
        if ((row[80+x] & 0xffffff) != (x < 4 ? 0xfb8c00 : pixels[180*W+80+x])) return 243;
        if ((row[680+x] & 0xffffff) != (x < 2 ? 0xfb8c00 : pixels[180*W+680+x])) return 244;
    }
    if (!image_save(L"build\\qa\\spotlights.png",out.px,out.w,out.w,out.h)) return 245;
    img_destroy(&out);
    pick_set(2);
    on_button(B_COLOR + 3);
    pick_set(0);
    if (prop_color_idx() != 1) return 250;
    draw_spot(680, 0, -1, 0);
    pick_set(3);
    if (prop_color_idx() != 3) return 251;
    pick_clear();
    undo(); /* remove the extra frame before the overlap checks */
    /* Two borders six pixels apart: the visible thick one wins at its inner edge. */
    extern int anno_at(POINT p, bool skip_spots);
    draw_spot(74, 0, 5, 2);
    draw_spot(374, 1, 5, 2);
    if (anno_at((POINT){80,180}, false) != 3 || anno_at((POINT){380,180}, false) != 4)
        return 248;
    annos_reset();
    canvas_free();
    return 0;
}

int WINAPI __wrap_wWinMain(HINSTANCE inst, HINSTANCE prev, PWSTR cmd, int show)
{
    (void)prev; (void)cmd; (void)show;
    extern int settings_tests(HINSTANCE);
    int settings_result = settings_tests(inst);
    if (settings_result) return settings_result;
    const int sizes[] = {16,20,24,32,40,48,64,128,256};
    for (int i = 0; i < COUNTOF(sizes); i++) {
        int size = sizes[i];
        HICON icon = LoadImageW(inst, MAKEINTRESOURCEW(1), IMAGE_ICON, size, size, 0);
        if (!icon) return 82;
        DestroyIcon(icon);
    }
    HWND window = CreateWindowW(L"STATIC", L"snipz QA", WS_POPUP, 0, 0, W, H, NULL, NULL, inst, NULL);
    if (!window)
        return 1;
    memcpy(O + OV_HWND, &window, sizeof(window));
    float scale = 1;
    memcpy(O + OV_S, &scale, sizeof(scale));
    RECT canvas = {0, 0, W, H};
    memcpy(O + OV_SEL, &canvas, sizeof(canvas));
    put_int(OV_PHASE, PH_EDIT);
    put_int(OV_PICK, -1);
    put_int(OV_TOOL, T_MOSAIC);
    O[OV_ACTIVE] = 1;

    put_int(OV_SHOT + SHOT_VW, W);
    put_int(OV_SHOT + SHOT_VH, H);
    put_int(OV_SHOT + SHOT_NTILE, 1);
    size_t tile = OV_SHOT + SHOT_TILE;
    memcpy(O + tile + TILE_RC, &canvas, sizeof(canvas));
    uint32_t *data = pixels;
    memcpy(O + tile + TILE_BITS, &data, sizeof(data));
    put_int(tile + TILE_PITCH, W * sizeof(*pixels));
    for (int i = 0; i < W * H; i++)
        pixels[i] = 0xd2e8f7;
    int spot_result = spotlight_tests();
    if (spot_result) return spot_result;
    RECT boxes[] = {{5, 8, 40, 41}, {48, 8, 83, 41}, {91, 8, 126, 41}};
    for (int mode = 0; mode < 3; mode++) {
        RECT r = boxes[mode];
        for (int y = r.top + 4; y < r.bottom - 4; y++)
            for (int x = r.left + 4; x < r.right - 4; x++)
                if ((x + y) % 3 == 0)
                    pixels[y * W + x] = 0x102030;
    }
    if (!documentation_sample(false) || !documentation_sample(true)) return 121;
    memcpy(O + OV_S, &scale, sizeof scale);
    memcpy(O + OV_SEL, &canvas, sizeof canvas);
    put_int(OV_SIZE_IDX, 0);
    put_int(OV_TOOL, T_MOSAIC);
    if (!layer_layout(0, true)) return 114;
    for (int mode = 0; mode < 3; mode++) {
        apply(mode, boxes[mode]);
        if (mode == 0) {
            pick_set(0);
            if (!layer_layout(0, false)) return 115;
            pick_clear();
        }
    }
    Img output = {0};
    if (!verify(&output, boxes, PRIVACY_ERASE))
        return 2;
    if (!image_save(L"build\\qa\\effects.png", output.px, output.w, output.w, output.h))
        return 3;
    img_destroy(&output);

    put_int(OV_TOOL, T_NONE);
    selection = PRIVACY_BLUR;
    on_rbutton_up((POINT){103, 19});
    if (checked_mode != PRIVACY_ERASE || get_int(OV_PICK) != 2 ||
        get_int(OV_TOOL) != T_MOSAIC || get_int(OV_PRIVACY_MODE) != PRIVACY_BLUR)
        return 4;
    pick_clear();
    if (!verify(&output, boxes, PRIVACY_BLUR))
        return 5;
    img_destroy(&output);
    undo();
    if (!verify(&output, boxes, PRIVACY_ERASE))
        return 6;
    img_destroy(&output);
    redo();
    O[OV_CANVAS_OK] = 0;
    if (!verify(&output, boxes, PRIVACY_BLUR))
        return 7;
    img_destroy(&output);
    pick_set(2);
    begin_grab(EDGE_R, (POINT){125, 19});
    grab_update((POINT){129, 19});
    end_grab();
    pick_clear();
    boxes[2].right = 130;
    if (!verify(&output, boxes, PRIVACY_BLUR))
        return 8;
    img_destroy(&output);

    begin_draw((POINT){8, 2});
    if (get_int(OV_ACT + AN_PRIVACY_MODE) != PRIVACY_BLUR)
        return 9;
    act_drop();
    put_int(OV_DRAG, DR_NONE);

    selection = PRIVACY_MOSAIC;
    on_rbutton_up((POINT){103, 19});
    if (checked_mode != PRIVACY_BLUR || get_int(OV_PRIVACY_MODE) != PRIVACY_MOSAIC)
        return 10;
    pick_clear();
    if (!verify(&output, boxes, PRIVACY_MOSAIC))
        return 11;
    img_destroy(&output);
    selection = PRIVACY_BLUR;
    on_rbutton_up((POINT){103, 19});
    if (checked_mode != PRIVACY_MOSAIC || get_int(OV_PRIVACY_MODE) != PRIVACY_BLUR)
        return 12;
    pick_clear();
    if (!verify(&output, boxes, PRIVACY_BLUR))
        return 13;
    img_destroy(&output);
    RECT sub={18,13,240,130};
    memcpy(O+OV_SEL,&sub,sizeof sub);
    if(!ocr_selection_image(&output))return 14;
    for(int y=13;y<130;y++)for(int x=18;x<240;x++){
        int mask=0;
        for(int i=0;i<3;i++)mask|=PtInRect(&boxes[i],(POINT){x,y});
        if((output.px[(y-13)*222+x-18]&0xffffff)!=(mask?0xffffff:pixels[y*W+x]))return 15;
    }
    img_destroy(&output);
    memcpy(O+OV_SEL,&canvas,sizeof canvas);
    finish(ACT_LONG);
    if(closed||warnings!=1||!(flags&MB_DEFBUTTON2)||get_int(OV_NANN)!=3)return 16;
    finish(ACT_COPY);
    if(closed||shown!=1||warnings!=2||auto_saved)return 17;
    finish(ACT_SAVE);
    if(closed||shown!=2||warnings!=3)return 18;
    save_mode=-1;
    finish(ACT_SAVE);
    if(closed||shown!=3||warnings!=3)return 19;
    if(!verify(&output,boxes,PRIVACY_BLUR))return 20;
    img_destroy(&output);
    save_mode=1;
    finish(ACT_SAVE);
    if(closed!=1||warnings!=3)return 21;
    clip_ok=1;
    finish(ACT_COPY);
    if(closed!=2||auto_saved!=1)return 22;
    clip_ok=0;
    int err=scroll_tests();if(err)return err;
    if(!img_create(&output,W,H))return 23;
    PatBlt(output.dc,0,0,W,H,WHITENESS);
    HFONT f=CreateFontW(-48,0,0,0,400,0,0,0,0,0,0,0,0,L"Arial");
    HGDIOBJ old=SelectObject(output.dc,f);
    TextOutW(output.dc,55,150,L"SECRET 123456",13);
    TextOutW(output.dc,55,300,L"PUBLIC 987654",13);
    GdiFlush();
    memcpy(pixels,output.px,sizeof pixels);
    SelectObject(output.dc,old);DeleteObject(f);img_destroy(&output);
    if(!image_save(L"build\\qa\\raw.png",pixels,W,W,H))return 24;
    apply(PRIVACY_BLUR,(RECT){20,130,690,240});
    for(int k=0;k<3;k++){
        if(k==1)undo();
        if(k==2)redo();
        if(!ocr_selection_image(&output))return 25;
        if(!image_save(k==0?L"build\\qa\\masked.png":k==1?L"build\\qa\\undo.png":L"build\\qa\\redo.png",output.px,W,W,H))return 26;
        img_destroy(&output);
    }
    extern int sent_count,hidden_count;
    extern uint8_t ocr_panel_on;
    extern void ocr_follow(void);
    ocr_panel_on=1;
    ocr_follow();ocr_follow();
    if(sent_count!=1)return 30;
    undo();ocr_follow();
    if(sent_count!=2)return 31;
    redo();ocr_follow();
    if(sent_count!=3)return 32;
    int hidden=hidden_count;
    pick_set(3);
    begin_grab(EDGE_R,(POINT){689,175});
    grab_update((POINT){710,175});
    ocr_follow();
    if(hidden_count!=hidden+1)return 33;
    end_grab();pick_clear();ocr_follow();
    if(sent_count<4)return 34;
    int previous=sent_count;
    undo();ocr_follow();
    if(sent_count==previous)return 35;
    previous=sent_count;
    redo();ocr_follow();
    if(sent_count==previous)return 36;
    RECT tiny={0,0,20,20};
    memcpy(O+OV_SEL,&tiny,sizeof tiny);
    finish(ACT_LONG);
    if(closed!=2||(flags&MB_YESNO))return 37;
    extern int fail_window;
    memcpy(O+OV_SEL,&canvas,sizeof canvas);
    answer=IDYES;
    fail_window=1;
    int count=warnings;
    finish(ACT_LONG);
    if(closed!=2||warnings!=count+2||get_int(OV_NANN)!=4)return 38;
    fail_window=0;
    finish(ACT_LONG);
    if(closed!=3||warnings!=count+3)return 39;
    ocr_panel_on = 0;
    err = shortcut_tests();
    if (err) return err;
    err = interaction_tests();
    if (err) return err;
    err = layout_tests();
    if (err) return err;
    err = preview_tests();
    if (err) return err;
    err = layer_tests();
    if (err) return err;
    DestroyWindow(window);
    return 0;
}
