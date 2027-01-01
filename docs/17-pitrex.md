# 17 — The same game on a PiTrex, with WiFi and Bluetooth

A PiTrex is a Raspberry Pi Zero in the cartridge slot. A game of this kit builds for it with the same
Makefile, for the Pi Zero 2 W and for the first Pi Zero W. The whole guide is
`sdk/docs/pitrex.md` ([online](https://github.com/tullulah/uvmc2-sdk/blob/main/docs/pitrex.md));
this is the short version.

## The card

The menu, the radios and the tools are in
[github.com/tullulah/pitrex](https://github.com/tullulah/pitrex): `make` there builds a card for both
boards. It needs GCC 10.3 (gnu-rm) and Rust.

## A game

```sh
export PITREX_BM=/path/to/pitrex/build/baremetal
export PITREX_TOOLCHAIN=/path/to/gcc-arm-none-eabi-10.3/bin
cd examples/curve_demo
make pitrex                          # build_pitrex/curve_demo.img, Zero 2
make pitrex PITREX_BOARD=zero1       # build_pitrex1/curve_demo.img, first Zero
```

To go in the menu, package it ([15](15-packages.md)).

## WiFi

Put your network in the card's `config/wifi.cfg` (there is a `.example`), then **Settings > WiFi**.
It shows the console's address. With the console in the menu, a program goes over with no card in
hand:

```sh
python3 pitrex/wifi/tools/wifipush.py --save games/mygame.img <address> mygame.img
python3 pitrex/wifi/tools/wifipush.py --launch games/mygame.img <address>
```

There is no password on this: any machine on the same network can do it. Keep it to a network of
your own.

## Bluetooth

**Settings > Bluetooth**, then CONTROLLERS or AUDIO with the device in pairing mode, and button 4 on
its name. Controllers that speak Sony's format work (tried with a DualSense). So do ordinary
Bluetooth speakers and headphones. Bluetooth LE devices do not.

## In the game

Build with `PITREX_WITH=/path/to/pitrex/netmon/guest.mk` and the radios stay on while it runs. The
source does not change: the controller arrives as the console's own, and the jack's sound goes to the
speaker. Without it the menu switches the radios off before starting the game.

What differs from a UVMC2:

* the first Zero has **one core**: the game and the beam share each 20 ms, so measure there;
* on the first Zero, a game built before SDK v1.6.0 plays its recorded sound slow on the console's speaker: build it again;
* there is no PSRAM to think about, and no 496 KB limit;
* its settings are in `config/`, where the UVMC2 uses `.conf/`;
* code for this board alone goes inside `#ifdef UVM2_PITREX`.
