#include "draw.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static bool fail_alloc;
static size_t requested;
void *mem_alloc(size_t n) { requested = n; return fail_alloc ? NULL : calloc(1, n); }
void mem_free(void *p) { free(p); }

static uint32_t ref_pass(const Surf *src, RECT r, int x, int y, int radius, bool vertical)
{
    int start = vertical ? MAXI(r.top, y - radius) : MAXI(r.left, x - radius);
    int end = vertical ? MINI(r.bottom, y + radius + 1) : MINI(r.right, x + radius + 1);
    unsigned sums[3] = {0};
    for (int i = start; i < end; i++) {
        uint32_t c = *surf_at(src, vertical ? x : i, vertical ? i : y);
        for (int j = 0; j < 3; j++)
            sums[j] += (c >> (8 * j)) & 255;
    }
    return (sums[0] / (end - start)) | ((sums[1] / (end - start)) << 8)
        | ((sums[2] / (end - start)) << 16);
}

int main(void)
{
    enum { W = 29, H = 37 };
    uint32_t input[W * H], full[W * H], bands[W * H], scratch[W * H];
    RECT clip = {-11, -13, 18, 24};
    RECT r = {-8, -10, 13, 19};
    Surf src = {input, W, -11, -13, clip};
    Surf dst = {full, W, -11, -13, clip};
    Surf sliced = {bands, W, -11, -13, clip};
    Surf temp = {scratch, W, -11, -13, clip};
    for (int i = 0; i < W * H; i++)
        input[i] = (i * 11796273u) & 0xffffffu;
    memcpy(full, input, sizeof(full));
    memcpy(bands, input, sizeof(bands));
    d_privacy(&dst, &dst, r, 6, PRIVACY_BLUR);
    for (int y = r.top; y < r.bottom; y++)
        for (int x = r.left; x < r.right; x++)
            *surf_at(&temp, x, y) = ref_pass(&src, r, x, y, 6, false);
    for (int y = clip.top; y < clip.bottom; y++)
        for (int x = clip.left; x < clip.right; x++) {
            bool inside = x >= r.left && x < r.right && y >= r.top && y < r.bottom;
            uint32_t expected = inside ? ref_pass(&temp, r, x, y, 6, true) : *surf_at(&src, x, y);
            assert((*surf_at(&dst, x, y) & 0xffffffu) == expected);
        }
    for (int y = clip.top; y < clip.bottom; y += 7) {
        sliced.clip = (RECT){clip.left, y, clip.right, MINI(y + 7, clip.bottom)};
        d_privacy(&sliced, &src, r, 6, PRIVACY_BLUR);
    }
    assert(!memcmp(full, bands, sizeof(full)));

    for (int y = clip.top; y < clip.bottom; y++)
        for (int x = clip.left; x < clip.right; x++) {
            unsigned value = 80 + 2 * (x - clip.left) + 3 * (y - clip.top);
            bool inside = x >= r.left && x < r.right && y >= r.top && y < r.bottom;
            *surf_at(&src, x, y) = value * 0x010101u;
            *surf_at(&dst, x, y) = inside ? 0xffffffu : *surf_at(&src, x, y);
        }
    d_privacy(&dst, &dst, r, 6, PRIVACY_ERASE);
    for (int i = 0; i < W * H; i++)
        assert(abs((int)(full[i] & 255) - (int)(input[i] & 255)) <= 1);

    RECT edge = {clip.left, clip.top, clip.right, clip.bottom - 1};
    d_fill(&dst, clip, 0x102030);
    d_fill(&dst, edge, 0xfefffe);
    d_privacy(&dst, &dst, edge, 6, PRIVACY_ERASE);
    for (int i = 0; i < W * H; i++)
        assert((full[i] & 0xffffffu) == 0x102030);
    d_privacy(&dst, &dst, clip, 6, PRIVACY_ERASE);
    for (int i = 0; i < W * H; i++)
        assert((full[i] & 0xffffffu) == 0);

    d_mosaic(&temp, &src, r, 6);
    d_privacy(&dst, &src, r, 6, PRIVACY_MOSAIC);
    for (int y = r.top; y < r.bottom; y++)
        for (int x = r.left; x < r.right; x++)
            assert(*surf_at(&dst, x, y) == *surf_at(&temp, x, y));
    RECT desktop = {0, 0, 3840, 2160};
    Surf big = {calloc(3840 * 2160, sizeof(uint32_t)), 3840, 0, 0, desktop};
    assert(big.px);
    d_fill(&big, desktop, 0x234567);
    d_privacy(&big, &big, desktop, 6, PRIVACY_BLUR);
    assert(requested <= 256 * 1024);
    for (int i = 0; i < 3840 * 2160; i++)
        assert((big.px[i] & 0xffffffu) == 0x234567);
    printf("PASS: 4K blur scratch %zu bytes\n", requested);
    free(big.px);
    fail_alloc = true;
    d_privacy(&dst, &src, r, 6, PRIVACY_BLUR);
    assert((*surf_at(&dst, r.left, r.top) & 0xffffffu) == 0);
    puts("PASS: blur reference, in-place and band boundaries; erase gradient, edge and no perimeter; real mosaic routing; allocation failure");
    return 0;
}
const WCHAR *const *g_tr;
