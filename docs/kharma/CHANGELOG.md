# Changelog

**English** | [한국어](CHANGELOG.ko.md)

Version numbers are explained in [VERSIONS.md](VERSIONS.md).

## 0.7.2 (2027-01-02)

Based on EdgeTX **2.12.6**. [Install and update](INSTALL.md#update-from-an-older-version) has the steps to update from an older version.

| Part | Version | Change | What to do |
|---|---|---|---|
| Firmware | 0.6.1 → **0.6.2** | Changed | Install the firmware file for your radio |
| Bootloader | 0.4.0 | Same | Nothing |
| Voices, images, ExpressLRS settings screen, Model Locator | | Same | Nothing. Copy only `kharma-versions.txt` |
| Radio update page | 0.3.1 | Same | Nothing |

**Added**

- The screens that go around can be turned off. *Endless* in **Themes** has one button for a **Swipe** and one for the **PAGE** buttons. Both are on by default. [Screens and themes](SCREENS.md#change-screens)

## 0.7.1 (2027-01-02)

Based on EdgeTX **2.12.6**. [Install and update](INSTALL.md#update-from-an-older-version) has the steps to update from an older version.

| Part | Version | Change | What to do |
|---|---|---|---|
| Firmware | 0.6.0 → **0.6.1** | Changed | Install the firmware file for your radio |
| Bootloader | 0.4.0 | Same | Nothing |
| Voices, images, ExpressLRS settings screen, Model Locator | | Same | Nothing. Copy only `kharma-versions.txt` |
| Radio update page | 0.3.1 | Same | Nothing |

**Fixed**

- The automatic number of cells could be wrong after an impossible aircraft battery voltage was received.

## 0.7.0 (2027-01-02)

Based on EdgeTX **2.12.6**. [Install and update](INSTALL.md#update-from-an-older-version) has the steps to update from an older version.

| Part | Version | Change | What to do |
|---|---|---|---|
| Firmware | 0.5.1 → **0.6.0** | Changed | Install the firmware file for your radio |
| Bootloader | 0.4.0 | Same | Nothing |
| Voices, images, ExpressLRS settings screen, Model Locator | | Same | Nothing. Copy only `kharma-versions.txt` |
| Radio update page | 0.3.1 | Same | Nothing |

**Added**

- **Screens that go around:** a swipe on the last screen opens the first one, and the other way too.
- **Screen indicator:** the number of the screen shows for a moment when you change it. Choose numbers, dots or off, and a time of 1 to 5 seconds, under *Screen indicator* in **Themes**. [Screens and themes](SCREENS.md#change-screens)
- **Green, yellow and red:** the aircraft battery, the signal, and the radio battery and voltage change color with their level.
- **Battery and signal settings:** choose LiPo, LiHV, Li-ion or your own values for each model. [Battery and signal](BATTERY.md)
- **Voice alerts** for the aircraft battery voltage and a weak signal. They are off by default.
- **Full screen hint:** `Hold RTN to exit` shows for a moment when a widget opens in full screen.

**Changed**

- *Cells*, *Low cell* and *Low signal* of Glance moved to **Battery and signal**. Values you changed move by themselves.
- The number of cells found automatically stays after a short loss of the signal.
- The guide is split by topic and has a [table of contents](GUIDE.md).

## 0.6.1 (2027-01-02)

Based on EdgeTX **2.12.6**. The [README](../../README.md#update-from-an-older-version) has the steps to update from an older version.

| Part | Version | Change | What to do |
|---|---|---|---|
| Firmware | 0.5.0 → **0.5.1** | Changed | Install the firmware file for your radio |
| Bootloader | 0.4.0 | Same | Nothing |
| Voices, images, ExpressLRS settings screen, Model Locator | | Same | Nothing. Copy only `kharma-versions.txt` |
| Radio update page | 0.3.0 → **0.3.1** | Changed | Nothing |

**Changed**

- The **Signal** card of Glance, the first screen, shows the link state: `No signal` before the connection, `Connected`, and `Signal lost`.
- The radio update page has a new design that follows the firmware screens. The functions and the steps are the same.
- The radio update page runs the backup and the download at the same time. With *Skip files that are already there* on, only the files missing from the card are downloaded.
- The logo and the **GitHub** link of the radio update page open this repository.
- The check after writing is faster, and you can press **Skip the check** while it runs.

**Fixed**

- Glance showed `No signal` on a connected model without an `RQly` sensor.
- The progress window of the radio update page did not finish if the card was removed right after writing.

## 0.6.0 (2027-01-01)

Based on EdgeTX **2.12.6**. The [README](../../README.md#update-from-an-older-version) has the steps to update from an older version.

| Part | Version | Change | What to do |
|---|---|---|---|
| Firmware | 0.4.0 → **0.5.0** | Changed | Install the firmware file of your radio |
| Bootloader | 0.4.0 | Same | Nothing |
| Voices, images, ExpressLRS settings screen, Model Locator | | Same | Nothing. Copy only `kharma-versions.txt` |
| Radio update page | 0.2.0 → **0.3.0** | Changed | Nothing |

**Added**

- You can replace the logos of the start screen, the menu button and the quick menu with your own pictures. Move, zoom and crop them under
  **My logos** on the radio update page. The [guide](SCREENS.md#use-your-own-logos) explains how.

## 0.5.0 (2026-12-31)

Based on EdgeTX **2.12.6**. The [README](../../README.md#update-from-an-older-version) has the steps to update from an older version.

| Part | Version | Change | What to do |
|---|---|---|---|
| Firmware | 0.3.0 → **0.4.0** | Changed | Install the firmware file of your radio |
| Bootloader | 0.3.0 → **0.4.0** | Changed | TX16S MK3 and GX15: installed with the firmware. TX16S MK2 and MK1: see the [README](../../README.md#first-installation) |
| Voices, images, ExpressLRS settings screen, Model Locator | | Same | Nothing. Copy only `kharma-versions.txt` |
| Radio update page | 0.1.0 → **0.2.0** | Changed | Nothing |

**Added**

- You can choose the version of the firmware and of the official ELRS and Betaflight settings screens on the radio update page. The latest version is selected at first.

**Changed**

- Includes the fixes and improvements of EdgeTX 2.12.6. The full list is in [EdgeTX 2.12.6](https://github.com/EdgeTX/edgetx/releases/tag/v2.12.6).
- With extended trims, a trim first stops at the end of the normal range. Press the button again to go further.

**Fixed**

- Switch warning positions were wrong after opening models and templates in the old format. If a model was already saved with wrong
  positions, choose them again under *Pre-start Checks* in **Model Settings**.
- Timers below zero did not show the `-` sign.

## 0.4.0 (2026-12-31)

Based on EdgeTX 2.12.5. **One new voice, a web page that updates the radio, and a Betaflight settings screen.** If you have 0.3.1, there is
nothing you must do.

| Part | Version | Change | What to do |
|---|---|---|---|
| Firmware, bootloader | 0.3.0 | Same | Nothing. The version page shows 0.4.0 only if you install the new file |
| Voices | 0.2.0 → **0.3.0** | Added `english-bella` | To use it, copy `SOUNDS/english-bella` |
| Images | 0.1.0 | Same | Nothing |
| ExpressLRS settings screen (Lua r18) | 0.3.0 | Same | Nothing |
| Model Locator (based on 1.12) | 0.2.0 | Same | Nothing |
| Betaflight settings screen (based on 1.8.0) | **0.1.0** | New, test version | Optional: choose it on the radio update page |
| Radio update page | **0.1.0** | New, test version | Optional: [guide](RADIO-UPDATE.md) |

**Added**

- `english-bella`: the Bella voice without an effect. There are now ten voices.
- [Radio update page](RADIO-UPDATE.md) (test version): writes the firmware (TX16S MK3, GX15, GX15 Max) and the SD card from Chrome or Edge on a computer, with
  only the voices and parts you choose. It can back up the card first.
- [Betaflight settings screen](BETAFLIGHT.md) (test version): PIDs, rates, filters and VTX with the KHARMA design and touch control. It also opens on the
  TX16S MK3. It is not in the SD card zip file.
- The GX15 Max is in the list of radios. It uses the same file as the GX15.

## 0.3.1 (2026-12-25)

Based on EdgeTX 2.12.5. **Only the ELRS settings screen changed.** If you have 0.3.0, you do not need to install the firmware again.

| Part | Version | Change | What to do |
|---|---|---|---|
| Firmware, bootloader | 0.3.0 | Same | Nothing |
| Voices | 0.2.0 | Same | Nothing |
| Images | 0.1.0 | Same | Nothing |
| ExpressLRS settings screen | 0.2.0 (Lua r16) → **0.3.0 (Lua r18)** | Changed | Copy `SCRIPTS/TOOLS/elrsV3.lua` and delete `elrsV3.luac` in the same folder |
| Model Locator (based on 1.12) | 0.2.0 | Same | Nothing |

Also copy `kharma-versions.txt` to the root of the SD card. If you
do not install the firmware again, the `KHARMA FPV` row of the version page still shows 0.3.0.

**Changed**

- The ELRS settings screen is based on the official **Lua r18** and is expected to work with ExpressLRS 4.1.0 too. The
  [README](../../README.md#expresslrs-elrs) lists the supported versions.
- The title shows the name of the open folder, and Back goes up one level in a folder inside a folder.
- With ExpressLRS 4.0.1 or older the list has one more row, `Bad/Good`, as in the official r18.
- The TX16S MK1 (the original TX16S) is in the list of radios. It uses the same file as the MK2.

**Fixed**

- The ELRS settings screen could close with an error when a value was changed while the list was loading.

## 0.3.0 (2026-12-25)

Based on EdgeTX 2.12.5.

| Part | Version | Change | What to do |
|---|---|---|---|
| Firmware (interface and themes) | 0.2.0 → **0.3.0** | Changed | Install the firmware file of your radio |
| Bootloader | 0.2.0 → **0.3.0** | Changed | TX16S MK3 and GX15: installed with the firmware. TX16S MK2: see the [README](../../README.md#install) |
| Voices | 0.1.0 → **0.2.0** | Changed | Copy `SYSTEM/hello.wav` of each English voice, or keep the old one |
| Images | 0.1.0 | Same | Nothing |
| ExpressLRS script (Lua r16) | 0.1.0 → **0.2.0** | Changed | Only for the GX15 and TX16S MK2: copy `SCRIPTS` |
| Model Locator (based on 1.12) | 0.1.0 → **0.2.0** | Changed | Only for the GX15 and TX16S MK2: copy `SCRIPTS` |

Copy `kharma-versions.txt` to the root of the SD card too, so that the version page shows the right numbers.

**Added**

- Firmware for the RadioMaster **GX15** (480x320) and **TX16S MK2** (480x272), with the same design: default screens,
  Glance, warning screens, bootloader and both apps.

**Changed**

- The names on the screen are now KHARMA FPV: the *About KHARMA* menu item, the version page and the USB drive for the
  installation. **The drive is now named `KHARMA_UF2`**. It is still `EDGETX_UF2` when you install this version over an
  older one, because the old bootloader is running then.
- The English voices say "Welcome to KHARMA FPV" when the radio starts. The Korean voice is unchanged.

**Fixed**

- Text that was cut off or broken into two lines: the reset button of the trims page, variometer frequencies, channel
  values on the mix and output edit pages, numbers on the debug page, global variables such as `12.5%`, logical switch times and
  curve points of `-100`.
- Text that ran into its neighbour: channel names and bars in the Outputs widget, and the inputs on the analogs page.
- Long model names fit on the model card and in the Model widget.
- The second title line of the edit pages is readable, and labels, values and check marks line up.
- The stick position on the calibration page is no longer red. Red is for warnings only.
- Model Locator on the TX16S MK2: more room between the switches.

## 0.2.0 (2026-12-25)

Based on EdgeTX 2.12.5.

| Part | Version | Change | What to do |
|---|---|---|---|
| Firmware (interface and themes) | 0.1.0 → **0.2.0** | Changed | Install the `.uf2` file |
| Bootloader | 0.1.0 → **0.2.0** | Changed | Installed with the firmware |
| Voices | 0.1.0 | Same | Nothing |
| Images | 0.1.0 | Same | Nothing |
| ExpressLRS script (Lua r16) | 0.1.0 | Same | Nothing |
| Model Locator (based on 1.12) | 0.1.0 | Same | Nothing |

If you come from 0.1.0, copy only the small file `kharma-versions.txt` to the root of the SD card. The version page
uses it to show the versions of the SD card parts.

**Added**

- Version page with the version of each part. Open **Radio Settings** and the last tab.
- Bar on the power on screen. It does not make the start longer.
- Three timers on the Statistics page.

**Changed**

- New design for the power on, power off, USB storage, bootloader, *No SD card* and *Emergency mode* screens, and
  for the channel monitor and the Statistics page. How the bootloader installs firmware is the same.
- Channel monitor: the white bar is the output, the gray bar the mixer.

**Fixed**

- Model list: the model in use and the selected model had the same border. The model in use now has a check mark.
- Model list: white text on a white background in the list layout.
- Theme list: a tap on an empty place removed the check mark.

## 0.1.0 (2026-12-25)

First release, published as `v2.12.5-kharma.1`. Based on EdgeTX 2.12.5, with its original bootloader.
