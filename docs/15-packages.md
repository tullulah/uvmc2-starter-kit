# 15 — Shipping a game: the Universal Vectrex Package

From SDK v1.4.19 a game can ship as **one file for every board**: a `.uvp` holds the UVMC2's
`.um2`, the PiTrex's two images (Raspberry Pi Zero 2 W and the first Pi Zero) and the files
the game opens. The player copies it to the card, and the board installs it.

## Making one

```sh
make uvp      # -> build_uvp/<name>.uvp
python3 sdk/tools/uvp.py show build_uvp/<name>.uvp
```

`make uvp` builds every board it can (`make uvm2`, `make pitrex`,
`make pitrex PITREX_BOARD=zero1`) and packs what built. **Check `show`:** it lists the
boards inside, and one whose build failed is simply absent. The PiTrex builds need the
PiTrex toolchain and the baremetal tree (`sdk/pitrex/pitrex.mk` says where it looks for
them). Without them the package is UVMC2-only; `UVM2_NO_PITREX=1` skips those builds on
purpose.

## uvp.toml

Beside the Makefile. Only the menu group is required:

```toml
[package]
title       = "Kuroishi"            # default: the name, tidied
version     = "1.1"
author      = "Your name"
description = "One line for the menu."
menu        = "Originals"           # the menu group it goes in

[needs]
romsets = ["asteroid.zip"]          # what the player must bring, in roms/

[files]                             # data the game opens: path in the package = path here
"gamedata/kuroishi/KUROISHI.PAK" = "dist/KUROISHI.PAK"
```

The romset a port declares in its sources (`game_romset_name[]`) is filled in by itself.

**A package names its romset; it never carries it.** `uvp.py pack --with-roms` exists for
testing on your own card, writes `carries_roms` into the manifest, and such a file must not
be given to anyone.

## What happens on the card

* **Installing.** Copy the `.uvp` to the card's top. On a **UVMC2**, start the installer
  (`installer.um2`, built from `sdk/tools/installer/` with `make uvm2`) from the cartridge's
  menu; its firmware cannot install by itself. On a
  **PiTrex**, the menu installs whatever is waiting when it starts. Each package is deleted
  once installed. A failed one stays, and what it had copied is taken back. A new version
  of a game replaces the old one.
* **Where things go.** On a UVMC2 the `.um2` and the game's folders go at the card's top,
  where the game opens them. On a PiTrex the images go to `games/` and `piZero1/`, the data
  to `gamedata/`.
* **The record.** Every installed package leaves `.uvp/<id>.toml`: its manifest and the list
  of files it put on the card. The PiTrex menu lists its games from these records, so a
  card copied without that hidden folder has its games but no way to start them.
* **Uninstalling** removes exactly the listed files and the record. What the game wrote
  beside them (scores, saves) stays, and so does anything in `roms/`: the romset is the
  card's, not the game's.

The code is `sdk/uvm2-sdk/uvm2_uvp.c` (the same installer on every board) and
`sdk/tools/uvp.py`; the format is described at the top of `uvp.py`.
