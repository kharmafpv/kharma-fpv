# KHARMA FPV firmware for RadioMaster TX16S MK3

**English** | [한국어](README.ko.md)

An unofficial fork of [EdgeTX](https://github.com/EdgeTX/edgetx) 2.12.5 with a redesigned interface.

It keeps the menus, functions and controls of EdgeTX and replaces the way they look: rounded cards, larger
spacing, clear line icons, and a palette of near-black, gray and white. Red is used for warnings. Flight
information is on one built-in screen, so no Lua widget is needed for it. Nine voices are included, and you select them
by name.

![Default screens, Dark theme](docs/kharma/screens.png)

![White theme](docs/kharma/white.png)

![Model settings and menu](docs/kharma/settings.png)

![Power on, power off, USB, bootloader, channel monitor and statistics](docs/kharma/system.png)

*Images from the simulator.*

> [!IMPORTANT]
> This is **not** an official EdgeTX release and is not supported by the EdgeTX team or by RadioMaster.
> Please do not report problems with this fork to EdgeTX.

## Before you use it

> [!WARNING]
> **RadioMaster TX16S MK3 only.** Do not install this firmware on a TX16S, TX16S MK2 or any other radio.
> The hardware is different, and the radio may not start.

- **Based on EdgeTX 2.12.5 only.** Fixes and features of newer EdgeTX versions are not included.
- **Back up first.** Copy the whole SD card, including `MODELS` and `RADIO`, before you install or go back.
- **Test with the propellers removed**: switches, arming, failsafe, telemetry and voice alerts.
- Modified firmware can fail in ways the official release does not. You use it at your own risk.
- To go back, install the official [EdgeTX 2.12.5](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.5) and
  restore your backup.

## Install

Download both files from the [latest release](https://github.com/kharmafpv/kharma-fpv/releases):

| File | What it is |
|---|---|
| `kharma-tx16smk3-<version>.uf2` | Firmware |
| `kharma-sdcard-<version>.zip` | SD card content: voices, model images and Lua apps |

If you already use KHARMA FPV, the [changelog](docs/kharma/CHANGELOG.md) says which parts changed.

**1. Back up the SD card.** Connect the radio by USB, choose *USB Storage*, and copy everything to your computer.

**2. Copy the SD card content.** Unzip the file and copy the folders inside it to the root of the SD card. Files with
the same name are replaced; your models and settings are not in the file. If `SCRIPTS/TOOLS/elrsV3.luac` exists on
the card, delete it. An SD card reader is much faster than the radio's USB connection.

**3. Install the firmware.**

1. Turn the radio off.
2. Hold both horizontal trims inward (toward each other) and turn the radio on. The bootloader opens.
3. Connect USB. A drive named `EDGETX_UF2` appears. If it does not, install the official EdgeTX 2.12.5 first.
4. Copy the `.uf2` file to `EDGETX_UF2`. Do not eject the SD card drive before the copy ends.
5. When the radio shows `Writing complete`, unplug USB. The radio restarts.

**4. Check everything with the propellers removed** before you fly.

## Which version is this?

| | |
|---|---|
| Forked from | [EdgeTX/edgetx](https://github.com/EdgeTX/edgetx) |
| KHARMA FPV version | **0.2.0**. The version of each part is on the last tab of **Radio Settings** |
| Base version | **EdgeTX 2.12.5** (tag [`v2.12.5`](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.5), commit `0ebe2e98b`) |
| Branches | `main` for releases, `develop` for daily work |
| Target radio | RadioMaster TX16S MK3 (800x480) |

### Why not the latest version?

This fork supports **2.12.5 only** for now. With the newer 2.12.6, switches and the screen froze during use on
the author's TX16S MK3. The freezes went away after returning to 2.12.5, so the work stays on that version.
This is the experience on one radio; the cause has not been identified.

## Status

The author uses it on a TX16S MK3. Screens, voices and the ExpressLRS script were checked there. That is one radio
and a short time, so do your own checks before you fly. The *No SD card* and *Emergency mode* screens were only
checked on a computer.

## Supported versions

| Part | Supported now | Later versions |
|---|---|---|
| EdgeTX | 2.12.5 | Added after testing on a radio |
| ExpressLRS settings script (`elrsV3.lua`) | Lua r16, tested with ExpressLRS 3.6.4 on the internal dual-band module | One file per version in [tools/elrs-theme](tools/elrs-theme/README.md) |
| Model Locator by RSSI | 1.12 | |

Branches, release names and the steps to add a version are in [docs/kharma/VERSIONS.md](docs/kharma/VERSIONS.md). Changes in each release are in the
[changelog](docs/kharma/CHANGELOG.md).

## What is different from EdgeTX

Menus, page order, keys and touch gestures work as in EdgeTX 2.12.5. These things are different:

| | EdgeTX 2.12.5 | This fork |
|---|---|---|
| Themes | Theme files on the SD card | **Dark** and **White**, built in. Theme files on the SD card are not used |
| Screens of a new model | One empty screen | Four ready-made screens (see below) |
| Flight information | Add widgets yourself | Built-in **Glance** widget |
| Top bar | Widgets of your choice | Same, with voltage, volume, GPS, signal and battery in one row next to the clock by default |
| Item menus | Window in the middle | Sheet at the bottom of the screen |
| Startup warnings (throttle, switches) | Message in the theme colors | Red full-screen warning, two designs |
| Power on | Logo | Logo with a bar that shows how much of the splash time has passed |
| Channel monitor | Output and mixer bars in two colors | One card per channel: white bar for the output, gray bar for the mixer |
| Statistics | Table and throttle graph | Cards for the times, three timers and the throttle graph |
| Model list | Border on the model in use | Check mark on the model in use, border on the one you selected |
| Voice | Language list | Nine voices, listed by folder name (see [Voices](#voices)) |
| Logo button | EdgeTX logo | KHARMA FPV logo. It still opens the quick menu |

### Change the theme

Open the quick menu with the logo at the top left, then **Radio Settings** and the **Themes** tab (palette
icon). Tap **Dark** or **White**. The whole interface changes at once and the choice is saved.

### Change the warning screen

On the same **Themes** page, tap **Type A** or **Type B** under *Warning screen*.

![Warning screens Type A and Type B](docs/kharma/warnings.png)

### Default screens

New models start with these screens. Swipe left or right to change between them.

1. **Glance** with the model picture
2. Timer, channels and model picture, with sliders and trims
3. **Glance** without the picture, with larger battery and signal values
4. All channels

Models you already have keep their own screens. To change them, open **UI Setup** in the quick menu.

### Glance

Glance needs a full-screen layout (`Full screen` or `App mode`) with sliders and trims off. It has these options:

| Option | Meaning | Default |
|---|---|---|
| Cells | Number of battery cells. 0 finds it from the voltage | 0 |
| Low cell | Low battery limit per cell, in 0.01 V | 350 (3.50 V) |
| Low signal | Low link quality limit, in % | 70 |
| Picture | Show the model picture | On |

It reads the telemetry sensors `RxBt`, `RQly`, `1RSS`, `TPWR`, `Capa`, `Curr` and `Sats`, the names used by
ExpressLRS and Crossfire. Run **Discover new** on the model's Telemetry page first. A value without a
sensor shows `--`. Glance only displays values: set up your voice alarms as usual.

If your SD card has a Lua widget that is also named Glance, delete `WIDGETS/Glance/main.lua`. Otherwise the
Lua version replaces the built-in one.

## Voices

Nine voices are included. All of them are 1.2 times faster than normal speech.

| Folder | Language | Voice | Effect |
|---|---|---|---|
| `english-nana` (default) | English | Haruka Nana | None |
| `english-nana-computer` | English | Haruka Nana | Ship computer |
| `english-nana-radio` | English | Haruka Nana | Radio |
| `english-mitama` | English | Akatsuki Mitama | None |
| `english-mitama-computer` | English | Akatsuki Mitama | Ship computer |
| `english-mitama-radio` | English | Akatsuki Mitama | Radio |
| `english-bella-computer` | English | Bella | Ship computer |
| `english-bella-radio` | English | Bella | Radio |
| `korean-female` | Korean | Female voice | None |

Nana and Mitama speak English with a Japanese accent. Until you select a voice, the radio uses the folder `en`, which
holds the same files as `english-nana`.

Made with VOICEVOX:春歌ナナ, VOICEVOX:暁記ミタマ (non-commercial use only), Kokoro-82M (Bella) and the EdgeTX sound pack
(Korean). Terms: [sdcard/SOUNDS/CREDITS.md](sdcard/SOUNDS/CREDITS.md).

### Select a voice

Press **SYS**, open **Radio Settings** and scroll down to **Voice**, between *Country code* and *Text language*. The list
shows the folders in `/SOUNDS`. The new voice says hello as soon as you select it.

![Voice list, and the selected voice](docs/kharma/voice.png)

### Add your own voice

Make a folder in `/SOUNDS` named `language-voice` or `language-voice-effect`, for example `german-anna`:

- Start with the English name of the language in lower case (`english`, `korean`, `german`). It decides how
  numbers are read.
- Use 24 characters or fewer.
- Use the same file names as the EdgeTX sound packs.

Two-letter folders such as `en` still work. They are hidden while a named voice of the same language exists. If
the selected folder is missing, the radio uses the two-letter folder of its voice language.

## SD card content

The folder [`sdcard`](sdcard) in this repository and `kharma-sdcard-<version>.zip` in the release have the same content:

- `SOUNDS`: voices
- `IMAGES`: model images
- `SCRIPTS`: the ExpressLRS settings script and Model Locator
- `kharma-versions.txt`: versions of these parts, shown on the version page

Copying thousands of small sound files over the radio's USB connection is slow: about 270 MB took half an hour.
You can leave out the voices you do not want.

## Apps

Two Lua apps have a matching design. They follow the Dark and White themes and are in the SD card content.

![ExpressLRS and Model Locator](docs/kharma/apps.png)

- **ExpressLRS settings** (Lua r16). Touch works on the row you tap, and commands such as Bind need two taps. See
  [tools/elrs-theme](tools/elrs-theme/README.md).
- **Model Locator by RSSI** 1.12. The changed file is [app.lua](tools/locator-theme/app.lua).

Other Lua tools keep their own look.

## License

Like EdgeTX, this firmware is licensed under the **GNU General Public License, version 2**. See
[LICENSE](LICENSE). It comes with no warranty. The copyright notices of EdgeTX and of the projects it is based
on (OpenTX, th9x, er9x, gruvin9x) are kept in the source files. If you share a build of this firmware, you must
also offer its source code under the same license. Files changed by this fork carry a "Modified by KHARMA FPV"
note with the date. The icons in `radio/src/bitmaps/800x480` were also replaced in December 2026.

These parts have their own terms. Sources and full texts are in [docs/kharma/licenses](docs/kharma/licenses/README.md).

| Part | License |
|---|---|
| [Inter](https://github.com/rsms/inter) font (interface text) | [SIL Open Font License 1.1](radio/src/fonts/Inter/OFL.txt) |
| [Antonio](https://fonts.google.com/specimen/Antonio) font (logo and warning screens) | [SIL Open Font License 1.1](radio/src/fonts/Antonio/OFL.txt) |
| [Lucide](https://lucide.dev) icons | [ISC License](docs/kharma/licenses/Lucide-ISC.txt) |
| ExpressLRS script and Model Locator | GPLv2, changes are marked in the files. The ExpressLRS project itself is GPLv3 |
| Voice packs | Different terms for each voice. Nana and Mitama are **not GPL**, and Mitama is for non-commercial use only. See [sdcard/SOUNDS/CREDITS.md](sdcard/SOUNDS/CREDITS.md) |
| Model logos and emblems | **Not GPL**, property of their owners, see [sdcard/IMAGES/README.md](sdcard/IMAGES/README.md) |

## Acknowledgements

Thanks to the [EdgeTX](https://edgetx.org) team and community, whose work this fork is built on.
Some icon assets are provided by [ICONS8](https://icons8.com).
