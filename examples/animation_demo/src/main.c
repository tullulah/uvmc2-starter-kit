/* animation_demo — a film drawn by code and played as a recording (sdk/docs/animation.md).
 *
 *   button 1        stop and go
 *   stick           while it is stopped: a picture back or on
 *
 * THE FILM IS DATA. tools/animate.py draws each picture as shapes that hide each other and writes
 * src/film.h; here one call plays it. Each outline is one lit stroke that bends, with nothing
 * rounded to pixels on the way, so what does not move does not tremble.
 *
 * This one is small enough to be in the program. A film of minutes goes on the card and follows its
 * music: the guide has the player for that. */
#include <vpy.h>
#include "film.h"

#define REFRESH    50                           /* pictures the screen draws a second */
#define FILM_FPS   25                           /* ...and the film has */
#define STICK_STEP 40
#define REPEAT     8

static int s_tick, s_stopped, s_button, s_held;

static void setup(void) { }

static void loop(void)
{
    const int b = vpy_j1_button(1), x = vpy_j1_x();
    const int way = x > STICK_STEP ? 1 : x < -STICK_STEP ? -1 : 0;
    const int step = REFRESH / FILM_FPS, all = vpy_recording_frames(FILM) * step;
    if (b && !s_button) s_stopped = !s_stopped;
    s_button = b;
    s_held = way ? s_held + 1 : 0;
    if (!s_stopped) s_tick++;
    else if (s_held % REPEAT == 1) s_tick += way * step;
    s_tick = (s_tick + all) % all;

    vpy_draw_recording(FILM, 0, 0, 128, s_tick / step);         /* 128: full size */
    if (s_stopped) {
        vpy_set_text_size(8);
        vpy_print_number(-118, -112, s_tick / step);
    }
}

int main(void)
{
    vpy_run(setup, loop);                       /* never returns */
    return 0;
}
