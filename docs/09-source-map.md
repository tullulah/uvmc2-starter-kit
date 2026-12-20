# 09 — Source map

What lives where, one line each, and — at the end — an index from *question* to
*file*. The point of this page is to make reading the whole tree unnecessary.

Sizes are rounded; they tell you whether a file is a glance or a session.

---

## `sdk/uvm2-sdk/` — the runtime inside the `.um2`

| file | ~lines | what it is |
|---|---|---|
| `uvm2.mk` | 350 | **The build rule a game includes.** Every knob, with its rationale. Read this before anything else in the SDK. |
| `uvm2_pico.cmake` | 330 | The CMake behind it: SDK sources, the Rust crates, flags, the `.um2` packaging step. |
| `pico/CMakeLists.txt` | 30 | Thin wrapper; the content is in the `.cmake`. |
| `uvm2_bus.h` | 430 | **The bus contract.** Command encoding, the GPIO map, VIA register and bit names, `uvm2_stats_t`, and the `#error` that enforces dual core + PIO. |
| `uvm2_bus.c` | 600 | The transport: bring-up, `uvm2_exec`, single accesses, E-period measurement. |
| `uvm2_draw.c` | 3300 | **The largest file in the kit.** Turns strokes into commands: splitting, re-zeroing, calibration, the frame double buffer, the pacer, sample injection points. |
| `uvm2_draw.h` | 160 | Its public face plus the runtime knobs. |
| `uvm2_core1.c` | 400 | The second core: replay, input, PSG queue, pacing. |
| `uvm2_pico_main.c` | 150 | The seam between the pico-sdk runtime and the game: what runs, in what order, before `main`. |
| `uvm2_svc.c` | 500 | The `svc` ABI: every syscall number and what it does. |
| `uvm2_svc_entry.s` | 40 | The handler's entry stub (reads the stacked exception frame). |
| `uvm2_start.s` | 100 | The hand-written vector table + IMAGE_DEF. **Documentation, not the live path** — see [02](02-assembling-a-project.md). |
| `uvm2_input.c/.h` | 240 | Buttons, joysticks (digital and SAR analog), PSG access. |
| `uvm2_audio.c/.h` | 230 | `.vmus` / `.vsfx` sequencers, and the PSG mixer shadow. |
| `uvm2_smp.c/.h` | 580+230 | Digitised samples through the volume DAC. **The `.h` carries the whole model**; read it, not the `.c`. |
| `uvm2_sd.c/.h` | 690+110 | The card over the SPI0 peripheral at 12.5 MHz (`-DUVM2_SD_BITBANG` brings back the old bit-banged transport), and the API over FatFs (FAT12/16/32 + exFAT): whole files, slices, an open file for streaming, writes. |
| `uvm2_romzip.c` | 100 | Finds `<game>.zip` on the card (`.roms/`, `roms/`, then anywhere; v1.4.17), reads it and publishes the `'RMZ1'` descriptor. |
| `uvm2_psram.c/.h` | 1150+220 | Brings up the 8 MB on CS1, plus three diagnostic probes. |
| `uvm2_config.c/.h` | 370+145 | Per-**console** beam calibration, on the SD card. The `.h` explains every field. |
| `uvm2_wizard.c` | 360 | **The calibration screen**: the text pattern for ZERO, the wheel and the two squares, the RINGS burst, FIGURE on button 1, and the buttons 2+3 check at launch. Read with [12](12-calibrating-a-console.md). |
| `uvm2_jack.c/.h` | 240+60 | The UVMC2's PT8211 16-bit audio jack: PIO2 + DMA, 32 kHz stereo (`uvm2_jack_write` for mono, `_lr` for two channels). A driver, not a sound engine. |
| `uvm2_text.c/.h`, `uvm2_font.h` | 170 | A 4×6 stroke font, ASCII 32..90: `uvm2_print_text` (re-zeroes per glyph) and `uvm2_print_text_chained` (draws like a game, for the zero calibration). |
| `uvm2_led.c/.h` | 155 | The status LED — the bring-up channel of last resort — and clock calibration. |
| `uvm2_bus_stream.h` | 46 | The C face of the Rust bus crate. No implementation here. |
| `memmap_psram.ld` | 350 | Opt-in: link the whole image into PSRAM. Its comments are the best account of what does and does not belong in external memory. |
| `tools/*.c`, `tools/*.py` | ~1500 | Host-side measurement tools. Not part of any build. See [07](07-measuring.md). |
| `uvm2_options.c` | 360 | **The standard OPTIONS screen** shown before a game's `main` (`UVM2_SETTING_OPTIONS`): screen, sound, refresh, brightness, CONTROLS (the button map), calibration, start in menu. |
| `uvm2_intro.c` | 255 | **The Vectrex Studio card** before the OPTIONS screen, and its jingle on the jack (`UVM2_INTRO=1/sd/0`). |
| `uvm2_hud.c` | 140 | **The diagnostics HUD**: buttons 1+4 held 2 s put fps, cycles, dropped, ramps_clamped and the stack peaks on the tube; `tools/uvm2_hud_test.c` checks it. |
| `uvm2_dump.c` | 140 | The last closed frame's command list to the SD card, with a header that proves it whole. Core 0 only; under the debug cart's BIOS the BIOS calls it. |
| `tools/list_from_rtt.py`, `tools/list_from_sd.py`, `tools/beam_sim.py` | 70+70+150 | The command list the console ran, from an RTT dump or from the card, and what it does to an ideal beam. See [07](07-measuring.md). |
| `uvm2_monitor.c`, `monitor/` | 300 + 1150 | **The USB debug monitor**: `MONITOR.BIN`, loaded off the card into the PSRAM by a `UVM2_USB_MONITOR=1` build; uploads to the card, the game's text, a debugger (`debug.c`, monitor-mode debug) and gdb's remote protocol on a second port (`gdb.c`). See [13](13-usb-upload-and-debug.md). |
| `sdbridge/` | 260 | **The SD bridge**: run from SRAM through BOOTSEL from the multicart's menu, writes files to the card with the upload on screen. |
| `prebuilt/` | — | `MONITOR.BIN` and `sdbridge.elf`, built (they need TinyUSB). |
| `../tools/uvmc2.py` | 380 | **Over USB from a terminal**: deploy, upload, run, log, gdb. See [13](13-usb-upload-and-debug.md). |
| `tools/uvm2_sd_test.sh` | 110 | `uvm2_sd.c` against real FAT16 / FAT32 / exFAT (MBR and GPT) images, with `fsck -n` after. macOS. |
| `tools/stats.py`, `probe.sh`, `load.sh`, `release.sh`, `swd_var.py`, `list_from_ram.py` | 650 | **SWD tools** for a console on the bench: read `uvm2_stats` without halting, read or write any global by name (the live knobs), the command list straight from RAM, the PC of a hang, load an image without the SD card. Which ones halt the core is in [07](07-measuring.md). |

## `sdk/rp2350-sdk/` — the game-facing backend

| file | ~lines | what it is |
|---|---|---|
| `sdk_rp2350.c` | 510 | **`v_directDraw32` and friends.** The one place the game's API becomes SDK calls. Also the `svc` inline stubs. |
| `rp2350_start.s` | 95 | Game header (`'VPy2'` magic, entry, dual-core flag, `'RSET'` romset name) and the C entry stub. |
| `rp2350_game_ram.ld`, `_ram_8m.ld`, `_sram.ld` | 300 | Linker scripts for the *other* board. The `.um2` does not use them; they document the memory layouts. |

## `sdk/vectrex-draw/` — the beam model (Rust, `no_std`)

| file | ~lines | what it is |
|---|---|---|
| `src/ramp.rs` | 1800 | **`ramp_params`**: splitting a delta into (vx, vy, t1). Every constant and why. The single source of truth for beam geometry. |
| `src/emit.rs` | 1580 | Stroke and chain emission, the debt, and the test benches. |
| `src/lib.rs` | 57 | The crate's surface. |
| `cabi/src/lib.rs` | 150 | The C wrapper (`vx_ramp_params` &c.) plus the panic handler. |

## `sdk/vectrex-bus/` — the PIO + DMA stream (Rust, `no_std`)

| file | ~lines | what it is |
|---|---|---|
| `src/bus_stream.pio` | 280 | **12 instructions and 250 lines of why.** The phase rule, the sentinel bits, the park mechanism. |
| `src/lib.rs` | 670 | Installing the state machine, the DMA ring, batches, the list mode, statistics. |

## `sdk/vpy-c/` and `sdk/pitrex-sim/`

| file | ~lines | what it is |
|---|---|---|
| `vpy-c/include/vpy.h` | 160 | The game library's API, with the asset formats described per group. |
| `vpy-c/vpy.c` | 2180 | Its implementation: shapes, the **raster and filled shapes** (`DRAW_RASTER`, `DRAW_FILLED_POLYGON`, `FILL_ROWS`), `.vec`/`.vanim` readers, text, math, the level and enemy runtimes, and the **stroke buffer** every drawing call goes through (flushed once per frame). `tools/fill_check.c` checks the fills. |
| `vpy-c/include/vpy3d.h`, `vpy-c/vpy3d.c` | 450+1390 | A small 3D layer in C (meshes, camera, projection, a per-axis window), drawing through the stroke buffer, plus the **screen-space occluder** that lets one solid hide another, dents, marks where shots landed, a ray against a mesh, and level of detail. The header's occlusion block is the manual. |
| `vpy-c/include/vpyphys.h`, `vpy-c/vpyphys.c` | 285+2000 | **Rigid bodies, gravity, collisions, ray casts, joints.** Spheres, boxes and convex hulls; ball joints and hinges. Integer, deterministic. The header says what is measured. |
| `vpy-c/include/vpyfx.h`, `vpy-c/vpyfx.c` | 95+325 | **Sparks, bursts and shattering**, one stroke per piece, within a stroke budget at the lowest priority. |
| `vpy-c/include/vpyimpact.h`, `vpy-c/vpyimpact.c` | 120+350 | **Impact sounds**, synthesised on the PSG from the contact's impulse and the bodies' materials; quieter with distance from a listener; on a DAC (the UVMC2's jack) also stereo, panned, four at once, and Doppler-shifted loops. `tools/impact_check.c` checks it. |
| `vpy-c/include/vpysoft.h`, `vpy-c/vpysoft.c` | 110+380 | **Soft bodies**: cloth, blobs that keep their area, any mesh as a jelly; springs drawn within a stroke budget. `tools/soft_check.c` checks it. |
| `vpy-c/include/vpybone.h`, `vpy-c/vpybone.c` | 120+260 | **Skeletal animation**: rigid bones with a mesh each, forward kinematics in Q14 quaternions, keyframed clips with looping and blending, a limb handed to the two-bone IK; `tools/bone_check.c` checks it. |
| `vpy-c/include/vpyent.h`, `vpy-c/vpyent.c` | 115+275 | **Entities**: transform, mesh, dents, marks, occluder, material in one table; draws the scene near to far through the occluder and steps camera, physics, impacts and effects in order. `tools/ent_check.c` checks it. |
| `vpy-c/tools/text3d_check.c`, `shape_check.c` | 110+60 | vpy3d's text on planes, billboards and stereo; the console's screen shape. |
| `vpy-c/tools/fx_check.c` | 190 | The effects against their header — the disintegration's wave and the assembly landing on the edges included; exit status = failures. |
| `vpy-c/tools/phys_check.c` | 400 | The physics against formulas and behaviours — hulls and joints included; exit status = failures. |
| `vpy-c/tools/mesh_check.c` | 160 | A ray against a mesh (turned, moved, dented), marks, and the LOD pick. |
| `vpy-c/tools/terrain_check.c` | 90 | The floating horizon: flat land all shows, a ridge hides what is behind it, nothing drawn under what came before. |
| `vpy-c/tools/shade_check.c` | 70 | Fog, shadows and screen size against geometry. |
| `vpy-c/tools/dent_check.c` | 110 | Mesh copies and dents: undented draws like a plain box, dented shows the fold, recycling uses no pool. |
| `vpy-c/include/vpycam.h`, `vpy-c/vpycam.c` | 60+90 | A camera that follows (dead zone, lead, no creep), shakes and holds time on a hit. |
| `vpy-c/include/vpyease.h`, `vpy-c/vpyease.c` | 50+90 | Easing curves and tweens in Q14, exact at both ends. |
| `vpy-c/tools/motion_check.c` | 110 | The camera and the curves against what they promise. |
| `vpy-c/include/vpyrope.h`, `vpy-c/vpyrope.c` | 80+190 | Ropes and chains: Verlet points, links, pins, a floor. |
| `vpy-c/include/vpyreplay.h`, `vpy-c/vpyreplay.c` | 55+60 | Record the input, play it back; with a seed, the whole game repeats. |
| `vpy-c/tools/rope_check.c`, `replay_check.c` | 100+80 | A rope's hang and a pendulum's period; a replay that repeats physics exactly. |
| `vpy-c/include/vpyai.h`, `vpy-c/vpyai.c` | 60+200 | Steering (seek, flee, arrive, separate, turn rate) and A* across a grid. |
| `vpy-c/tools/ai_check.c` | 110 | The behaviours' answers, and A* against Dijkstra on random grids. |
| `vpy-c/include/vpyik.h`, `vpy-c/vpyik.c` | 35+75 | Two-bone inverse kinematics. |
| `vpy-c/tools/anim_check.c` | 100 | IK and mesh morphing against geometry. |
| `vpy-c/tools/aspect_check.c` | 70 | Host witness for the lens: a world square must project square (w/h 1.000), and each half angle must follow its own axis's clip. |
| `pitrex-sim/include/vectrex/vectrexInterface.h` | 75 | **The backend-neutral contract.** 20 declarations; the most important file in the kit per byte. |
| `pitrex-sim/sdk_host.c` | — | The host/WASM implementation of that contract. |
| `sdk/tools/package_um2.py` | 60 | The 20-byte `.um2` header. |
| `sdk/tools/uvmc2.py`, `uvmc2_var.py` | 600+60 | The cartridge over USB: upload, run, log, gdb; a running game's variables by name. |
| `sdk/tools/uvp.py`, `sdk/tools/installer/` | — | Packages for every board, and the UVMC2's program that installs them. |
| `sdk/tools/anim/` | — | `silhouette.py`: pictures of shapes that hide each other, as a recording of beziers. `make_song.py`: a song in sections of known length. |
| `sdk/tools/bench/` | — | A photo of the screen (`photo.sh`, macOS) and a Hantek scope over USB (`scope_grab.py`, `scope_shot.py`). |

## `sdk/pitrex/` — the PiTrex

| file | what it is |
|---|---|
| `pitrex.mk` | The build, for both Pi Zeros. A game gets it through `uvm2.mk`. |
| `uvm2_bus_pitrex.c`, `uvm2_pitrex_main.c` | How a list reaches the bus on this board, and its start-up. |
| `uvm2_jack_pitrex.c` | The jack's sound, out of the console's speaker or a Bluetooth one. |
| `uvm2_pitrex_pad.h`, `uvm2_pitrex_sound.h` | The Bluetooth controller and speaker as a game may see them. |
| `uvm2_pitrex_v3d.c` | The Zero 2's graphics unit as a depth buffer. |

The menu and the radios are another repository: [17](17-pitrex.md).

## `sdk/third_party/fatfs/` — the file system

ChaN's FatFs R0.16, unmodified except `ffconf.h`; `README.md` there lists which
options differ from upstream and why.

## `third_party/aae/` — the arcade emulator

Only what `game/tacscan` needs is here (~52 files). Other AAE games need more.

| file | ~lines | what it is |
|---|---|---|
| `globals.h` | 505 | `struct AAEDriver`, the `GameDef` enum, `GI[]`, the CPU contexts. **The shape of an AAE port.** |
| `cpuintrf.c` | 1230 | Per-page memory dispatch, handler slots, the CPU-agnostic run interface. |
| `aae_memdispatch.h` | 130 | The read/write fast paths (`aae_rd_byte`, `aae_wr_byte`) and the flags that tune them. |
| `cpu_control.c` | 680 | `run_cpus_to_cycles`: how a frame's worth of emulated CPU and its interrupts are scheduled. |
| `aae_romload.c/.h` | 380 | Loading a romset from a zip into `GI[]`, and the on-screen failure. |
| `romzip.c/.h`, `junzip.c`, `puff.c` | 1500 | Zip member lookup by name + inflate + CRC check. |
| `vector.h` | 140 | **The draw sink**: `add_color_line2i` → `v_directDraw32`, with the colour→intensity mapping and the screen transform. |
| `SegaG80.c`, `SegaG80snd.c`, `segacrypt.c` | 2100 | The Sega G80 driver: vector generator, ports, sound, security PROM. |
| `mz80/mz80.c` | — | The Z80 core, with the idle-spin skip. |
| `m6502/`, `m6809/`, `musashi/`, `z80/` | headers only | Declarations for cores AAE's dispatch names but tacscan never runs. **The `.c` files are not here.** |
| `aae_fast.h`, `aae_perf.h`, `aae_access_count.h` | 150 | Section attributes and opt-in instrumentation. |

## `game/tacscan/` — the worked example

| file | ~lines | what it is |
|---|---|---|
| `Makefile` | 170 | Five targets: `uvm2`, `host`, `host-prof`, `sim`, `snd`. Every flag commented. |
| `src/main.c` | 125 | The frame loop, in 20 lines, plus a telemetry block. |
| `src/aae_machine.c` | 137 | **The `driver[]` row, `getport()` and the ROM load.** The heart of an AAE port. |
| `src/aae_stubs.c` | 53 | No-ops for the AAE subsystems this game never enters. |
| `src/tacscan_romtable.h` | 49 | Generated: the romset name and the `aae_rom_op` table. |
| `src/samples.c`, `src/ts_audio.c` | 120 | AAE's sample interface → the SDK's, the `.vsm` bundle load, and the fork that sends each sound to the console or to the jack. |
| `src/ts_jack.c/.h` | 220 | The 16-bit jack path: the KSFX bundle in PSRAM and a 10-voice mixer. The header says why it exists; the `.c` says why ten. |
| `tools/wav_to_pcm.py` | 150 | `samples/*.wav` → `build/tacscan.pcm`, 16-bit at 32 kHz. Shares its gains with the `.vsm` generator. |
| `tools/jack_probe.c/.h` | 150 | Runs the real mixer on a desktop and writes a `.wav`: `make jack-preview`. |
| `src/libc_stub.c`, `include/*.h` | 200 | A freestanding libc subset. **Dropped on the `.um2` path** (newlib wins); the headers stay. |
| `tools/host_test.c`, `mz80_prof.c` | 200 | The desktop harness and the Z80 opcode profile. |
| `tools/wav_to_vsmp.py`, `audio2vsmp.py` | 350 | `samples/*.wav` → `build/tacscan.vsm`. |
| `roms/`, `samples/` | — | The romset and the 22 source sounds. |

## `examples/physics_demo/`, `soft_demo/`, `bone_demo/`, `scene_demo/`, `fx_demo/`, `playroom/`, `occlusion_demo/`, `geometry_card/`

| dir | what it is |
|---|---|
| `physics_demo` | Crates and balls under gravity in a pit: drop them, shoot them. Hard knocks and shots dent crates, the third shot shatters one and its blast scatters the rest, every hard contact throws sparks, and a shot leaves a mark on what it hits; hits sound (vpyimpact). A door on a hinge, and pyramids and wedges as convex hulls (button 3 drops crate, pyramid, wedge in turn). vpyphys + vpyfx + vpy3d with mesh occlusion, dents and marks. |
| `soft_demo` | A flag on a pole flying in a wind the stick sets, a jelly blob that keeps its area (button 1 drops it, 2 punches it), a jelly cube (3). vpysoft + vpy3d. |
| `bone_demo` | A 13-bone figure walking and running (two clips blended by the stick, phase-shared), up and down steps with feet placed by two-bone IK, a wave clip on one arm. vpybone + vpyik + vpy3d. |
| `scene_demo` | A scene built only from vpyent entities (crates, balls, walls) under an orbiting camera: one call draws it near to far through the occluder, one steps it; a turning two-faced 3D sign, words painted on the floor, billboard labels over the newest bodies; shots dent and mark through the entity; impacts heard from the camera, in stereo on the UVMC2's jack. |
| `fx_demo` | A turning shape that comes apart from where it is shot — a wave from the hit, the far side still whole — and the next one assembling edge by edge from flying pieces, handed over to the mesh when the last lands. Cube, octahedron, pyramid. vpyfx + vpy3d ray. `tools/host_render.c` renders a scripted session to SVG. |
| `playroom` | A small game through the whole SDK: a 13-bone figure walks a hub (blended walk/run, IK feet on steps, vpycam) to four rooms — CRATES (vpyphys/vpyent: knock blocks off a pad), JELLY (vpysoft: steer a blob with the wind), SHAPES (vpyfx disintegrate/assemble), FLYER (terrain, fog, LOD, Doppler on the jack) — each with a card saying what to do; the pieces earned assemble on pedestals and open a finale. Tables sized for it in its Makefile; `tools/host_render.c` plays a scripted session (`ROOM=n`, `IN=...`). |
| `occlusion_demo` | Three turning meshes, one swinging through the others, with occlusion on and off. |
| `geometry_card` | A test card to photograph: is a unit the same size in x and y, and where does the glass end. |

What they draw, made on the computer by their own code (`docs/img/make.sh`):

| physics_demo | soft_demo | bone_demo |
|---|---|---|
| ![physics_demo](img/physics_demo_260.svg) | ![soft_demo](img/soft_demo_100.svg) | ![bone_demo](img/bone_demo_60.svg) |

| scene_demo | fx_demo | playroom |
|---|---|---|
| ![scene_demo](img/scene_demo_60.svg) | ![fx_demo](img/fx_demo_118.svg) | ![playroom](img/playroom_260.svg) |

| occlusion_demo | occlusion_demo | geometry_card |
|---|---|---|
| ![occlusion_demo](img/occlusion_demo_60.svg) | ![occlusion_demo](img/occlusion_demo_61.svg) | ![geometry_card](img/geometry_card_10.svg) |

## `examples/curve_demo/`, `examples/animation_demo/`

| dir | what it is |
|---|---|
| `curve_demo` | Curves as one lit stroke: shapes from a function, beziers, a spline that moves, and the serpentine that shows whether long strokes stay parallel. Needs SDK v1.5.0. |
| `animation_demo` | A four-second film drawn by `tools/animate.py` and played as a recording of beziers. Needs SDK v1.5.0. |

## `examples/hello_uvmc2/`

| file | ~lines | what it is |
|---|---|---|
| `src/main.c` | 175 | The whole game: frame loop, ship, thrust, text, and an on-screen readout of the raw controller values. Copy this to start. |
| `Makefile` | 55 | The smallest build that produces a `.um2`. |
| `tools/text_metrics.c` | 80 | **How wide is a string?** libvpy's font advances by a per-glyph amount, so a string's width has to be measured, not computed. Links the real `vpy.c` against a fake sink and prints the width in VPy units plus the left edge for a centred line. |

Controls: **button 1** thrusts along the nose, **buttons 2/3** rotate, and the
stick rotates too once it has been seen near centre (see the stick guard in
`main.c` — a stick pinned at an extreme is ignored rather than spinning the ship
for ever).

---

## Question → file

| if you want to know… | read |
|---|---|
| how a game is built into a `.um2` | `sdk/uvm2-sdk/uvm2.mk`, then [02](02-assembling-a-project.md) |
| what a command is, and what it costs | `sdk/uvm2-sdk/uvm2_bus.h` (top 60 lines) |
| why a stroke looks the way it does | `sdk/vectrex-draw/src/ramp.rs` (top 250 lines) |
| the bus timing rule | `sdk/vectrex-bus/src/bus_stream.pio` (top 60 lines) |
| what the game may call | `sdk/vpy-c/include/vpy.h`, `sdk/pitrex-sim/include/vectrex/vectrexInterface.h` |
| where the game's API becomes SDK calls | `sdk/rp2350-sdk/sdk_rp2350.c` |
| which core does what | `sdk/uvm2-sdk/uvm2_core1.c` (top 40 lines) |
| why sound is injected into the draw list | `sdk/uvm2-sdk/uvm2_smp.h` (top 60 lines) |
| how the SD card is read, and its traps | `sdk/uvm2-sdk/uvm2_sd.c` (top 40 lines) |
| what PSRAM is safe for | `sdk/uvm2-sdk/uvm2_psram.c` (top 30 lines), `memmap_psram.ld` |
| what a frame actually costs | `sdk/uvm2-sdk/tools/uvm2_list_count.c` |
| how to read `uvm2_stats` on a running console, and how the probe is wired | [07](07-measuring.md) "Reading them over SWD", `sdk/uvm2-sdk/tools/stats.py` |
| how an arcade game is ported | [10](10-porting-an-aae-game.md), then `game/tacscan/src/aae_machine.c` |
| how to go from a MAME driver | [11](11-porting-from-mame.md) |
| what is calibrated per console, and how | [12](12-calibrating-a-console.md), then `sdk/uvm2-sdk/uvm2_config.h` |
| how a game gets the OPTIONS screen, the intro card, remappable buttons, a picture fitted to the tube | [14](14-options-intro-and-fit.md), then `sdk/uvm2-sdk/uvm2_config.h` and `uvm2_draw.h` |
| how to fill an area, or draw a shaded image, on a vector screen | [04](04-drawing.md) "Raster images and filled shapes", then `sdk/vpy-c/include/vpy.h` |
| why a solid is see-through, or the occluder seems not to work | `sdk/vpy-c/include/vpy3d.h` ("ONE SOLID HIDING ANOTHER"), then [08](08-api-reference.md) "3D" |
| what shape a unit is on the glass, and where the glass ends | `examples/geometry_card/src/main.c`, photographed; [08](08-api-reference.md) "3D" |
| how to draw a curve, and what it costs | [16](16-curves-films-and-music.md), then `sdk/docs/curves.md` |
| how to make a film, or a song for it | [16](16-curves-films-and-music.md), then `sdk/docs/animation.md`, `sdk/docs/music.md` |
| how to build for a PiTrex, and use its WiFi and Bluetooth | [17](17-pitrex.md), then `sdk/docs/pitrex.md` |
| what the console really draws, measured from outside | [18](18-camera-and-scope.md) |
| why text leans into diagonals on some consoles | [12](12-calibrating-a-console.md), "The zero" |

## Files whose *comments* are the documentation

These are worth reading in full even if you never touch the code. They were
written as the record of what was measured, and several of them contain facts
that exist nowhere else:

`uvm2_bus.h` · `uvm2_smp.h` · `bus_stream.pio` · `ramp.rs` (the constants) ·
`uvm2_config.h` · `uvm2.mk` · `memmap_psram.ld` · `aae_memdispatch.h`
