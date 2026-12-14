#include "draw.h"
#include "lang.h"

enum { SOLID, OPEN, WEDGE, DOUBLE, STYLE_COUNT };
enum { MAX_SEGMENTS = 48 };

typedef struct { float x, y; } Vec;
typedef struct {
    Vec start, delta, normal;
    float length, bend;
} Arrow;

static float dot(Vec a, Vec b) { return a.x * b.x + a.y * b.y; }
static Vec sub(Vec a, Vec b) { return (Vec){a.x - b.x, a.y - b.y}; }
static Vec offset(Vec a, Vec direction, float distance)
{
    return (Vec){a.x + direction.x * distance, a.y + direction.y * distance};
}
static Vec normal(Vec v) { return (Vec){-v.y, v.x}; }
static float length(Vec v) { return __builtin_sqrtf(dot(v, v)); }

static Arrow arrow(const POINT *ends, int bend)
{
    Vec a = {ends[0].x + .5f, ends[0].y + .5f};
    Vec d = {(float)(ends[1].x - ends[0].x), (float)(ends[1].y - ends[0].y)};
    float len = length(d);
    Arrow shape = {a, d, {0, 0}, len, 0};
    if (len >= 1.f) {
        shape.normal = (Vec){-d.y / len, d.x / len};
        shape.bend = MAXI(-.75f * len, MINI(.75f * len, (float)bend));
    }
    return shape;
}

static Vec at(const Arrow *a, float t)
{
    return offset(offset(a->start, a->delta, t), a->normal,
                  4.f * t * (1.f - t) * a->bend);
}

static Vec tangent(const Arrow *a, float t)
{
    return offset(a->delta, a->normal, 4.f * (1.f - 2.f * t) * a->bend);
}

static int segments(const Arrow *a)
{
    return a->bend == 0 ? 1 : MINI(MAX_SEGMENTS,
        4 + (int)__builtin_sqrtf(4.f * __builtin_fabsf(a->bend)));
}

POINT arrow_middle(const POINT *ends, int bend)
{
    Arrow a = arrow(ends, bend);
    Vec p = at(&a, .5f);
    return (POINT){(LONG)(p.x - .5f), (LONG)(p.y - .5f)};
}

int arrow_bend(const POINT *ends, int previous, int dx, int dy)
{
    Arrow a = arrow(ends, previous);
    float bend = a.bend + dot((Vec){(float)dx, (float)dy}, a.normal);
    return (int)MAXI(-.75f * a.length, MINI(.75f * a.length, bend));
}

static void stroke(const Surf *s, const Vec *points, int n, float width, uint32_t color)
{
    d_polyline(s, (const float *)points, n, width, color, 255, false);
}

static void arrow_head(const Surf *s, Vec tip, Vec direction, float head,
                       float half_width, float width, uint32_t color, bool open)
{
    Vec base = offset(tip, direction, -head);
    Vec side = normal(direction);
    Vec points[] = {offset(base, side, half_width), tip, offset(base, side, -half_width)};
    if (open)
        stroke(s, points, 3, width, color);
    else
        d_convex(s, (const float *)points, 3, color, 255);
}

void arrow_render(const Surf *s, const POINT *ends, int size, uint32_t color, int style, int bend)
{
    Arrow a = arrow(ends, bend);
    if (a.length < 1.f)
        return;
    Vec tip = at(&a, 1.f);
    if (style == SOLID && a.bend == 0) {
        d_arrow(s, a.start.x, a.start.y, tip.x, tip.y, (float)size, color);
        return;
    }

    float width = MINI(style == WEDGE ? size * 2.f : (float)size, a.length * .35f);
    float head = MINI(style == WEDGE ? width * .65f : size * 2.f + 4.f, a.length * .30f);
    if (style == WEDGE && a.bend == 0) {
        Vec forward = {a.delta.x / a.length, a.delta.y / a.length};
        Vec base = offset(tip, forward, -head);
        Vec points[] = {
            offset(a.start, a.normal, width * .33f), offset(base, a.normal, width * .5f),
            tip, offset(base, a.normal, -width * .5f), offset(a.start, a.normal, -width * .33f)
        };
        d_convex(s, (const float *)points, 5, color, 255);
        return;
    }

    bool open = style == OPEN || style == DOUBLE;
    Vec direction = tangent(&a, 1.f);
    float speed = length(direction);
    direction = (Vec){direction.x / speed, direction.y / speed};
    float inset = MAXI(head * .82f, width * .53f);
    float end = open ? 1.f : 1.f - inset / speed;
    int n = segments(&a);
    Vec points[MAX_SEGMENTS + 1];
    for (int i = 0; i <= n; i++)
        points[i] = at(&a, end * i / n);
    arrow_head(s, tip, direction, head,
               style == WEDGE ? width * .5f : head * .52f, width, color, open);
    stroke(s, points, n + 1, width, color);
    if (style == DOUBLE) {
        direction = tangent(&a, 0.f);
        speed = length(direction);
        direction = (Vec){-direction.x / speed, -direction.y / speed};
        arrow_head(s, a.start, direction, head, head * .52f, width, color, true);
    }
}

bool arrow_hit(const POINT *ends, POINT pixel, int size, int bend, int tolerance)
{
    Arrow a = arrow(ends, bend);
    Vec p = {pixel.x + .5f, pixel.y + .5f};
    float reach = tolerance + size * 1.5f;
    Vec previous = a.start;
    int n = segments(&a);
    for (int i = 1; i <= n; i++) {
        Vec next = at(&a, (float)i / n);
        Vec delta = sub(next, previous);
        Vec rel = sub(p, previous);
        float span = dot(delta, delta);
        float t = span > 0 ? dot(rel, delta) / span : 0;
        rel = offset(rel, delta, -MAXI(0.f, MINI(1.f, t)));
        if (dot(rel, rel) <= reach * reach)
            return true;
        previous = next;
    }
    return false;
}

/* Preview the same four heads as the annotation, at toolbar scale. */
void arrow_icon(const Surf *s, int style, float x, float y, int size, uint32_t color)
{
    float u = size / 18.f;
    POINT ends[] = {{(int)(x + 2*u), (int)(y + 16*u)}, {(int)(x + 16*u), (int)(y + 2*u)}};
    int width = MAXI(1, (int)((style == WEDGE ? 3.4f : 1.65f)*u + .5f));
    arrow_render(s, ends, width, color, style, 0);
}

int arrow_menu(HWND owner, POINT client, int style)
{
    const WCHAR *labels[] = {T(ARROW_SOLID), T(ARROW_OPEN), T(ARROW_WEDGE), T(ARROW_DOUBLE)};
    const int ids[] = {1, 2, 3, 4};
    return preview_menu(owner, client, labels, ids, STYLE_COUNT, style + 1, true) - 1;
}
