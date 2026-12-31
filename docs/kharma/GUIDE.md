# KHARMA FPV guide

**English** | [한국어](GUIDE.ko.md) | [Download and install](../../README.md)

## Before you use it

> [!WARNING]
> **Use only the file listed for your radio.** The hardware is different, and a radio with the wrong file may not start.

| Radio | Screen | File | Status |
|---|---|---|---|
| RadioMaster TX16S MK3 | 800x480 | `kharma-tx16smk3-<version>.uf2` | Used on a radio |
| RadioMaster GX15 | 480x320 | `kharma-gx15-<version>.uf2` | **Untested.** Simulator only |
| RadioMaster GX15 Max | 480x320 | `kharma-gx15-<version>.uf2` | **Untested.** Expected to work: same file as the GX15, only the gimbals and the case differ |
| RadioMaster TX16S MK2 | 480x272 | `kharma-tx16s-<version>.bin` | **Untested.** Simulator only |
| RadioMaster TX16S MK1 (the original TX16S) | 480x272 | `kharma-tx16s-<version>.bin` | **Untested.** Expected to work: EdgeTX has one firmware for the MK1 and MK2 |

Do not use these files on any other radio.

- **Based on EdgeTX 2.12.5 only.** Fixes and features of newer EdgeTX versions are not included.
- **Back up first.** Copy the whole SD card, including `MODELS` and `RADIO`, before you install or go back.
- **Charge the radio battery before flashing.** If power is lost while writing, the radio may not start.
- **Test with the propellers removed**: switches, arming, failsafe, telemetry and voice alerts.
- Modified firmware can fail in ways the official release does not. You use it at your own risk.
- To go back, install the official [EdgeTX 2.12.5](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.5) and
  restore your backup.

## Which version is this?

| | |
|---|---|
| Forked from | [EdgeTX/edgetx](https://github.com/EdgeTX/edgetx) |
| KHARMA FPV version | **0.4.0**. The version of each part is on the last tab of **Radio Settings** |
| Base version | **EdgeTX 2.12.5** (tag [`v2.12.5`](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.5), commit `0ebe2e98b`) |
| Branches | `main` for releases, `develop` for daily work |
| Target radios | RadioMaster TX16S MK3. GX15, GX15 Max, TX16S MK2 and TX16S MK1 are untested |

### Why not the latest version?

This fork supports **2.12.5 only** for now. With the newer 2.12.6, switches and the screen froze during use on
the author's TX16S MK3. The freezes went away after returning to 2.12.5, so the work stays on that version.
This is the experience on one radio; the cause has not been identified.

## Status

The author uses it on a TX16S MK3. Screens, voices and the ExpressLRS script were checked there. That is one radio
and a short time, so do your own checks before you fly. The GX15 (and GX15 Max) and TX16S (MK1 and MK2) files have never been
installed on a radio. The *No SD card* and *Emergency mode* screens were only checked on a computer.

## Supported versions

| Part | Supported now | Later versions |
|---|---|---|
| EdgeTX | 2.12.5 | Added after testing on a radio |
| ExpressLRS settings script (`elrsV3.lua`) | Lua r18, expected to work with ExpressLRS 3.0.0 to 4.1.0, tested on a real device with 3.6.4 only ([table](../../README.md#expresslrs-elrs)) | One file per version in [tools/elrs-theme](../../tools/elrs-theme/README.md) |
| Model Locator by RSSI | 1.12 | |

Branches, release names and the steps to add a version are in [docs/kharma/VERSIONS.md](VERSIONS.md). Changes in each release are in the
[changelog](CHANGELOG.md).

## What is different from EdgeTX

![Model settings and model list](settings.png)

![Power on, power off, USB, bootloader, channel monitor and statistics](system.png)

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
| Voice | Language list | Ten voices, listed by folder name (see [Voices](#voices)) |
| Logo button | EdgeTX logo | KHARMA FPV logo. It still opens the quick menu |

### Change the theme

Open the quick menu with the logo at the top left, then **Radio Settings** and the **Themes** tab (palette
icon). Tap **Dark** or **White**. The whole interface changes at once and the choice is saved.

### Change the warning screen

On the same **Themes** page, tap **Type A** or **Type B** under *Warning screen*.

![Warning screens Type A and Type B](warnings.png)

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

Ten voices are included. All of them are 1.2 times faster than normal speech. `english-bella` is new in 0.4.0.

| Folder | Language | Voice | Effect |
|---|---|---|---|
| `english-nana` (default) | English | Haruka Nana | None |
| `english-nana-computer` | English | Haruka Nana | Ship computer |
| `english-nana-radio` | English | Haruka Nana | Radio |
| `english-mitama` | English | Akatsuki Mitama | None |
| `english-mitama-computer` | English | Akatsuki Mitama | Ship computer |
| `english-mitama-radio` | English | Akatsuki Mitama | Radio |
| `english-bella` | English | Bella | None |
| `english-bella-computer` | English | Bella | Ship computer |
| `english-bella-radio` | English | Bella | Radio |
| `korean-female` | Korean | Female voice | None |

The English voices say "Welcome to KHARMA FPV" when the radio starts. The Korean voice keeps the greeting of EdgeTX.
Nana and Mitama speak English with a Japanese accent. Until you select a voice, the radio uses the folder `en`, which
holds the same files as `english-nana`.

Made with VOICEVOX:春歌ナナ, VOICEVOX:暁記ミタマ (non-commercial use only), Kokoro-82M (Bella) and the EdgeTX sound pack
(Korean). Terms: [sdcard/SOUNDS/CREDITS.md](../../sdcard/SOUNDS/CREDITS.md).

### Select a voice

Press **SYS**, open **Radio Settings** and scroll down to **Voice**, between *Country code* and *Text language*. The list
shows the folders in `/SOUNDS`. The new voice says hello as soon as you select it.

![Voice list, and the selected voice](voice.png)

### Add your own voice

Make a folder in `/SOUNDS` named `language-voice` or `language-voice-effect`, for example `german-anna`:

- Start with the English name of the language in lower case (`english`, `korean`, `german`). It decides how
  numbers are read.
- Use 24 characters or fewer.
- Use the same file names as the EdgeTX sound packs.

Two-letter folders such as `en` still work. They are hidden while a named voice of the same language exists. If
the selected folder is missing, the radio uses the two-letter folder of its voice language.

## SD card content

The folder [`sdcard`](../../sdcard) in this repository and `kharma-sdcard-<version>.zip` in the release have the same content:

- `SOUNDS`: voices
- `IMAGES`: model images
- `SCRIPTS`: the ExpressLRS settings script and Model Locator
- `kharma-versions.txt`: versions of these parts, shown on the version page

Copying many small files over the radio's USB connection can be slow.
You can leave out the voices you do not want.

## Apps

Two Lua apps have a matching design. They follow the Dark and White themes and are in the SD card content.

![ExpressLRS and Model Locator](apps.png)

- **ExpressLRS settings** (Lua r18). Touch works on the row you tap, and commands such as Bind need two taps. See
  [tools/elrs-theme](../../tools/elrs-theme/README.md).
- **Model Locator by RSSI** 1.12. The changed file is [app.lua](../../tools/locator-theme/app.lua).

Other Lua tools keep their own look.

## License

Like EdgeTX, this firmware is licensed under the **GNU General Public License, version 2**. See
[LICENSE](../../LICENSE). It comes with no warranty. The copyright notices of EdgeTX and of the projects it is based
on (OpenTX, th9x, er9x, gruvin9x) are kept in the source files. If you share a build of this firmware, you must
also offer its source code under the same license. Files changed by this fork carry a "Modified by KHARMA FPV"
note with the date. The icons in `radio/src/bitmaps/800x480` and `radio/src/bitmaps/480x272` were also replaced in December 2026.

These parts have their own terms. Sources and full texts are in [docs/kharma/licenses](licenses/README.md).

| Part | License |
|---|---|
| [Inter](https://github.com/rsms/inter) font (interface text) | [SIL Open Font License 1.1](../../radio/src/fonts/Inter/OFL.txt) |
| [Antonio](https://fonts.google.com/specimen/Antonio) font (logo and warning screens) | [SIL Open Font License 1.1](../../radio/src/fonts/Antonio/OFL.txt) |
| [Lucide](https://lucide.dev) icons | [ISC License](licenses/Lucide-ISC.txt) |
| ExpressLRS script and Model Locator | GPLv2, changes are marked in the files. The ExpressLRS project itself is GPLv3 |
| Voice packs | Different terms for each voice. Nana and Mitama are **not GPL**, and Mitama is for non-commercial use only. See [sdcard/SOUNDS/CREDITS.md](../../sdcard/SOUNDS/CREDITS.md) |
| Model logos and emblems | **Not GPL**, property of their owners, see [sdcard/IMAGES/README.md](../../sdcard/IMAGES/README.md) |
