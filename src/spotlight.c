#include <stddef.h>
#include "draw.h"
#include "lang.h"
#include "ov_layout.inc"

typedef struct {
    RECT box;
    int ellipse;
    uint32_t color;
    int width; /* zero hides the outline */
    float left, right;
} SpotHole;

_Static_assert(sizeof(SpotHole) == SPOT_HOLE_BYTES, "spotlight scratch layout");

_Static_assert(offsetof(SpotHole, color) == SPOT_HOLE_COLOR && offsetof(SpotHole, width) == SPOT_HOLE_WIDTH,
               "spotlight style offsets");

static float square(float x) { return x * x; }

int spotlight_hit(const POINT *points, POINT pixel, int tolerance, int width)
{
    RECT box = rect_corners(points[0], points[1]);
    float rx = (box.right - box.left) * .5f, ry = (box.bottom - box.top) * .5f;
    float x = pixel.x + .5f - (box.left + rx);
    float y = pixel.y + .5f - (box.top + ry);
    if (square(x / (rx + tolerance)) + square(y / (ry + tolerance)) > 1.f)
        return 0;
    tolerance += width; /* the stroke extends inward only */
    if (rx > tolerance && ry > tolerance
        && square(x / (rx - tolerance)) + square(y / (ry - tolerance)) < 1.f)
        return 2;
    return 1;
}

static bool row_span(const SpotHole *hole, int y, float *left, float *right)
{
    RECT b = hole->box;
    if (y < b.top || y >= b.bottom || b.left >= b.right)
        return false;
    *left = (float)b.left;
    *right = (float)b.right;
    if (hole->ellipse) {
        float ry = (b.bottom - b.top) * .5f;
        float rx = (b.right - b.left) * .5f;
        float cy = (y + .5f - b.top - ry) / ry;
        float half = rx * __builtin_sqrtf(MAXI(0.f, 1.f - square(cy)));
        *left += rx - half;
        *right -= rx - half;
    }
    return *left < *right;
}

static int floor_pixel(float x)
{
    int i = (int)x;
    return i - (x < i);
}

static void shade(const Surf *s, int y, int left, int right, int opacity)
{
    if (left < right)
        d_fill_alpha(s, (RECT){left, y, right, y + 1}, 0, opacity);
}

/* Complement of the union of bright spans. Accumulate partial coverage before
 * shading an edge pixel so two nearby holes never darken it twice. */
static void shade_gap(const Surf *s, int y, float left, float right, int opacity,
                      int *edge, float *coverage)
{
    if (left >= right)
        return;
    int first = floor_pixel(left), last = floor_pixel(right);
    if (*coverage > 0.f && *edge < first) {
        shade(s, y, *edge, *edge + 1, (int)(opacity * *coverage + .5f));
        *coverage = 0.f;
    }
    if (first == last) {
        *edge = first;
        *coverage += right - left;
        return;
    }
    if (left != first || *coverage > 0.f) {
        shade(s, y, first, first + 1, (int)(opacity * (*coverage + first + 1.f - left) + .5f));
        first++;
    }
    shade(s, y, first, last, opacity);
    *edge = last;
    *coverage = right - last;
}

void spotlight_draw(const Surf *s, SpotHole *holes, int count, int dim)
{
    static const int opacity[] = {128, 77, 179};
    int alpha = opacity[dim];
    if (s->clip.left >= s->clip.right)
        return;
    for (int y = s->clip.top; y < s->clip.bottom; y++) {
        /* Keep the sorted spans in scratch fields, separate from the fixed shapes. */
        int used = 0;
        for (int i = 0; i < count; i++) {
            float left, right;
            if (!row_span(&holes[i], y, &left, &right))
                continue;
            left = MAXI(left, (float)s->clip.left);
            right = MINI(right, (float)s->clip.right);
            if (left >= right)
                continue;
            int j = used++;
            for (; j > 0 && holes[j - 1].left > left; j--) {
                holes[j].left = holes[j - 1].left;
                holes[j].right = holes[j - 1].right;
            }
            holes[j].left = left;
            holes[j].right = right;
        }
        float x = (float)s->clip.left, coverage = 0.f;
        int edge = s->clip.left;
        for (int i = 0; i < used; i++) {
            shade_gap(s, y, x, holes[i].left, alpha, &edge, &coverage);
            x = MAXI(x, holes[i].right);
        }
        shade_gap(s, y, x, (float)s->clip.right, alpha, &edge, &coverage);
        if (coverage > 0.f)
            shade(s, y, edge, edge + 1, (int)(alpha * coverage + .5f));
    }
    for (int i = 0; i < count; i++) {
        RECT b = holes[i].box;
        int width = holes[i].width;
        if (width <= 0 || b.right <= b.left || b.bottom <= b.top)
            continue;
        uint32_t color = holes[i].color;
        if (holes[i].ellipse) {
            float rx = (b.right - b.left) * .5f, ry = (b.bottom - b.top) * .5f;
            float stroke = MINI((float)width, MINI(rx, ry));
            d_ellipse(s, b.left + rx, b.top + ry, rx - stroke * .5f, ry - stroke * .5f,
                      stroke, color, 255);
        } else {
            d_frame(s, b, MINI(width, MINI(b.right - b.left, b.bottom - b.top)), color);
        }
    }
}

/* Menu commands are shared with the overlay's undoable shape editing. */
static int choose_popup(HMENU menu, HWND owner, POINT anchor)
{
    ClientToScreen(owner, &anchor);
    int command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                 anchor.x, anchor.y, 0, owner, NULL);
    DestroyMenu(menu);
    return command;
}

int geometry_menu(HWND owner, POINT anchor, int tool)
{
    const WCHAR *labels[] = {T(SPOT_RECTANGLE), T(SPOT_ELLIPTICAL), T(GEOMETRY_SPOT)};
    const int ids[] = {T_RECT, T_ELLIPSE, T_SPOT};
    return preview_menu(owner, anchor, labels, ids, 3, tool, false);
}

int spotlight_menu(HWND owner, POINT anchor, int shape, int dim, int outline)
{
    HMENU menu = CreatePopupMenu();
    if (!menu)
        return 0;
    AppendMenuW(menu, MF_STRING | (!shape ? MF_CHECKED : 0), SPOT_RECT, T(SPOT_RECTANGLE));
    AppendMenuW(menu, MF_STRING | (shape ? MF_CHECKED : 0), SPOT_ELLIPSE, T(SPOT_ELLIPTICAL));
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING | (dim == 1 ? MF_CHECKED : 0), SPOT_LIGHT, T(SPOT_DIM_LIGHT));
    AppendMenuW(menu, MF_STRING | (dim == 0 ? MF_CHECKED : 0), SPOT_MEDIUM, T(SPOT_DIM_MEDIUM));
    AppendMenuW(menu, MF_STRING | (dim == 2 ? MF_CHECKED : 0), SPOT_DARK, T(SPOT_DIM_DARK));
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING | (outline ? MF_CHECKED : 0), SPOT_OUTLINE, T(SPOT_OUTLINE_LABEL));
    return choose_popup(menu, owner, anchor);
}
