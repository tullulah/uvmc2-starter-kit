# Documentation

Read them in order the first time. Each one answers a question the next one
assumes you already have an answer to.

**In a hurry?** [09 — Source map](09-source-map.md) is the index from "I want to
know X" to the one file that answers it. If you are about to port an arcade game,
[11](11-porting-from-mame.md) decides *which kind* of port it is and
[10](10-porting-an-aae-game.md) does it.

| | |
|---|---|
| [01 — The hardware](01-the-hardware.md) | What a UVMC2 is, what `.um2` means, and why a game drives the Vectrex's VIA itself |
| [02 — Assembling a project](02-assembling-a-project.md) | Makefile → `uvm2.mk` → CMake → pico-sdk → `.um2`, and how to start a new game |
| [03 — The command list](03-the-command-list.md) | The 24-bit command, the executor, the frame budget |
| [04 — Drawing](04-drawing.md) | The beam model: ramps, subunits, re-zeroing, intensity, what actually costs time, and raster images and filled shapes |
| [05 — Dual core, PIO and DMA](05-dual-core-pio-dma.md) | The core split, the PIO program, the DMA ring, and the one timing rule |
| [06 — Sound, input and the SD card](06-sound-input-sd.md) | The PSG, samples injected into the draw list, controllers, the SD card (FAT + exFAT) |
| [07 — Measuring](07-measuring.md) | The counters and how to read them over SWD, the host tools, what to measure, and the traps that made earlier measurements lie |
| [08 — The API](08-api-reference.md) | Complete reference: libvpy, the host contract, the SDK, the syscalls |
| [09 — Source map](09-source-map.md) | What lives in which file, and an index from *question* to *file* |
| [10 — Porting an AAE game](10-porting-an-aae-game.md) | The eight pieces you write, from the worked example |
| [11 — Porting from MAME](11-porting-from-mame.md) | The three routes, and how to choose between them |
| [12 — Calibrating a console](12-calibrating-a-console.md) | Why the beam is calibrated per console, the calibration screen (buttons 2+3 at launch), and what each field fixes |
| [13 — Over USB: upload, run, debug](13-usb-upload-and-debug.md) | `uvmc2.py`, the debug monitor and the SD bridge, gdb with no probe, the game's text, the pause sign |
| [14 — The OPTIONS screen, the intro card and fitting the picture](14-options-intro-and-fit.md) | The standard package around a finished game: its settings and the OPTIONS screen, remapping the buttons, the Vectrex Studio card, the picture as large as the tube shows, and fitting it under an overlay (STAGE, the reference figure) |
| [15 — Shipping a game: the Universal Vectrex Package](15-packages.md) | One `.uvp` for every board: `make uvp`, `uvp.toml`, how each board installs it, the records on the card, uninstalling |
| [16 — Curves, films and music](16-curves-films-and-music.md) | Smooth strokes, a vector film drawn by code, songs that fall on the bars; `curve_demo` and `animation_demo` |
| [17 — The same game on a PiTrex](17-pitrex.md) | Building for both Pi Zeros, and using their WiFi and Bluetooth |
| [18 — A camera, and a scope](18-camera-and-scope.md) | Measuring what the console really draws |
| [19 — Making a game with Claude](19-making-a-game-with-claude.md) | Describing a game and letting an assistant build it: how to ask, and how to let it see |

Two conventions worth knowing before you start:

* **Comments carry provenance.** When a constant has a note saying "measured on
  the console 2026-08-19", that is not decoration: it means the number was not
  reasoned out, and changing it needs another measurement, not another argument.
* **Failures are made loud.** Several counters exist only so that "it is broken"
  and "it never ran" cannot look the same (`stats.dropped`, `stats.recals`,
  `uvm2_sd_error`, the `#error` in `uvm2_bus.h`). Respect them; most of them are
  there because something once failed silently for a week.
