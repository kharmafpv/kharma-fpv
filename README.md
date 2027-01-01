<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/kharma/images/logo-dark.svg">
    <img src="docs/kharma/images/logo-light.svg" width="180" alt="KHARMA FPV">
  </picture>
</p>

# KHARMA FPV firmware for RadioMaster radios

**English** | [한국어](README.ko.md)

An unofficial fork of [EdgeTX](https://github.com/EdgeTX/edgetx) 2.12.6 with a redesigned interface.

> [!TIP]
> **Install from your browser: <https://kharmafpv.github.io/kharma-fpv/>** (Radio update page 0.3.1)
> Writes the firmware and the SD card from Chrome or Edge on a computer, with only the voices and parts you choose. How to use it: [Radio update guide](docs/kharma/RADIO-UPDATE.md). You can also install by hand with the files below.

## Guide

| | |
|---|---|
| **[Install and update](docs/kharma/INSTALL.md)** | First installation, updates, going back to EdgeTX, troubleshooting |
| [Radio update page](docs/kharma/RADIO-UPDATE.md) | Write the firmware and SD card from the browser |
| [Screens and themes](docs/kharma/SCREENS.md) | Changing screens, Glance, full screen, themes, your own logos |
| [Battery and signal](docs/kharma/BATTERY.md) | Battery type, limits for green, yellow and red, voice alerts |
| [Voices](docs/kharma/VOICES.md) | Ten voices, adding your own |
| [Apps](docs/kharma/APPS.md) | ELRS settings, Model Locator |
| [Betaflight settings](docs/kharma/BETAFLIGHT.md) | PIDs, rates, filters and VTX on the radio |
| [All contents](docs/kharma/GUIDE.md) | Differences from EdgeTX, versions, license |

## Download

Latest version: **0.7.0**

| Radio | File |
|---|---|
| RadioMaster TX16S MK3 | [**kharma-tx16smk3-0.7.0.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.0/kharma-tx16smk3-0.7.0.uf2) |
| RadioMaster TX16S MK2 | [**kharma-tx16s-0.7.0.bin**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.0/kharma-tx16s-0.7.0.bin) |
| RadioMaster TX16S MK1 (the original TX16S) | [**kharma-tx16s-0.7.0.bin**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.0/kharma-tx16s-0.7.0.bin), same file as the MK2 |
| RadioMaster GX15 Max | [**kharma-gx15-0.7.0.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.0/kharma-gx15-0.7.0.uf2), same file as the GX15 |
| RadioMaster GX15 | [**kharma-gx15-0.7.0.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.0/kharma-gx15-0.7.0.uf2) |
| All radios: SD card content (voices, images, **ELRS settings screen**) | [**kharma-sdcard-0.7.0.zip**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.7.0/kharma-sdcard-0.7.0.zip) (381 MB) |

Get **the file for your radio and the SD card content**. Do not use the file of another radio: the radio may not start.
Older versions and checksums are on the [release page](https://github.com/kharmafpv/kharma-fpv/releases).

### Versions in 0.7.0

| Part | Version |
|---|---|
| EdgeTX | **2.12.6** |
| ELRS settings screen | **Lua r18**: [ELRS versions](#expresslrs-elrs) |
| Model Locator by RSSI | 1.12 |
| Firmware of the ELRS module and receivers | Not included |

## Install

> [!WARNING]
> Back up the SD card, charge the radio battery and remove the propellers first. If power is lost while writing, the radio may not start.
> [Before you use it](docs/kharma/GUIDE.md#before-you-use-it) has the risks and the supported radios.

### First installation

- **From the browser (recommended):** open <https://kharmafpv.github.io/kharma-fpv/> in Chrome or Edge, then write the firmware in step 1 and the SD card in step 2.
- **With the files:** follow [Install with the files](docs/kharma/INSTALL.md#install-with-the-files). The firmware of the TX16S MK2 and MK1 is installed [on the radio](docs/kharma/INSTALL.md#tx16s-mk2-and-mk1).

### Update from an older version

From the browser, the steps are the same as for the first installation. With the files, they depend on your version: [Update from an older version](docs/kharma/INSTALL.md#update-from-an-older-version).

To return to EdgeTX: [Go back to EdgeTX](docs/kharma/INSTALL.md#go-back-to-edgetx)

## ExpressLRS (ELRS)

The ELRS settings screen has the same design and is in the SD card content. It supports ExpressLRS **3.0.0 to 4.1.0** on the module, not 2.x or older.
How to use it: [apps guide](docs/kharma/APPS.md#expresslrs-settings).

![ELRS settings screen and Model Locator](docs/kharma/apps.png)

## Betaflight settings

Change the PIDs, rates, filters and VTX of a Betaflight aircraft on the radio, also on the TX16S MK3. It is an
option of the radio update page and not in the SD card zip file: [Betaflight guide](docs/kharma/BETAFLIGHT.md).

<img src="docs/kharma/images/betaflight/pids-800x480.png" width="400" alt="Betaflight settings screen, PIDs page (simulator)">

## Screens

![Default screens, Dark theme](docs/kharma/screens.png)

![White theme](docs/kharma/white.png)

GX15 (top) and TX16S MK2 (bottom):

![Default screens of the GX15 and TX16S MK2](docs/kharma/small-screens.png)

*Simulator screens.*

The battery and signal turn green, yellow and red ([settings](docs/kharma/BATTERY.md)):

![Normal, low and critical](docs/kharma/images/battery/levels.png)

## Common settings

- **Theme (Dark / White), warning screen and screen indicator:** logo at the top left › **Radio Settings** › **Themes** tab (palette icon)
- **Ten voices:** **SYS** button › **Radio Settings** › **Voice**
- **Battery type and alerts:** **MDL** button › **Telemetry** tab (antenna icon) › **Battery and signal**
- **Leave full screen:** hold the **RTN** button for about a second

The menus and controls are the same as in EdgeTX 2.12.6.

Special thanks to my **FPV crew**: **HanFPV** ([Instagram](https://www.instagram.com/hanfpv_/) · [YouTube](https://www.youtube.com/@hanfpv)),
**경희궁카이** ([Instagram](https://www.instagram.com/gungkai_fpv/) · [YouTube](https://www.youtube.com/@fpv_pilot)),
**뚠뚠** ([Instagram](https://www.instagram.com/slicefpv_/) · [YouTube](https://www.youtube.com/@sliceofflying)),
**빈티지** ([Instagram](https://www.instagram.com/jaekoo.kang/)),
**융군** ([Instagram](https://www.instagram.com/yoongoon_fpv/) · [YouTube](https://www.youtube.com/@YOONGOON_FPV))

## License

This is an unofficial fork, not supported by the EdgeTX team or RadioMaster. Do not report its problems to EdgeTX.

The firmware uses [GPL-2.0](LICENSE) like EdgeTX and has no warranty. The voices and model logos are not GPL, and the
Mitama voice is for non-commercial use only: [all terms](docs/kharma/GUIDE.md#license).

Voices: VOICEVOX:春歌ナナ, VOICEVOX:暁記ミタマ, Kokoro-82M and the EdgeTX sound pack. Some icons are provided by
[ICONS8](https://icons8.com). Thanks to the [EdgeTX](https://edgetx.org) team and community.
