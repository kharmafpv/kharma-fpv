# KHARMA FPV firmware for RadioMaster radios

**English** | [한국어](README.ko.md)

An unofficial fork of [EdgeTX](https://github.com/EdgeTX/edgetx) 2.12.5 with a redesigned interface.

> [!TIP]
> **Install from your browser: <https://kharmafpv.github.io/kharma-fpv/>** (Radio update page, test version 0.1.0)
> Writes the firmware and the SD card from Chrome or Edge on a computer, with only the voices and parts you choose. How to use it: [Radio update guide](docs/kharma/RADIO-UPDATE.md). You can also install by hand with the files below.

## Download (0.4.0)

| Radio | File | Tested on a real device |
|---|---|---|
| RadioMaster TX16S MK3 | [**kharma-tx16smk3-0.4.0.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-tx16smk3-0.4.0.uf2) | **Yes**: 0.3.1. 0.4.0 has the same firmware source except for the version number, and this file is not installed on a radio yet |
| RadioMaster GX15 | [**kharma-gx15-0.4.0.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-gx15-0.4.0.uf2) | **No** (simulator only) |
| RadioMaster GX15 Max | [**kharma-gx15-0.4.0.uf2**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-gx15-0.4.0.uf2), same file as the GX15 | **No**. Expected to work: only the gimbals and the case differ from the GX15 |
| RadioMaster TX16S MK2 | [**kharma-tx16s-0.4.0.bin**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-tx16s-0.4.0.bin) | **No** (simulator only) |
| RadioMaster TX16S MK1 (the original TX16S) | [**kharma-tx16s-0.4.0.bin**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-tx16s-0.4.0.bin), same file as the MK2 | **No**. Expected to work: EdgeTX has one firmware for the MK1 and MK2 |
| All radios: SD card content (voices, images, **ELRS settings screen**) | [**kharma-sdcard-0.4.0.zip**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.4.0/kharma-sdcard-0.4.0.zip) (381 MB) | |

Get **the file for your radio and the SD card content**. Do not use the file of another radio: the radio may not start.
Older versions and checksums are on the [release page](https://github.com/kharmafpv/kharma-fpv/releases).

### Versions in 0.4.0

| Part | Version |
|---|---|
| EdgeTX | **2.12.5** |
| ELRS settings screen | **Lua r18**: [ELRS versions](#expresslrs-elrs) |
| Model Locator by RSSI | 1.12 |
| Firmware of the ELRS module and receivers | Not included |

## Install

> [!WARNING]
> Back up the SD card first, and remove the propellers. [Before you use it](docs/kharma/GUIDE.md#before-you-use-it) explains the risks and how to
> go back to EdgeTX.
>
> Charge the radio battery before flashing. If power is lost while writing, the radio may not start.

For a first installation, do [all the steps](#first-installation). If you have 0.2.0 or older, the [changelog](docs/kharma/CHANGELOG.md) says which parts changed.

### If you have 0.3.1: nothing you must do

The firmware, the ELRS settings screen, the images and Model Locator are the same. For the new voice, copy `SOUNDS/english-bella` and
`kharma-versions.txt` from the SD card zip file, or use the radio update page.

### If you have 0.3.0: two small files only

You do not need the firmware or the SD card zip file again.

1. Download [**elrsV3.lua**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.3.1/elrsV3.lua) and [**kharma-versions.txt**](https://github.com/kharmafpv/kharma-fpv/releases/download/kharma-v0.3.1/kharma-versions.txt).
2. With the radio turned on, connect USB and choose *USB Storage*.
3. Copy `elrsV3.lua` to `SCRIPTS/TOOLS` on the SD card and `kharma-versions.txt` to the root of the card. Replace the old files.
4. If `SCRIPTS/TOOLS/elrsV3.luac` exists, delete it.
5. Eject the drive on the computer and unplug USB. **The radio does not show an installation message.**
6. Open the ELRS settings screen. If the **Exit** row at the bottom shows `Lua r18`, you are done. The firmware is the same, so the `KHARMA FPV` row of the version page still shows 0.3.0.

The other changes up to 0.4.0 are optional.

### First installation

**1. Back up the SD card.** Connect the radio by USB, choose *USB Storage*, and copy everything to your computer.

**2. Copy the SD card content.** Unzip the file and copy the folders inside it to the root of the SD card. Files with
the same name are replaced; your models and settings are not in the file. If `SCRIPTS/TOOLS/elrsV3.luac` exists on
the card, delete it. An SD card reader is much faster than the radio's USB connection.

**3. Install the firmware.**

TX16S MK3, GX15 and GX15 Max:

1. Turn the radio off.
2. Hold both horizontal trims inward (toward each other) and turn the radio on. The bootloader opens.
3. Connect USB. A drive named `KHARMA_UF2` appears. If the radio still has EdgeTX or KHARMA FPV 0.2.0 or older, the
   name is `EDGETX_UF2`. If there is no drive, install the official EdgeTX 2.12.5 first.
4. Copy the `.uf2` file to that drive. Do not eject the SD card drive before the copy ends.
5. When the radio shows `Writing complete`, unplug USB. The radio restarts.

TX16S MK2 and MK1 (they have no installation drive):

1. Copy the `.bin` file to the `FIRMWARE` folder of the SD card.
2. Turn the radio off, hold both horizontal trims inward and turn it on. The bootloader opens.
3. Choose *Write firmware*, select the file, and hold **ENTER** to write it.
4. When it is complete, hold **RTN** to restart. Do not turn off the radio before that.
5. The bootloader stays the old one. To install the new one too, open the SD card page of the radio, hold **ENTER** on the
   same `.bin` file and choose *Flash bootloader*.

**4. Check everything with the propellers removed** before you fly.

## ExpressLRS (ELRS)

The ELRS settings screen has the same design. It is in the SD card content, so there is nothing else to download.

![ELRS settings screen and Model Locator](docs/kharma/apps.png)

| ExpressLRS version of the module | Expected to work | Tested on a real device |
|---|---|---|
| **3.6.4** | Yes | **Yes**: internal module of a TX16S MK3 |
| 4.1.0 | Yes | No (checked with the official ELRS simulator only) |
| 3.0.0 to 3.6.3, 4.0.0, 4.0.1 | Yes | No |
| 4.2.0 or newer | Unknown (not released yet) | No |
| 2.x or older | No | No |

"Expected to work" because the communication is the same as in the official ELRS script **Lua r18**, which ELRS offers for all versions.

- **Find your version:** it is at the bottom of the ELRS settings screen, for example `3.6.4`.
- **If something does not work:** delete `SCRIPTS/TOOLS/elrsV3.lua` from the SD card and extract the [official script](https://github.com/ExpressLRS/Lua/releases/latest) to the root of
  the card.
- **This screen changes settings only.** The firmware sends the control signals, not the script.
- **Open it:** logo at the top left › **Radio Settings** › **Apps** tab (icon with four squares) › **ExpressLRS**
- **Change a value:** tap the row, choose with `<` `>`, then tap **Save**
- **Commands such as Bind and WiFi** need two taps.
- The **firmware of the ELRS module and receivers is not included** and does not change. Update it with
  [ExpressLRS](https://www.expresslrs.org).

**Model Locator**, which finds a model by its signal strength, is on the same **Apps** tab.

## Betaflight settings (test version)

Change the PIDs, rates, filters and VTX of a Betaflight aircraft on the radio, also on the TX16S MK3. Checked in the simulator only. It is an
option of the radio update page and not in the SD card zip file: [Betaflight guide](docs/kharma/BETAFLIGHT.md).

<img src="docs/kharma/images/betaflight/pids-800x480.png" width="400" alt="Betaflight settings screen, PIDs page (simulator)">

## Screens

![Default screens, Dark theme](docs/kharma/screens.png)

![White theme](docs/kharma/white.png)

GX15 (top) and TX16S MK2 (bottom):

![Default screens of the GX15 and TX16S MK2](docs/kharma/small-screens.png)

*Simulator screens.*

## Common settings

- **Theme (Dark / White) and warning screen:** logo at the top left › **Radio Settings** › **Themes** tab (palette icon)
- **Ten voices:** **SYS** button › **Radio Settings** › **Voice**

The menus and controls are the same as in EdgeTX 2.12.5. The [guide](docs/kharma/GUIDE.md) has the differences, the screen and
voice settings and the supported versions. The [changelog](docs/kharma/CHANGELOG.md) lists the changes in each version.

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
