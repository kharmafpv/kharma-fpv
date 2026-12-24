# KHARMA FPV firmware for RadioMaster TX16S MK3

An unofficial fork of [EdgeTX](https://github.com/EdgeTX/edgetx) with a redesigned interface in dark and white.

> [!IMPORTANT]
> This is **not** an official EdgeTX release and is not supported by the EdgeTX team.
> Please do not report problems with this fork to EdgeTX.

## Which version is this?

| | |
|---|---|
| Forked from | [EdgeTX/edgetx](https://github.com/EdgeTX/edgetx) |
| Base version | **EdgeTX 2.12.5** (tag [`v2.12.5`](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.5), commit `0ebe2e98b`) |
| Branch | `kharma-2.12.5` |
| Target radio | RadioMaster TX16S MK3 (800x480) |

### Why not the latest version?

This fork is made for **2.12.5 only**. With the newer 2.12.6, switches and the screen froze during use on
the author's TX16S MK3. The freezes went away after returning to 2.12.5, so the work stays on that version.
This is the experience on one radio; the cause has not been identified.

## Status

Work in progress. The new interface is being built and tested in the simulator, and there is no firmware
download yet.

## What changes

- New look for the whole interface, with **Dark** and **White** built in
- Volume, GPS, signal and battery status in one row next to the clock
- Menus, screen order and controls stay the same as in EdgeTX 2.12.5
- A default SD card set in [`sdcard`](sdcard): voice packs and model images

## SD card content

Copy the folders inside [`sdcard`](sdcard) to the root of the radio's SD card. Files with the same name are
replaced, so make a backup first.

- `SOUNDS/en`: default voice, English prompts by VOICEVOX:春歌ナナ
- `SOUNDS/jp`: English prompts by VOICEVOX:暁記ミタマ
- `SOUNDS/ko`: Korean prompts, female voice at 1.2x speed
- `IMAGES`: model images

## Safety

Modified firmware can fail in ways the official release does not. Back up your models and settings, and test
everything **with the propellers removed** before you fly: switches, failsafe, arming, and voice alerts.
You use this firmware at your own risk. To go back, install the official
[EdgeTX 2.12.5](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.5).

## License

Like EdgeTX, this firmware is licensed under the **GNU General Public License, version 2**. See
[LICENSE](LICENSE). It comes with no warranty. The copyright notices of EdgeTX and of the projects it is based
on (OpenTX, th9x, er9x, gruvin9x) are kept in the source files. Changes made in this fork are recorded in the
commit history of the `kharma-2.12.5` branch.

Some SD card files have their own terms and are **not** covered by the GPL:

- Voice packs: see [sdcard/SOUNDS/CREDITS.md](sdcard/SOUNDS/CREDITS.md)
- Logos and emblems: see [sdcard/IMAGES/README.md](sdcard/IMAGES/README.md)

## Acknowledgements

Thanks to the [EdgeTX](https://edgetx.org) team and community, whose work this fork is built on.
Some icon assets are provided by [ICONS8](https://icons8.com).
