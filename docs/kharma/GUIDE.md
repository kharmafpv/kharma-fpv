# KHARMA FPV guide

**English** | [한국어](GUIDE.ko.md) | [README](../../README.md)

## Contents

| What you want to do | Document |
|---|---|
| **Install, update, or go back to EdgeTX** | [Install and update](INSTALL.md) |
| Write the firmware and SD card from the browser | [Radio update page](RADIO-UPDATE.md) |
| Change screens, Glance, theme, warning screen, your own logos | [Screens and themes](SCREENS.md) |
| Battery type, color limits, voice alerts | [Battery and signal](BATTERY.md) |
| Select a voice, add your own | [Voices](VOICES.md) |
| ELRS settings, find a lost model | [Apps](APPS.md) |
| Change PIDs, rates, filters and VTX | [Betaflight settings](BETAFLIGHT.md) |
| Changes in each version | [Changelog](CHANGELOG.md) |

On this page: [Before you use it](#before-you-use-it) · [Which version is this?](#which-version-is-this) · [What is different from EdgeTX](#what-is-different-from-edgetx) · [SD card content](#sd-card-content) · [License](#license)

## Before you use it

> [!WARNING]
> **Use only the file listed for your radio.** The hardware is different, and a radio with the wrong file may not start.

| Radio | Screen | File |
|---|---|---|
| RadioMaster TX16S MK3 | 800x480 | `kharma-tx16smk3-<version>.uf2` |
| RadioMaster TX16S MK2 | 480x272 | `kharma-tx16s-<version>.bin` |
| RadioMaster TX16S MK1 (the original TX16S) | 480x272 | `kharma-tx16s-<version>.bin` (same file as the MK2) |
| RadioMaster GX15 Max | 480x320 | `kharma-gx15-<version>.uf2` (same file as the GX15) |
| RadioMaster GX15 | 480x320 | `kharma-gx15-<version>.uf2` |

Do not use these files on any other radio.

- **Based on EdgeTX 2.12.6.**
- **Back up first.** Copy the whole SD card, including `MODELS` and `RADIO`, before you install or go back.
- **Charge the radio battery before flashing.** If power is lost while writing, the radio may not start.
- **Test with the propellers removed**: switches, arming, failsafe, telemetry and voice alerts.
- Modified firmware can fail in ways the official release does not. You use it at your own risk.
- To go back, install the official [EdgeTX 2.12.6](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.6) and
  restore your backup.

## Which version is this?

| | |
|---|---|
| Forked from | [EdgeTX/edgetx](https://github.com/EdgeTX/edgetx) |
| KHARMA FPV version | **0.7.1**. The version of each part is on the last tab of **Radio Settings** |
| Base version | **EdgeTX 2.12.6** (tag [`v2.12.6`](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.6), commit `d218bfefc`) |
| Target radios | RadioMaster TX16S MK3, TX16S MK2, TX16S MK1, GX15 Max, GX15 |

## Supported versions

| Part | Supported |
|---|---|
| EdgeTX | 2.12.6 |
| ExpressLRS settings script (`elrsV3.lua`) | Lua r18, for ExpressLRS 3.0.0 to 4.1.0 ([table](APPS.md#expresslrs-settings)) |
| Model Locator by RSSI | 1.12 |

Changes in each release are in the [changelog](CHANGELOG.md).

## What is different from EdgeTX

![Model settings and model list](settings.png)

![Power on, power off, USB, bootloader, channel monitor and statistics](system.png)

Menus, page order, keys and touch gestures work as in EdgeTX 2.12.6. These things are different:

| | EdgeTX 2.12.6 | This fork |
|---|---|---|
| Themes | Theme files on the SD card | **Dark** and **White**, built in. Theme files on the SD card are not used |
| Screens of a new model | One empty screen | [Four ready-made screens](SCREENS.md#default-screens) |
| Changing screens | A swipe stops at the last screen | [The screens go around](SCREENS.md#change-screens) and the number of the screen shows |
| Battery and signal | One color | [Green, yellow and red](BATTERY.md), with a battery type for each model |
| Flight information | Add widgets yourself | Built-in **Glance** widget |
| Top bar | Widgets of your choice | Same, with voltage, volume, GPS, signal and battery in one row next to the clock by default |
| Item menus | Window in the middle | Sheet at the bottom of the screen |
| Startup warnings (throttle, switches) | Message in the theme colors | Red full-screen warning, two designs |
| Power on | Logo | Logo with a bar that shows how much of the splash time has passed |
| Channel monitor | Output and mixer bars in two colors | One card per channel: white bar for the output, gray bar for the mixer |
| Statistics | Table and throttle graph | Cards for the times, three timers and the throttle graph |
| Model list | Border on the model in use | Check mark on the model in use, border on the one you selected |
| Voice | Language list | Ten voices, listed by folder name (see [Voices](VOICES.md)) |
| Logo button | EdgeTX logo | KHARMA FPV logo, or [your own](SCREENS.md#use-your-own-logos). It still opens the quick menu |

## SD card content

The folder [`sdcard`](../../sdcard) in this repository and `kharma-sdcard-<version>.zip` in the release have the same content:

- `SOUNDS`: voices
- `IMAGES`: model images, and [your own logos](SCREENS.md#use-your-own-logos)
- `SCRIPTS`: the ExpressLRS settings script and Model Locator
- `kharma-versions.txt`: versions of these parts, shown on the version page

Copying many small files over the radio's USB connection can be slow.
You can leave out the voices you do not want.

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
