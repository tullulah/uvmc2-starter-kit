# UVMC2 Starter Kit

Everything needed to write, build and run a game on the **Ultimate Vectrex
Multicart 2** (UVMC2 / UVM2) — an RP2350 cartridge for the Vectrex — with no
dependency on anything outside this directory. The same game also builds for a
**PiTrex** ([docs/17](docs/17-pitrex.md)).

**Want to make a game by describing it?** Open this folder with Claude Code:
[docs/19](docs/19-making-a-game-with-claude.md).

The kit contains:

* the **SDK** that draws on the Vectrex from an RP2350: the command list, the
  beam model, dual core, the PIO + DMA bus stream, sound, input and an SD reader;
* a **minimal example game** (`examples/hello_uvmc2/`) to copy, and others,
  each showing one part of the libraries (`docs/09-source-map.md` lists them);
* a **full worked example** (`game/tacscan/`): a Sega G80 arcade game emulated in
  C, with its romset, its sampled sound and its host test harness;
* **documentation** (`docs/`) explaining why each piece is the way it is.

Every comment in this kit is in English, and every number that looks like a magic
constant has a note next to it saying where it was measured.

---

## 1. What you need

All five are **required** — none of them is optional, including Rust.

| tool | minimum | verified with | why |
|---|---|---|---|
| **Arm GNU Toolchain** | any version with `nosys.specs` | **15.2.rel1** (gcc 15.2.1) | the cross compiler. Homebrew's `arm-none-eabi-gcc` does **not** ship `nosys.specs` and the pico-sdk link needs it — use the [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) installer (bare-metal AArch32, `arm-none-eabi`) |
| **CMake** | 3.13 | **4.2.0** | pico-sdk 2.2.0 declares `cmake_minimum_required(3.13...3.27)`, so CMake 4.x is fine |
| **Python 3** | 3.6 | **3.14.5** | writes the 20-byte `.um2` header (`sdk/tools/package_um2.py`, stdlib only) |
| **Rust / cargo** | **1.78** | **1.91.1** (stable) | the beam model and the bus stream are two `no_std` crates and **every build links them**. 1.78 is the floor because the `Cargo.lock` files are format v4; the crates are edition 2021 |
| **git** | any | — | `setup.sh` clones the pico-sdk |

Plus a **network connection for the first build**: the crates are not vendored,
so cargo fetches `pio`/`pio-proc` and their dependencies from crates.io once.
After that the build is offline.

### Rust is not optional

`uvm2_pico.cmake` links `libvectrex_draw_cabi.a` unconditionally and stops with
`FATAL_ERROR` if `cargo` is not on the PATH. `UVM2_PIO_STREAM=0` only drops the
crate's `bus` feature — the crate still builds and still links, because the beam
model itself is Rust. There is exactly one implementation of it and it is shared
with another cartridge's firmware; that is the point.

```sh
rustup target add thumbv8m.main-none-eabi     # softfp bare-metal Cortex-M33
```

### Optional, per target

| tool | needed for |
|---|---|
| **ffmpeg** | `make snd` in `game/tacscan` — decoding `samples/*.wav` into the `.vsm` bundle. The bundle ships pre-built, so you only need this to regenerate it. |
| **emscripten** (emsdk) | `make sim` — the WASM build for a browser harness. Not needed for the cartridge. |
| a host C compiler | `make host` / `make host-prof` — the desktop test harness. Any `cc`. |
| **picotool** (verified 2.3.0) | uploading, running and debugging over the cartridge's USB (`sdk/tools/uvmc2.py`, gdb with no probe): `docs/13-usb-upload-and-debug.md` |
| **probe-rs** (verified 0.31.0) + a Pico running **Debugprobe** (verified 2.3.1) | reading `uvm2_stats`, live knobs and the command list over SWD on real hardware (`sdk/uvm2-sdk/tools/`); how to turn a Pico into the probe, install probe-rs and wire it: `docs/07-measuring.md`, "Setting up the probe, from nothing". `arm-none-eabi-gdb` too for `probe.sh` / `load.sh`. |

## 2. Set up

```sh
git clone --recursive https://github.com/tullulah/uvmc2-starter-kit.git
cd uvmc2-starter-kit
./setup.sh
```

`sdk/` is a **git submodule**: the SDK is its own repository,
[uvmc2-sdk](https://github.com/tullulah/uvmc2-sdk), shared with every other
project that builds for the UVMC2. `setup.sh` fetches it if you cloned without
`--recursive`. Changes to the SDK are made and committed **there**, then picked
up here by moving the submodule.

It checks the tools, adds the Rust bare-metal target, and shallow-clones
**pico-sdk 2.2.0** into `third_party/pico-sdk` (it is not vendored: with its
submodules it is 670 MB, and none of them are used here). If you already have a
pico-sdk 2.2.0 checkout, point `PICO_SDK_PATH` at it instead.

## 3. Build

```sh
cd examples/hello_uvmc2 && make uvm2     # -> build_uvm2/hello_uvmc2.um2   (~47 KB)
cd game/tacscan        && make uvm2      # -> build_uvm2/aae_tacscan.um2   (~143 KB)
```

## 4. Run it

### The SD card

FAT32 or exFAT, any size. The multicart's menu and the games both read either.
Games built before 2026-09-28 read FAT32 only; on an exFAT card they start and
then cannot find their romset, so rebuild them.

```
/                      the .um2 images, and any sound bundle a game ships (tacscan.vsm)
.roms/<game>.zip       romsets, read by the game itself at start-up (hidden from the menu)
.conf/uvm2.cfg         this CONSOLE's beam calibration (written by the wizard)
.conf/<GAME>.CFG       per-game settings, for games that declare any
```

Since v1.4.17 the folders start with a dot, so the multicart's menu does not list them, and a
game finds its romset by name anywhere on the card (`.roms/`, `roms/`, then every folder,
remembered once found). The old `roms/` and `config/` are still read, never written: a card set
up for an older SDK keeps working.

`.conf/` is created the first time a calibration is saved. Do not copy a
`.conf/uvm2.cfg` from another console: it describes that console's analog parts,
not yours. See [12](docs/12-calibrating-a-console.md).

### A game

Copy the `.um2` to the root of the card and pick it from the multicart menu.
For `tacscan` also copy:

* `game/tacscan/roms/tacscan.zip` → `.roms/tacscan.zip` on the card (or anywhere on it)
  (the game reads its ROM off the card at startup — it is not inside the image);
* `game/tacscan/build/tacscan.vsm` → next to the `.um2`, for the sampled sound.
  It ships pre-built; `make snd` regenerates it from `samples/*.wav` and needs
  `ffmpeg` on the PATH. Keep the name 8.3: this kit reads long names, but not
  every cartridge's reader does.

If a romset is missing the game says so on screen, with the path it tried. It
does not fail silently.

### Over USB, without taking the card out

Build with the debug monitor and let the SDK's tool put it on the card and start it,
from the multicart's menu or over another game built the same way:

```sh
make uvm2 UVM2_USB_MONITOR=1
../../sdk/tools/uvmc2.py deploy build_uvm2/hello_uvmc2.um2
```

`uvmc2.py upload` puts any other file on the card (a romset, a `.vsm`), `uvmc2.py log`
shows the game's `DEBUG_PRINT` text, and `arm-none-eabi-gdb` debugs it on the console
with no probe. See [13](docs/13-usb-upload-and-debug.md). The console's **reset**
button: one press starts the game again, two go back to the menu.

### On a PiTrex, over WiFi

`make pitrex` builds the same game for a Raspberry Pi Zero 2 W, and with
`PITREX_BOARD=zero1` for the first Pi Zero W. The card, sending programs over the
network and Bluetooth controllers and speakers are in [docs/17](docs/17-pitrex.md).

### Calibrating the console

If text leans into diagonals, columns cascade to one side, or glyphs fall apart,
while native cartridges look fine on the same console, the console needs
calibrating. It is not a broken image. **Hold buttons 2 and 3 and launch any game
with 4**: the calibration screen opens first. Button 4 saves and starts the game.
Every game built with this SDK then uses that calibration.
[docs/12](docs/12-calibrating-a-console.md) explains the screen.

### The OPTIONS screen, the intro card, the picture's fit

A finished game usually wants the standard package: the Vectrex Studio card, an OPTIONS
screen (the screen turned for a console on its side, sound on the jack or the console,
the refresh, the brightness, the buttons remapped), and its picture as large as the tube
shows. One function declares it, and the SDK does the rest:

```c
void uvm2_game_settings(void)
{
    uvm2_config_game("MYGAME", UVM2_SETTING_OPTIONS | UVM2_SETTING_ROTATE);
    uvm2_config_title("MY GAME");
}
```

[docs/14](docs/14-options-intro-and-fit.md) has all of it. For filled shapes and raster
images (`DRAW_RASTER`, `DRAW_FILLED_POLYGON`, `FILL_ROWS`), see
[docs/04](docs/04-drawing.md#raster-images-and-filled-shapes). For curves, animations and
music, [docs/16](docs/16-curves-films-and-music.md).

---

## 5. Layout

```
setup.sh                   tool check + pico-sdk clone
CLAUDE.md                  orientation for an AI assistant working in this tree
docs/                      how it all works, and why
examples/hello_uvmc2/      the smallest complete game — START HERE
examples/curve_demo/       curves as one smooth stroke, and a test pattern for them
examples/animation_demo/   a short film drawn by code
game/tacscan/              the full worked example (arcade emulation)
sdk/                       SUBMODULE: github.com/tullulah/uvmc2-sdk
  uvm2-sdk/                the UVM2 runtime: bus, draw, dual core, sound, SD, syscalls
    uvm2.mk                the build rule a game includes
    pico/ + uvm2_pico.cmake  the pico-sdk build behind it
    tools/                 host-side measurement tools (they are not part of a build)
  rp2350-sdk/              the game-facing backend (v_directDraw32 &c.) + linker scripts
  vectrex-draw/            the beam model, in Rust; shared with another cartridge
  vectrex-bus/             the PIO + DMA bus stream, in Rust
  vpy-c/                   libvpy: a small game library (shapes, text, input, sound)
  pitrex-sim/              the host/simulator side of the same API
  pitrex/                  the same runtime on a PiTrex
  tools/                   the .um2 header, the cartridge over USB, packages,
                           animation and measuring tools
  docs/                    guides: curves, animation, music, PiTrex, camera, scope
  third_party/fatfs/       ChaN's FatFs: the SD card's file system (FAT + exFAT)
third_party/
  aae/                     the arcade emulator sources tacscan is built on
  pico-sdk/                cloned by setup.sh
```

## 6. Starting your own game

Copy `examples/hello_uvmc2/` anywhere inside the kit, rename it, and edit two
lines of its `Makefile` (`UVM2_NAME`, `UVM2_SRCS`). That is the whole ceremony:
`sdk/uvm2-sdk/uvm2.mk` supplies the rest.

Read `docs/02-assembling-a-project.md` next, then `docs/04-drawing.md` — the beam
is the thing that will surprise you, not the CPU.

To **port an arcade game** instead, start at `docs/11-porting-from-mame.md` (it
decides which kind of port yours is) and then `docs/10-porting-an-aae-game.md`.

`docs/09-source-map.md` is the index from "I want to know X" to the one file that
answers it, and `docs/08-api-reference.md` is the complete API.

## 7. Known state

* **The beam defaults were measured on one console.** Any other console should be
  calibrated once ([12](docs/12-calibrating-a-console.md)). The zero reference's
  default (`0x23`, from Vectorblade) was never meant to be universal. Which value
  fits most consoles is still an open question, and the calibration exists so
  that it does not have to be answered first.

* `cargo test` in `sdk/vectrex-draw` passes, with **one test ignored on
  purpose**: `emit::pentagon::ramp_error_has_no_bias`. It finds a real bias of
  +0.077 units per stroke in `ramp_params`, and the fix would move geometry, so it
  waits for a measurement on the console. `cargo test -- --ignored` runs it. Its
  comment has the suspected cause.
* `sdk/uvm2-sdk/tools/*.c` are host-side measurement tools, not part of any
  build. `stats.py`, `probe.sh`, `load.sh` and `release.sh` there talk to a
  console over SWD. They are compiled by hand; each one's header comment gives the command
  line.

## 8. License

The kit has two licenses, by directory:

| part | license |
|---|---|
| the docs, the examples (`examples/`), `setup.sh`, the tools | **MIT**, © 2026 Daniel Ferrer: [LICENSE](LICENSE) |
| `third_party/aae/` and the Tac/Scan example (`game/tacscan/`) | **GNU GPL v3.0**: [COPYING](third_party/aae/COPYING) |

The SDK in `sdk/` is MIT and has its own notices, so **a game you build from the
examples can use any license you like**.

Tac/Scan is GPL because it is built on the AAE arcade emulator (Tim Cottrill,
GPL-3.0), here in Malban's PiTrex port. **Two things in it are not covered by any
license in this repository:**

* early-MAME code (non-commercial license) and Neil Bradley's MZ80 (its own
  restrictive terms);
* Sega's ROMs and samples (`game/tacscan/roms/`, `game/tacscan/samples/`).

So that example is for study, not for redistribution. Every component, its
license and its credits are listed in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
