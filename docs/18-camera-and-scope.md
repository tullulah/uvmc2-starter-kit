# 18 — Seeing what the console draws: a camera, and a scope

[07](07-measuring.md) is about what the software can tell. These two are for what it cannot: the
list is right, and the tube shows something else.

| | guide | for |
|---|---|---|
| a webcam | `sdk/docs/camera.md` ([online](https://github.com/tullulah/uvmc2-sdk/blob/main/docs/camera.md)) | shape: does it close, is it parallel, does it stay still |
| an oscilloscope | `sdk/docs/scope.md` ([online](https://github.com/tullulah/uvmc2-sdk/blob/main/docs/scope.md)) | cause: when a write lands, how far the beam really went |

Start with the camera. Nearly everything is settled there, and it cannot damage anything.

```sh
sdk/tools/bench/photo.sh out.png "Camera name"       # macOS; without a name, lists the cameras
sdk/tools/uvmc2_var.py game.elf NAME=VALUE           # a variable of the running game, over USB
```

In short:

1. Fix the camera, square to the tube, in a dark room.
2. Freeze the picture, and draw a pattern that shows the fault (`examples/curve_demo`, the
   serpentine).
3. Change **one** variable in the running game, take a picture, change it again.
4. Repeat the first value at the end. If its two pictures differ, the console is drifting and the
   rest says nothing yet.
5. Read **geometry**. Brightness in a photo is the phosphor and the shutter.

If you do open the console for the scope: probes go only on the **end pins** of a chip, clipped on
with the console off. A tip that slips between two pins in the middle joins them, and that has
already killed a console here.
