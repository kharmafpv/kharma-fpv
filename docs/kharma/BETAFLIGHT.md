# Betaflight settings screen (KHARMA version)

**English** | [한국어](BETAFLIGHT.ko.md) | [Back to README](../../README.md)

Change the PIDs, rates, filters and VTX of a Betaflight aircraft on the radio, without a computer. It is a modified version of the
[Betaflight TX Lua Scripts 1.8.0](https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.8.0) with the KHARMA design and touch control.

> [!WARNING]
> **Test version 0.1.0. Checked in the simulator only, not with a real radio or aircraft.** Remove the propellers before you change
> settings, and check the values in the Betaflight Configurator before you fly.
>
> It is **not in the SD card zip file** of the release. It is an option of the [radio update page](RADIO-UPDATE.md), which is a test version.

| Main menu | PIDs 1 |
|---|---|
| ![Main menu, 800x480](images/betaflight/menu-800x480.png) | ![PIDs 1, 800x480](images/betaflight/pids-800x480.png) |

*TX16S MK3 (800x480). All pictures are simulator screens with sample values.*

## What you need

- KHARMA FPV or EdgeTX on the radio
- **ExpressLRS 2.0.1 or newer** on the module and receiver
- **Telemetry** turned on in the *Receiver* tab of Betaflight
- Baud rate of the module set to **400K** in the radio, as the original recommends

The original also supports Crossfire, Tracer, FrSky SmartPort and Ghost. The KHARMA version was not checked with them.

## Install

**With the radio update page:** in step 2 (SD card), find *Betaflight settings screen (Lua)*, choose **KHARMA**, and write the card. The default is
*Do not write*.

**By hand:** back up the SD card, then copy these files from
[`web/radio-update/parts/betaflight/kharma`](../../web/radio-update/parts/betaflight/kharma) to the same places on the card:

| Place on the SD card | Content |
|---|---|
| `SCRIPTS/TOOLS/` | `bf.lua`, `bfCms.lua` |
| `SCRIPTS/BF/` | The whole folder |
| `SCRIPTS/FUNCTIONS/` | `bfbkgd.lua`, `bfpids.lua` |

If `SCRIPTS/TOOLS/bf.luac` exists on the card, delete it.

## First start

1. Turn on the aircraft and wait until the radio has telemetry.
2. Open logo at the top left › **Radio Settings** › **Apps** tab (icon with four squares) › **Betaflight setup**.
3. **The first start only prepares the files and closes.** Open it again.
4. With a new aircraft, the screen first downloads the board info and the VTX table. This can take a while.

## Use

- **Open a page or change a value:** tap it. Change the value with `<` `>` and tap **OK**. The scroll wheel and **ENTER** also work.
- **Save:** changes are sent to the aircraft only when you tap **Save**, which appears at the top after a change.
- **Menu:** save, read again, restart the flight controller, calibrate the accelerometer, download the VTX table or the board info.
- **No link** at the top means that there is no telemetry from the aircraft.

| Pages | What they change |
|---|---|
| VTX Settings | Band, channel, power |
| Profiles, PIDs 1, PIDs 2, Advanced PIDs, Simplified Tuning | Profile and PID tuning |
| Rates | Rates |
| Filters 1, Filters 2 | Filters |
| System / Motor, Battery, Receiver, Failsafe | Basic settings of the aircraft |
| GPS Rescue, GPS PIDs | GPS Rescue |
| Trim Accelerometer, OSD Elements | Accelerometer trim, positions on the OSD |

Which pages appear depends on the Betaflight version and the features of the aircraft. *Betaflight CMS*, also in the Apps tab, is the
unchanged original.

## Differences from the official version

| | Official 1.8.0 | KHARMA version |
|---|---|---|
| TX16S MK3 (800x480) | **Does not open** (`800x480 not supported`) | Opens |
| GX15, GX15 Max (480x320) | Opens | Opens |
| TX16S MK2, MK1 (480x272) | Opens | Opens |
| Control | Buttons | Buttons and touch |
| Telemetry module off | Closes without a message | Shows a message |
| Communication with the aircraft (MSP) and pages | | Same code |

| GX15 (480x320) | TX16S MK2 and MK1 (480x272) |
|---|---|
| ![Main menu, 480x320](images/betaflight/menu-480x320.png) | ![Main menu, 480x272](images/betaflight/menu-480x272.png) |
| ![PIDs 1, 480x320](images/betaflight/pids-480x320.png) | ![PIDs 1, 480x272](images/betaflight/pids-480x272.png) |

## What was checked

- **Checked in the simulator with sample replies:** all three screen sizes, the 17 pages, touch, and that saving a PID sends only that change.
- **Not checked:** a real radio or aircraft, the real communication, and the download of the VTX table and board info.

If something does not work on a TX16S MK2, MK1 or GX15, use the [official version](https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.8.0).

## Source and license

- Original: [betaflight/betaflight-tx-lua-scripts 1.8.0](https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.8.0), **[GPL-3.0](licenses/GPL-3.0.txt)**. The KHARMA version has the same license and no warranty.
- This is **not an official Betaflight release**. Do not report its problems to Betaflight.
- New files: `SCRIPTS/BF/ui_kharma.lua`, `SCRIPTS/BF/TEMPLATES/800x480.lua`. Changed files: `ui.lua`, `radios.lua` and
  `COMPILE/scripts.lua` in `SCRIPTS/BF`, and `SCRIPTS/TOOLS/bf.lua`.
- All changes are in one patch for 1.8.0: [`kharma.patch`](../../web/radio-update/parts/betaflight/kharma.patch). The license and the source are also on the SD card, in `SCRIPTS/BF/LICENSE.txt` and `SCRIPTS/BF/SOURCE.txt`.
