# 19 — Making a game with Claude

You can make a Vectrex game by describing it. This kit is arranged for that: `CLAUDE.md` tells an
assistant what is here and which rules not to break, and the pages of `docs/` are written to be
looked up one at a time.

It works with [Claude Code](https://claude.com/claude-code). Other assistants that read files and run
commands can follow the same pages.

## Setting it up

```sh
git clone --recursive https://github.com/tullulah/uvmc2-starter-kit.git
cd uvmc2-starter-kit
./setup.sh
claude
```

Start it **in the kit's folder**, where it finds `CLAUDE.md`. If `./setup.sh --check` complains, ask
Claude to sort that out first.

## The first request

Say what the game is, how it is controlled and what to copy from. For example:

> Make a new game in `game/orbit`, starting from `examples/hello_uvmc2`. A ship circles a planet at
> the centre. Button 1 pushes it outwards, gravity pulls it in. Rocks come from the edges; touching
> one loses a life, three lives. Score at the top. Draw the planet and its orbit as curves. Build it
> with `make uvm2` and tell me what to try.

What helps:

* **One step at a time.** Something that moves, then what can hit it, then sound, then a title.
  Build and look after each.
* **Say what it should feel like**, not only what it should do: "heavier", "the jump should hang a
  little".
* **Think in lines.** Ask for outlines and few of them. If the picture flickers, ask what the frame
  costs.
* **Point to the page** if it guesses: "read `docs/16`, then do the curves again".

## Letting it see

Claude cannot see the tube, and a game that compiles may still look wrong. Give it eyes, whichever
you have:

| you have | it can | |
|---|---|---|
| only the computer | draw frames of the game to pictures and look at them | `sdk/tools/shot/shot.py examples/fx_demo 60,118` |
| a UVMC2 and a USB cable | copy the game, start it, read its variables and messages | [13](13-usb-upload-and-debug.md) |
| a PiTrex on your WiFi | the same, with no cable | [17](17-pitrex.md) |
| a webcam | photograph the screen, change a value, photograph it again | [18](18-camera-and-scope.md) |

With the console connected and a camera on it, "the left side trembles, find out why" is a request it
can work through without you.

Two things only you can tell it: whether it **flickers** to the eye, and whether it is **fun**. Say
the first precisely: what, where, and since which change.

## When it goes wrong

* **Nothing on the screen.** Ask it to check that the game ends its frames through libvpy, and to
  read `uvm2_stats` (`dropped` must be 0).
* **Text leans or comes apart on every game.** It is the console, not the game: calibrate it
  ([12](12-calibrating-a-console.md)). Do not let anybody "fix" it in the code.
* **It keeps changing beam constants.** Stop it. Those were measured, and `CLAUDE.md` says so.
* **It says it is done.** Ask what it checked, and where. Built, run on the computer and seen on a
  console are three different things.

## Pictures, film and music

An assistant is good at the long middle part: turning a storyboard into drawing code, scene by scene,
with a preview for each ([16](16-curves-films-and-music.md)). Agree the storyboard and the first two
scenes before it does the rest. For music, keep the service's key in the environment, never in a file
that could be committed, and remember that each request costs money: say how many it may make.

## Before you publish

* No ROMs, no keys, nobody else's characters or music.
* A package for every board: [15](15-packages.md).
* Try it on a console. If you have only one kind of board, say so in the notes.
