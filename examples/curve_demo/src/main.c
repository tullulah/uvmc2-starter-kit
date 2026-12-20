/* curve_demo — curves drawn as one lit stroke (sdk/docs/curves.md is the guide).
 *
 *   button 1        the next page: shapes, a string, the serpentine
 *   button 2        the serpentine's lines, upright or flat
 *   stick up/down   the string: how far it swings. The serpentine: how many lines
 *
 * THE SERPENTINE IS THE TEST. Parallel lines joined by half circles, all of them in one stroke:
 * the beam is never put back in its place on the way, so whatever it gains or loses on a line is
 * on every line after it. Right: all parallel, equally spaced, and the last one ends inside its
 * mark. A line that leans is seen against its neighbours without measuring anything.
 *
 * COORDINATES. The curve calls take floats in VPy's own units, -127..127 from the centre, y up. */
#include <vpy.h>
#include "uvm2_draw.h"

#define BRIGHT   90
#define DIM      45
#define PI       3.14159265f
#define TURN     (2.0f * PI)

/* ── shapes as functions of t: the builder makes beziers of them ─────────────────────────── */
struct oval { float x, y, rx, ry; };

static void oval_at(void *ctx, float t, float *x, float *y)
{
    const struct oval *o = ctx;
    *x = o->x + o->rx * uvm2_fcos(t);
    *y = o->y + o->ry * uvm2_fsin(t);
}

/* Four bezier pieces are a circle to the eye: the controls come from the function's derivative. */
static void draw_oval(float x, float y, float rx, float ry, int b)
{
    struct oval o = { x, y, rx, ry };
    uvm2_draw_intensity(b);
    uvm2_bz_begin();
    uvm2_bz_fn(oval_at, &o, 0.0f, TURN, 4);
    uvm2_bz_draw();
}

/* Two half circles and the sides between them: arcs and straight lines in one path. */
static void draw_stadium(float x, float y, float half, float r, int b)
{
    struct oval right = { x + half, y, r, r }, left = { x - half, y, r, r };
    uvm2_draw_intensity(b);
    uvm2_bz_begin();
    uvm2_bz_fn(oval_at, &right, -PI / 2, PI / 2, 2);
    uvm2_bz_line(x - half, y + r);
    uvm2_bz_fn(oval_at, &left, PI / 2, 1.5f * PI, 2);
    uvm2_bz_line(x + half, y - r);
    uvm2_bz_draw();
}

/* A heart: two cubic beziers given as they are, A C C A C C A, sharp where they meet. */
static void draw_heart(float x, float y, float s, int b)
{
    static const float hx[7] = { 0, -1.6f, -0.9f, 0, 0.9f, 1.6f, 0 };
    static const float hy[7] = { -1, 0.1f, 1.5f, 0.5f, 1.5f, 0.1f, -1 };
    float px[7], py[7];
    for (int i = 0; i < 7; i++) { px[i] = x + s * hx[i]; py[i] = y + s * hy[i]; }
    uvm2_draw_intensity(b);
    uvm2_draw_bezier(px, py, 7);
}

/* ── points that move: a spline through them ─────────────────────────────────────────────── */
#define STRING_N 9
static void draw_string(float swing, float phase)
{
    float x[STRING_N], y[STRING_N];
    for (int i = 0; i < STRING_N; i++) {
        const float u = (float)i / (STRING_N - 1);
        x[i] = -100.0f + 200.0f * u;
        y[i] = swing * uvm2_fsin(u * 2.0f * TURN) * uvm2_fsin(u * PI) * uvm2_fcos(phase);
    }
    uvm2_draw_intensity(BRIGHT);
    uvm2_draw_spline(x, y, STRING_N);
    for (int i = 0; i < STRING_N; i++)          /* the points it was given */
        vpy_draw_line((int)x[i] - 2, (int)y[i], (int)x[i] + 2, (int)y[i], DIM);
}

/* ── the serpentine ──────────────────────────────────────────────────────────────────────── */
#define HALF      80.0f                         /* half a line's length, and half the pattern's width */
#define LINES_MIN 3
#define LINES_MAX 15

/* The pattern is made upright; laid flat, x and y change places. */
static int s_flat;
static void turned(float x, float y, float *ox, float *oy) { *ox = s_flat ? y : x; *oy = s_flat ? x : y; }

static void side_at(void *ctx, float t, float *x, float *y)
{
    float px, py;
    oval_at(ctx, t, &px, &py);
    turned(px, py, x, y);
}

static void draw_serpentine(int lines)
{
    const float gap = 2.0f * HALF / (float)(lines - 1), r = gap / 2.0f, reach = HALF - r;
    float x, y;
    uvm2_draw_intensity(BRIGHT);
    uvm2_bz_begin();
    turned(-HALF, reach, &x, &y);
    uvm2_bz_line(x, y);
    for (int i = 0; i < lines; i++) {
        const float at = -HALF + gap * (float)i, end = i & 1 ? reach : -reach;
        turned(at, end, &x, &y);
        uvm2_bz_line(x, y);
        if (i + 1 < lines) {                    /* the half circle to the next line */
            struct oval o = { at + r, end, r, r };
            uvm2_bz_fn(side_at, &o, PI, i & 1 ? 0.0f : TURN, 2);
        }
    }
    uvm2_bz_draw();
    /* where the last line must end, drawn on its own: two short strokes either side of it */
    const float last = lines & 1 ? -reach : reach;
    float ax, ay, bx, by;
    for (int s = -1; s <= 1; s += 2) {
        turned(HALF + 4.0f * (float)s, last, &ax, &ay);
        turned(HALF + 9.0f * (float)s, last, &bx, &by);
        vpy_draw_line((int)ax, (int)ay, (int)bx, (int)by, DIM);
    }
}

/* ── the pages ───────────────────────────────────────────────────────────────────────────── */
enum { SHAPES, STRING, SERPENTINE, PAGES };
#define STICK_STEP 40
#define REPEAT     10                           /* frames between steps while the stick is held */

static int s_page, s_buttons, s_held;
static int s_swing = 50, s_lines = 5;
static float s_phase;

static void setup(void)
{
    /* On a PiTrex, the method for long strokes (sdk/docs/curves.md); the UVMC2's already. */
    uvm2_draw_curves_long();
}

static int stick_step(void)                     /* -1, 0 or 1; repeats while it is held */
{
    const int y = vpy_j1_y(), way = y > STICK_STEP ? 1 : y < -STICK_STEP ? -1 : 0;
    s_held = way ? s_held + 1 : 0;
    return s_held % REPEAT == 1 ? way : 0;
}

static void loop(void)
{
    static const char *const NAME[PAGES] = { "BEZIERS", "SPLINE", "SERPENTINE" };
    const int b = vpy_j1_button(1) | (vpy_j1_button(2) << 1), pressed = b & ~s_buttons;
    const int way = stick_step();
    s_buttons = b;
    if (pressed & 1) s_page = (s_page + 1) % PAGES;
    if (pressed & 2) s_flat = !s_flat;

    if (s_page == SHAPES) {
        draw_oval(-60, 45, 34, 34, BRIGHT);
        draw_oval(-60, 45, 34 * uvm2_fcos(s_phase), 34, DIM);      /* the same one, turning */
        draw_stadium(55, 45, 28, 20, BRIGHT);
        draw_heart(0, -45, 34, BRIGHT);
    } else if (s_page == STRING) {
        s_swing += 5 * way;
        if (s_swing > 90) s_swing = 90;
        if (s_swing < 0) s_swing = 0;
        draw_string((float)s_swing, s_phase);
    } else {
        s_lines += 2 * way;
        if (s_lines > LINES_MAX) s_lines = LINES_MAX;
        if (s_lines < LINES_MIN) s_lines = LINES_MIN;
        draw_serpentine(s_lines);
    }
    s_phase += TURN / 150.0f;                   /* a turn in three seconds at 50 Hz */
    if (s_phase > TURN) s_phase -= TURN;

    vpy_set_text_size(8);
    vpy_print_text(-118, -112, NAME[s_page]);
    if (s_page == SERPENTINE) vpy_print_number(100, -112, s_lines);
}

int main(void)
{
    vpy_run(setup, loop);                       /* never returns */
    return 0;
}
