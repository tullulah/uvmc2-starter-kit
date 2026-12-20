# 02 — Assembling a project

Prerequisites and their versions are in `README.md` §1. The short version: an
Arm GNU Toolchain (not Homebrew's — it has no `nosys.specs`), CMake ≥ 3.13,
Python 3, **cargo ≥ 1.78**, git, and network on the first build.

## The chain, end to end

```
your Makefile                      names the game and its sources
  └─ include $(UVM2_SDK)/uvm2.mk   turns that into a cmake invocation
       └─ sdk/uvm2-sdk/pico/CMakeLists.txt
            └─ uvm2_pico.cmake     the real build: SDK sources, Rust crates, flags
                 └─ pico-sdk 2.2.0 crt0, IMAGE_DEF, clocks, multicore, PIO, DMA
                      └─ arm-none-eabi-gcc  ->  .elf  ->  .bin
                           └─ sdk/tools/package_um2.py  ->  .um2
```

Nothing in that chain looks outside the kit. Every path is derived from
`$(lastword $(MAKEFILE_LIST))`, so the kit builds from wherever it was unpacked.

## The smallest Makefile that works

This is `examples/hello_uvmc2/Makefile`, trimmed to the load-bearing lines:

```make
UVMC2_KIT   ?= $(abspath $(dir $(lastword $(MAKEFILE_LIST)))../..)
UVM2_SDK    ?= $(UVMC2_KIT)/sdk/uvm2-sdk
VPY_C_SDK   ?= $(UVMC2_KIT)/sdk/vpy-c
PITREX_INC  ?= $(UVMC2_KIT)/sdk/pitrex-sim/include

UVM2_NAME    = hello_uvmc2              # -> build_uvm2/hello_uvmc2.um2
UVM2_SRCS    = src/main.c $(VPY_C_SDK)/vpy.c
UVM2_CC      = arm-none-eabi-gcc
UVM2_CFLAGS  = -mthumb -mcpu=cortex-m33 -mfloat-abi=soft -ffreestanding -O2 -std=gnu11 \
               -ffunction-sections -fdata-sections -DVPY_RP2350 \
               -Isrc -I$(VPY_C_SDK)/include -I$(PITREX_INC)

include $(UVM2_SDK)/uvm2.mk
```

The `-mfloat-abi=soft` there is history: `uvm2.mk` adds the FPU's flags after it, and the last one
wins. Every float of a game runs on the FPU; write `float`, not `double`.

`uvm2.mk` adds `sdk_rp2350.c`, the whole `uvm2-sdk`, the Rust crates, the linker
script, the startup code and the packaging step.

## The smallest game that works

And this is the C side, cut down from `examples/hello_uvmc2/src/main.c` to what
every game has: a setup, a per-frame loop, input, drawing.

```c
#include <vpy.h>

static int s_x;                          /* VPy units: -127..127, +y up, (0,0) centre */

static void setup(void) { s_x = 0; }

static void loop(void)                   /* once per frame, input already sampled */
{
    if (vpy_j1_x() >  32) s_x++;
    if (vpy_j1_x() < -32) s_x--;
    s_x = vpy_clamp(s_x, -100, 100);

    vpy_print_text(-60, 100, "HELLO");
    vpy_draw_rect(-120, -120, 240, 240, 40);          /* brightness 0..127 */
    vpy_draw_line(s_x - 10, 0, s_x + 10, 0, 110);
}

int main(void)
{
    vpy_run(setup, loop);                /* never returns */
    return 0;
}
```

There is no explicit "present" call: `vpy_run` calls `vpy_frame_begin()` before
each `loop()`, and that is what seals the previous frame and hands it to core 1
(see [03](03-the-command-list.md)). Everything drawn inside `loop()` is one
frame. The full API is in [08](08-api-reference.md).

### Starting a new game

Copy `examples/hello_uvmc2/`, change `UVM2_NAME` and `UVM2_SRCS`. That is it.

## The knobs that matter

All of these are `make` variables; the defaults are in `uvm2.mk` and every one of
them has a long comment there explaining what it cost to learn.

| variable | default | what it does |
|---|---|---|
| `UVM2_DUAL_CORE` | `1` | Core 1 replays the list and reads input while core 0 builds the next frame. |
| `UVM2_PIO_STREAM` | `1` | The replay goes out through PIO + DMA instead of the CPU poking GPIO. Setting it to 0 does **not** remove the Rust dependency — the beam model is Rust and always links. |
| `UVM2_HZ` | `50` | Refresh cap: any rate from 20 to 100 (an arcade game's own, 38 for Armor Attack), or `0` = present as soon as the list is ready. It is the OPTIONS screen's first REFRESH choice. |
| `UVM2_INTRO` | `1` | The Vectrex Studio card before the OPTIONS screen: `1` with the jingle in the image (~36 KB of SRAM), `sd` with the jingle read off the card from `VSJINGLE.BIN` (~2 KB; silent without the file), `0` none. Only games with `UVM2_SETTING_OPTIONS` show it ([14](14-options-intro-and-fit.md)). |
| `UVM2_SYS_MHZ` | empty | Core clock in MHz, a multiple of 150. Empty = whatever the cartridge's firmware left (150 on the UVMC2). `300` raises the core to 1.30 V / 300 MHz before anything calibrates and keeps the bus, PSRAM and SD at their measured speeds; on Star Wars it took core 0 from ~22–25 to ~12 ms a frame. Tried on one console — opt-in until a second agrees. |
| `UVM2_CMD_CAPACITY` | 8192 | Commands the list can hold — 3 bytes each, per buffer, two buffers. Watch `stats.dropped`. |
| `UVM2_LIST_MAX` | 64 in dual core | Words in the PIO stream's buffer. It is only used on the single-core path, so a dual-core game gets the minimum and the 98 KB the crate's 12288 would take stay free. Setting it still wins. |
| `UVM2_CMDS_IN_PSRAM` | off | Put the command list in PSRAM. Frees SRAM, costs determinism. |
| `UVM2_ROMZIP_IN_PSRAM` | auto | Put the SD romset buffer in PSRAM (write-once, read-once — the ideal case). |
| `UVM2_SRCS_DROP` | `libc_stub.c` | Sources to drop on this path only (the pico-sdk brings newlib; hand-written stubs collide). |
| `UVM2_UM2_ONLY` | empty | Flags that apply to the `.um2` and not to a shared cartridge build. |
| `UVM2_HEAP_SIZE` | the pico-sdk's | The C heap's reservation, for an image that links no `malloc` and needs the SRAM. |
| `UVM2_WORKER_STREAM` | off | Opt-in: a core-1 worker's pass fed to the PIO in chunks by two chained DMA channels (`uvm2_stream_finish`, `uvm2_stream_running`, `uvm2_frame_can_begin`). |

### Dual core and PIO are not optional

`uvm2_bus.h` refuses to compile without both:

```
#error "UVM2: UVM2_DUAL_CORE is missing. A game draws with core 1; if this is a
        bench that measures the executor in isolation, declare
        UVM2_BENCH_NO_CORE1 in its build block and say why."
```

That is deliberate. A *default* can be stepped on without anyone noticing, and it
was: three games that were tested daily spent weeks compiling with neither, and
the build said nothing. Measured the day it was found: 51 ms of drawing and 46 ms
of game logic **in series** — 13 Hz, purely for not having core 1.

`UVM2_BENCH_NO_CORE1` is the escape hatch, and it is for benches that measure the
executor in isolation. A game that declares it is lying.

### 50 Hz is a choice, not a fact

The Vectrex has no vsync: it is a vector monitor and it redraws when told to. The
arcade machines had no fixed refresh either — Asteroids redrew as soon as it
finished its list, which is why it dimmed as the screen filled. Pinning 50 Hz
holds a game back only when it has room to spare.

Two things to keep apart when comparing: refreshing more often also makes the
picture **brighter**, because it is more passes per second over the same
phosphor. If it "looks better at 60", some of that is brightness, not smoothness.

**A fixed rate is held** (v1.4.12 on). Between frames core 1 pads the list with a filler up
to what really fits in the period, measured each frame (`uvm2_filler_cap`); before, it
aimed at the whole period at a nominal 1.5 MHz, no frame ever fitted, and a game at 38 Hz
ran at 36.3. With the OPTIONS screen the player can change the rate (REFRESH); the game's
own comes first ([14](14-options-intro-and-fit.md)).

## What ends up in the image

`uvm2_pico.cmake` compiles, in one binary:

* your sources and `sdk/rp2350-sdk/sdk_rp2350.c` (the game-facing API);
* the whole of `sdk/uvm2-sdk/` (bus, draw, input, text, LED, SD, romzip, audio,
  samples, the SVC handler, and `uvm2_core1.c` under dual core);
* `libvectrex_draw_cabi.a` and `libvectrex_bus_cabi.a`, built by cargo into the
  game's own build directory (`build_uvm2/pico/cargo-target`), never into the SDK:
  what they contain depends on the game, and a shared copy let two games built at
  once link each other's;
* the pico-sdk pieces it needs: crt0, runtime init, multicore, PIO, DMA, flash.

Board definition: `olimex_rp2350_xxl`, a stock pico-sdk board whose GPIO map
matches the UVM2's.

### Core 0 has 4 KB of stack

The image uses the pico-sdk's memory map: **core 0 — your game — runs on 4 KB of
stack** (`SCRATCH_Y`, 0x20081000–0x20082000), and core 1's stack, the core that
replays the list, sits **right below it**. Overflow it and nothing reports a
stack overflow: core 1's stack is overwritten and the console hangs. Big local
arrays belong in `static` storage, not on the stack.

It has happened: on 2026-10-02 `physics_demo` hung the UVMC2 as soon as two boxes
touched, after `vpyphys` doubled a local candidate list. Measured with
`-fstack-usage`, one call path held ~4.7 KB; the same game ran fine on the debug
cartridge, where the game runs on a core with more stack. To check your own:

```sh
arm-none-eabi-gcc <your flags> -fstack-usage -c src/main.c   # writes main.su
sort -t$'\t' -k2 -n -r *.su | head                            # the biggest frames
```

Add the frames along your deepest call path; keep well under 4096.

**And the running image measures itself.** Both stacks are painted at boot, and
core 1 looks once a second for how deep the paint has been eaten:
`uvm2_stats.stack0_peak` and `stack1_peak` are the deepest each stack has been, in
bytes, and `stack_overflow` is sticky — bit 0 if core 0 ever reached its floor,
bit 1 if core 1 did. Read them over SWD (`stats.py --all`), or print them as
`physics_demo` does (`STACK` on its readout). That demo, with everything colliding,
peaks at **2624 of 4096** on the UVMC2 (2026-10-03): even a heavy game has room,
but not the room a few more 1 KB local arrays would need.

## A note on the two build paths

There used to be a hand-written link (`uvm2_start.s` + `uvm2_game.ld`). It
produces images that **boot but draw one ghost lit segment from the origin every
frame**. Measured on the console with the same game and the same SDK: hand-linked
→ ghost, via `uvm2_pico.cmake` → clean. It is not in the drawing — the command
list read back over SWD while it was drawing had exactly the right commands. What
differs is the startup: under the pico-sdk, crt0 does the full `runtime_init`
(plus the IMAGE_DEF and the RCP init an image that does **not** come through the
bootrom needs).

`uvm2_start.s` is still in the kit because it documents the vector table and the
IMAGE_DEF block, and because a VPy-generated game emits the same thing inline.
Do not link through it.
