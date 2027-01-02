# Install and update

**English** | [한국어](INSTALL.ko.md) | [Guide contents](GUIDE.md)

How to install KHARMA FPV, update the radio and go back to EdgeTX.

- [Before you start](#before-you-start)
- [Choose a way](#choose-a-way)
- [Install and update from the browser](#install-and-update-from-the-browser)
- [Update from an older version](#update-from-an-older-version)
- [Install with the files](#install-with-the-files)
- [Check after the installation](#check-after-the-installation)
- [Go back to EdgeTX](#go-back-to-edgetx)
- [Troubleshooting](#troubleshooting)

## Before you start

> [!WARNING]
> - **Use only the file for your radio.** A radio with the wrong file may not start: [radios and files](GUIDE.md#before-you-use-it).
> - **Back up the SD card.** Copy everything, including `MODELS` and `RADIO`, to your computer.
> - **Charge the radio battery.** If power is lost while writing, the radio may not start.
> - **Remove the propellers.**

## Choose a way

| Way | Use it when |
|---|---|
| [Browser](#install-and-update-from-the-browser) (recommended) | You have Chrome or Edge on a computer. One page does the backup, the firmware and the SD card |
| [With the files](#install-with-the-files) | You use another browser or have no internet connection |

The TX16S MK2 and MK1 have no installation drive. Write the SD card from the browser, and install the firmware [on the radio](#tx16s-mk2-and-mk1).

## Install and update from the browser

The steps are the same for the first installation and for an update.

1. Open **<https://kharmafpv.github.io/kharma-fpv/>** in Chrome or Edge on a computer.
2. **Step 1, firmware:** choose your radio on the page. Turn the radio off, hold both horizontal trims inward and turn it on, connect USB and press the button that writes the firmware.
3. **Step 2, SD card:** put the card in a reader and choose its folder. The settings follow what is on the card.
4. Turn on the backup to your PC and start writing.

For an update, *Skip files that are already there* makes it faster. Your models and settings stay.
The [radio update page guide](RADIO-UPDATE.md) explains each screen and what to do if something goes wrong.

## Update from an older version

What to do when you update with the files. Your version is on the last tab of **Radio Settings**.

| Your version | What to do |
|---|---|
| 0.7.1, 0.7.0, 0.6.1, 0.6.0, 0.5.0, 0.4.0 | Install the firmware (step 3 of the [installation with the files](#install-with-the-files)). On the SD card, copy only `kharma-versions.txt` |
| 0.3.1 | Same. For the new voice, also copy `SOUNDS/english-bella` |
| 0.3.0 | Same. Also copy `SCRIPTS/TOOLS/elrsV3.lua` and delete `elrsV3.luac` in the same folder |
| 0.2.0 or older | Do all the steps of the [installation with the files](#install-with-the-files) |

All these files are in the SD card zip file. `kharma-versions.txt` goes in the root of the SD card.

After an update from 0.4.0 or older, check the switch positions under *Pre-start Checks* in **Model Settings** for each model.

If you changed *Cells*, *Low cell* or *Low signal* of Glance in 0.6.1 or older, they move to the [battery and signal](BATTERY.md) settings of the model at the first start.

## Install with the files

Get the file for your radio and the SD card content from the [table in the README](../../README.md#download).

### 1. Back up the SD card

Connect the radio by USB, choose *USB Storage*, and copy everything to your computer.

### 2. Copy the SD card content

Unzip the file and copy the folders inside it to the root of the SD card. Files with
the same name are replaced; your models and settings are not in the file. If `SCRIPTS/TOOLS/elrsV3.luac` exists on
the card, delete it. An SD card reader is much faster than the radio's USB connection.

### 3. Install the firmware

#### TX16S MK3, GX15 Max and GX15

1. Turn the radio off.
2. Hold both horizontal trims inward (toward each other) and turn the radio on. The bootloader opens.
3. Connect USB. A drive named `KHARMA_UF2` appears. If the radio still has EdgeTX or KHARMA FPV 0.2.0 or older, the
   name is `EDGETX_UF2`. If there is no drive, install the official EdgeTX 2.12.6 first.
4. Copy the `.uf2` file to that drive. Do not eject the SD card drive before the copy ends.
5. When the radio shows `Writing complete`, unplug USB. The radio restarts.

#### TX16S MK2 and MK1

1. Copy the `.bin` file to the `FIRMWARE` folder of the SD card.
2. Turn the radio off, hold both horizontal trims inward and turn it on. The bootloader opens.
3. Choose *Write firmware*, select the file, and hold **ENTER** to write it.
4. When it is complete, hold **RTN** to restart. Do not turn off the radio before that.
5. The bootloader stays the old one. To install the new one too, open the SD card page of the radio, hold **ENTER** on the
   same `.bin` file and choose *Flash bootloader*.

## Check after the installation

1. Version: logo at the top left › **Radio Settings** › last tab.
2. Voice: **SYS** button › **Radio Settings** › **Voice**, and [select a voice](VOICES.md#select-a-voice).
3. Battery: **Telemetry** page of the model › **Battery and signal**, and [choose the battery type](BATTERY.md).
4. **With the propellers removed**, check the switches, arming, failsafe, telemetry and voice alerts before you fly.

## Go back to EdgeTX

1. Get the file for your radio from the official [EdgeTX 2.12.6](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.6) release.
2. Install it like [this firmware](#3-install-the-firmware). On the TX16S MK3, GX15 Max and GX15 the drive is named `KHARMA_UF2`.
3. Restore your backup of the SD card.

For an older KHARMA FPV version, choose it on the radio update page or get it from the [release page](https://github.com/kharmafpv/kharma-fpv/releases).

## Troubleshooting

| Problem | What to do |
|---|---|
| The bootloader does not open | Turn the radio fully off, hold both horizontal trims inward and turn it on |
| No `KHARMA_UF2` or `EDGETX_UF2` drive | Use a USB cable that carries data. The TX16S MK2 and MK1 do not have this drive |
| *Write firmware* does not show the file (MK2, MK1) | The `.bin` file must be in the `FIRMWARE` folder of the SD card |
| No voice | Check that the SD card has the `SOUNDS` folder and select the **Voice** again |
| Switch warning at power on | Check the switch positions under *Pre-start Checks* in **Model Settings** for each model |
| The ELRS screen does not open | Delete `SCRIPTS/TOOLS/elrsV3.luac` and check that `elrsV3.lua` is there |
