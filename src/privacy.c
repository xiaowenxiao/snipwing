/* Local image effects for the rectangular mosaic annotation. */
#include "draw.h"
#include "lang.h"

typedef struct {
    int b, g, r;
} Channels;

static void accumulate(Channels *sum, uint32_t color, int sign)
{
    sum->b += sign * (int)(color & 255);
    sum->g += sign * (int)((color >> 8) & 255);
    sum->r += sign * (int)((color >> 16) & 255);
}

static uint32_t average(Channels sum, int count)
{
    return ((uint32_t)(sum.r / count) << 16) | ((uint32_t)(sum.g / count) << 8) | (uint32_t)(sum.b / count);
}

static RECT intersection(RECT a, RECT b)
{
    return (RECT){MAXI(a.left, b.left), MAXI(a.top, b.top), MINI(a.right, b.right), MINI(a.bottom, b.bottom)};
}

/* Keep only the rows in the moving vertical window. Each source row is
 * filtered before its first write, including when src and dst alias. */
static bool blur(const Surf *dst, const Surf *src, RECT area, RECT write, int radius)
{
    int top = MAXI(area.top, write.top - radius);
    int bottom = MINI(area.bottom, write.bottom + radius);
    int width = write.right - write.left;
    int rows = MINI(bottom - top, 2 * radius + 1);
    size_t pitch = sizeof(Channels) + (size_t)rows * sizeof(uint32_t);
    if ((size_t)width > (128u * 1024 * 1024) / pitch)
        return false;
    Channels *vertical = mem_alloc((size_t)width * pitch);
    if (!vertical)
        return false;
    memset(vertical, 0, (size_t)width * sizeof(*vertical));
    uint32_t *ring = (uint32_t *)(vertical + width);
    int first = top, next = top;
    for (int y = write.top; y < write.bottom; y++) {
        if (first < y - radius) {
            uint32_t *old = ring + (size_t)((first - top) % rows) * width;
            for (int x = 0; x < width; x++)
                accumulate(&vertical[x], old[x], -1);
            first++;
        }
        while (next < bottom && next <= y + radius) {
            uint32_t *target = ring + (size_t)((next - top) % rows) * width;
            const uint32_t *row = surf_at(src, area.left, next);
            int left = MAXI(area.left, write.left - radius);
            int right = MINI(area.right, write.left + radius + 1);
            Channels sum = {0};
            for (int x = left; x < right; x++)
                accumulate(&sum, row[x - area.left], 1);
            for (int x = write.left; x < write.right; x++) {
                int i = x - write.left;
                target[i] = average(sum, right - left);
                accumulate(&vertical[i], target[i], 1);
                if (x - radius >= area.left)
                    accumulate(&sum, row[left++ - area.left], -1);
                if (right < area.right)
                    accumulate(&sum, row[right++ - area.left], 1);
            }
            next++;
        }
        uint32_t *out = surf_at(dst, write.left, y);
        for (int x = 0; x < width; x++)
            out[x] = average(vertical[x], next - first);
    }
    mem_free(vertical);
    return true;
}

/* Weight each channel linearly between two samples, with t in [0, 256]. */
static uint32_t blend(uint32_t a, uint32_t b, unsigned t)
{
    unsigned other = 256 - t;
    uint32_t rb = (a & 0xff00ff) * other + (b & 0xff00ff) * t + 0x800080;
    uint32_t g = (a & 0x00ff00) * other + (b & 0x00ff00) * t + 0x008000;
    return ((rb >> 8) & 0xff00ff) | ((g >> 8) & 0x00ff00);
}

/* Fill only with pixels from outside the mask. Opposite sides interpolate
 * solid colors and simple gradients without any model or network access. */
static void erase(const Surf *dst, const Surf *src, RECT area, RECT write)
{
    bool left = area.left > src->clip.left, right = area.right < src->clip.right;
    bool top = area.top > src->clip.top, bottom = area.bottom < src->clip.bottom;
    bool across = left || right, down = top || bottom;
    if (!across && !down) {
        d_fill(dst, write, 0);
        return;
    }

    int x0 = left ? area.left - 1 : area.right;
    int x1 = right ? area.right : x0;
    int y0 = top ? area.top - 1 : area.bottom;
    int y1 = bottom ? area.bottom : y0;
    int width = area.right - area.left + 1, height = area.bottom - area.top + 1;
    for (int y = write.top; y < write.bottom; y++) {
        uint32_t a = across ? *surf_at(src, x0, y) : 0;
        uint32_t b = across ? *surf_at(src, x1, y) : 0;
        unsigned ty = (unsigned)(y - area.top + 1) * 256 / height;
        uint32_t *row = surf_at(dst, write.left, y);
        for (int x = write.left; x < write.right; x++) {
            unsigned tx = (unsigned)(x - area.left + 1) * 256 / width;
            uint32_t h = blend(a, b, tx);
            uint32_t v = down ? blend(*surf_at(src, x, y0), *surf_at(src, x, y1), ty) : 0;
            row[x - write.left] = across ? (down ? blend(h, v, 128) : h) : v;
        }
    }
}

void d_privacy(const Surf *dst, const Surf *src, RECT r, int size, int mode)
{
    RECT write = intersection(r, dst->clip);
    if (rect_empty(&write))
        return;
    RECT area = intersection(r, src->clip);
    if (!src->px || rect_empty(&area)) {
        d_fill(dst, write, 0);
        return;
    }
    if (area.left > write.left || area.top > write.top || area.right < write.right || area.bottom < write.bottom) {
        /* The source does not cover the effect. Never expose the uncovered pixels. */
        d_fill(dst, write, 0);
        return;
    }
    switch (mode) {
    case PRIVACY_ERASE:
        erase(dst, src, area, write);
        break;
    case PRIVACY_BLUR:
        if (!blur(dst, src, area, write, CLAMPI(size, 2, 64)))
            d_fill(dst, write, 0);
        break;
    default:
        d_mosaic(dst, src, r, size);
        break;
    }
}

void privacy_icon(const Surf *s, int mode, float x, float y, int size, uint32_t color)
{
    if (mode == PRIVACY_MOSAIC) {
        d_icon(s, IC_MOSAIC, x, y, (float)size, color);
        return;
    }
    float u = size / 18.f;
    x += size * .5f;
    y += size * .5f;
    if (mode == PRIVACY_BLUR) {
        for (int i = 8; i >= 1; i--)
            d_disc(s, x, y, i * u, color, 12 + (8 - i) * 9);
    } else {
        float outline[] = {x-7*u,y+2*u, x+2*u,y-7*u, x+7*u,y-2*u,
                           x-u,y+6*u, x-3*u,y+6*u, x-7*u,y+2*u};
        d_polyline(s, outline, 6, 1.6f*u, color, 255, false);
        d_line(s, x-4*u, y-u, x+u, y+4*u, 1.6f*u, color, 255);
        d_line(s, x-u, y+6*u, x+7*u, y+6*u, 1.6f*u, color, 255);
    }
}

int privacy_menu(HWND owner, POINT client, int mode)
{
    const WCHAR *labels[] = {T(PRIVACY_MOSAIC), T(PRIVACY_BLUR), T(PRIVACY_ERASE)};
    HMENU menu = CreatePopupMenu();
    if (!menu)
        return -1;
    for (int i = 0; i < COUNTOF(labels); i++)
        AppendMenuW(menu, MF_STRING, i + 1, labels[i]);
    CheckMenuRadioItem(menu, 1, COUNTOF(labels), mode + 1, MF_BYCOMMAND);
    ClientToScreen(owner, &client);
    int choice = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON,
                                client.x, client.y, 0, owner, NULL);
    DestroyMenu(menu);
    return choice - 1;
}
