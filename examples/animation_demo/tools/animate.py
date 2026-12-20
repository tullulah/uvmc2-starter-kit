#!/usr/bin/env python3
"""animate.py -- the film of animation_demo, drawn by code: a bird crosses the moon behind the hills.

    python3 tools/animate.py [--sheet sheet.svg]      writes src/film.h

Four seconds that loop, at 25 pictures a second. Nothing is traced from pixels: every picture is
shapes that hide each other, cut as beziers (sdk/tools/anim/silhouette.py; the method is
sdk/docs/animation.md). Needs numpy.

It prints what the pictures cost of the beam's 20 ms. The worst one is what matters."""
import argparse
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
SDK = os.environ.get('UVMC2_SDK', os.path.join(HERE, '../../../sdk'))
sys.path.insert(0, os.path.join(SDK, 'tools/anim'))
sys.dont_write_bytecode = True
from silhouette import Picture, c_table, ellipse, line, milliseconds, packed, place, recording, spline, svg  # noqa: E402

FPS, SECONDS, FLAPS = 25, 4, 8
FRAMES = FPS * SECONDS
SKY, MOON, BIRD, FAR_HILL, NEAR_HILL = range(5)   # tones: an edge is drawn where two meet; 0 is the sky
SHEET = 12                                       # pictures on the sheet

FAR = spline([(-150, -40), (-95, -8), (-40, -34), (10, -14), (70, -38), (120, -12), (150, -30),
              (150, -150), (-150, -150)], corners=(0, 6, 7, 8))
NEAR = spline([(-150, -58), (-100, -72), (-30, -50), (40, -78), (110, -56), (150, -66),
               (150, -150), (-150, -150)], corners=(0, 5, 6, 7))
STARS = [(-96, 88, 0.0), (-30, 104, 0.35), (-70, 48, 0.6), (104, 96, 0.8), (-112, 20, 0.15)]


def bird(x, y, flap, size):
    """Seen from the side, flying right: `flap` is -1 (wings down) to 1 (up)."""
    tip = 19 * flap
    body = spline([(17, 1), (9, 4), (-6, 3), (-19, 6), (-16, 0), (-5, -4), (8, -3)], corners=(0, 3))
    wing = spline([(8, 0), (2, 2 + tip * 0.8), (-11, 2 + tip * 1.15), (-5, 1 + tip * 0.5), (-5, 0)], corners=(0, 2, 4))
    return [place(shape, x, y, size) for shape in (body, wing)]


def picture(n):
    t = n / FRAMES                               # 0..1; every motion returns to where it began
    p = Picture()
    for x, y, phase in STARS:
        p.line(line((x - 1.5, y), (x + 1.5, y)), intensity=round(55 + 30 * math.sin(2 * math.pi * (3 * t + phase))))
    p.fill(ellipse(30, 22, 52), MOON)            # half behind the hills
    x = -165 + 330 * t
    y = 34 + 8 * math.sin(2 * math.pi * 2 * t)
    for shape in bird(x, y, math.sin(2 * math.pi * FLAPS * t), 1.6):
        p.fill(shape, BIRD)                      # one tone for both: body and wing are one silhouette
    p.fill(FAR, FAR_HILL)
    p.fill(NEAR, NEAR_HILL)
    return p.paths()


def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('--out', default=os.path.join(HERE, '../src/film.h'))
    a.add_argument('--sheet', help='some of the pictures in one SVG, to look at')
    a = a.parse_args()
    film = [picture(n) for n in range(FRAMES)]
    table = recording([packed(p) for p in film])
    with open(a.out, 'w') as f:
        f.write(c_table('FILM', table))
    cost = [milliseconds(p) for p in film]
    print('%d pictures, %d KB; %.1f ms of beam on average, %.1f the worst (picture %d)' % (
        len(film), len(table) // 1024, sum(cost) / len(cost), max(cost), cost.index(max(cost))))
    if a.sheet:
        with open(a.sheet, 'w') as f:
            f.write('<svg xmlns="http://www.w3.org/2000/svg" width="1200" height="900" viewBox="0 0 1200 900">')
            for i in range(SHEET):
                f.write('<g transform="translate(%d %d) scale(.5)">%s</g>' % (
                    300 * (i % 4), 300 * (i // 4), svg(film[i * FRAMES // SHEET + 2])))
            f.write('</svg>\n')


if __name__ == '__main__':
    main()
