# 16 — Curves, films and music

New in SDK v1.5.0. The full guides come with the SDK, in `sdk/docs/`; this page is the way in, with
the two examples to start from.

| guide | what it answers |
|---|---|
| `sdk/docs/curves.md` ([online](https://github.com/tullulah/uvmc2-sdk/blob/main/docs/curves.md)) | which call draws which curve, the limits, what fits in a frame |
| `sdk/docs/animation.md` ([online](https://github.com/tullulah/uvmc2-sdk/blob/main/docs/animation.md)) | a vector film: storyboard, silhouettes, checks, playing it from the card |
| `sdk/docs/music.md` ([online](https://github.com/tullulah/uvmc2-sdk/blob/main/docs/music.md)) | a song whose sections fall on the bars, and recorded music on the card |

## A curve

A path drawn as one lit stroke that bends. One jump instead of one per
segment, and far fewer bright dots than a polygon as round.

```c
#include "uvm2_draw.h"                      /* add -I$(UVM2_SDK) to UVM2_CFLAGS */

static const float ax[4] = { -60, -30, 30, 60 };       /* a cubic bezier: anchor, two controls, anchor */
static const float ay[4] = {   0,  50, 50,  0 };
uvm2_draw_intensity(90);
uvm2_draw_bezier(ax, ay, 4);
```

What each call draws, with pictures, is in the SDK's guide.

Since SDK v1.6.0 there is a faster way to draw them, by Alberto Nanini: about a third less of the beam's
time, and dimmer. On a PiTrex it is the default; on the UVMC2 call `uvm2_draw_curves_fast()` once at start-up.
(`uvm2_draw_curves_long()`, which a PiTrex needed up to v1.5.1, is no longer necessary.) What to keep in mind:

* a curve costs about a third of a millisecond to start, of the frame's 20, and 3 us for each unit, or 1.5
  by the fast way;
* it is drawn at once, outside libvpy's stroke buffer, which neither counts it nor can shed it;
* it still has a few brighter dots, where X changes sign and where Y has to change: the guide shows
  them on a circle and says why;
* hidden-line removal does not cut it;
* 1024 sampled points and 256 bezier pieces a path at most.

**`examples/curve_demo`** has circles, a stadium, a heart, a string that moves, and the serpentine,
the pattern that shows whether a console draws long strokes straight:

```sh
cd examples/curve_demo && make uvm2
```

| BEZIERS | SPLINE | SERPENTINE |
|---|---|---|
| ![A circle, a stadium and a heart](img/curve_demo_5.svg) | ![A string with a wave in it](img/curve_demo_149.svg) | ![Five parallel lines in one stroke](img/curve_demo_200.svg) |

| control | |
|---|---|
| button 1 | the next page |
| button 2 | the serpentine's lines, upright or flat |
| stick up / down | how far the string swings; how many lines the serpentine has |

## A film

`examples/animation_demo` is four seconds that loop: a bird crosses the moon behind some hills.
`tools/animate.py` draws it, about a hundred lines of Python, and writes `src/film.h`, which one call
plays:

```c
vpy_draw_recording(FILM, 0, 0, 128, frame);
```

![A bird in front of the moon, behind two rows of hills](img/animation_demo_90.svg)

```sh
cd examples/animation_demo
make film         # python3 with numpy; also writes sheet.svg, to look at
make uvm2
```

`make film` prints what the pictures cost of the beam's time. Change the drawing, look at the sheet,
and only then go to the console. A film of minutes goes on the card and follows its song: the guide
has that player.

## Music

* **The sound chip**, a `.vmus`: every console plays it, and it costs almost nothing
  ([06](06-sound-input-sd.md)).
* **A recording** on the card: the UVMC2's jack, USB headphones, a PiTrex's speaker. 16 KB a second.
* **A song asked for by the bar.** `sdk/tools/anim/make_song.py` asks ElevenLabs for a song of
  sections with a length you choose, so a film or a game can be planned on it before it exists. It
  needs your own key in the environment, and each run costs credits.
