# Changelog

**English** | [한국어](CHANGELOG.ko.md)

Version numbers are explained in [VERSIONS.md](VERSIONS.md).

## 0.4.0 (2026-12-31)

Based on EdgeTX 2.12.5. **One new voice, a web page that updates the radio, and a Betaflight settings screen.** If you have 0.3.1, there is
nothing you must do.

> [!WARNING]
> The 0.4.0 firmware files have not been installed on a radio yet. Their code is the same as in 0.3.1, which was tested on a TX16S MK3; only the
> version number changed. The files for the **GX15 (and GX15 Max)** and **TX16S MK2 and MK1** are **untested** on a radio, as before.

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
  only the voices and parts you choose. It can back up the card first. The current version was not tested with a real SD card.
- [Betaflight settings screen](BETAFLIGHT.md) (test version): PIDs, rates, filters and VTX with the KHARMA design and touch control. It also opens on the
  TX16S MK3. Checked in the simulator only. It is not in the SD card zip file.
- The GX15 Max is in the list of radios. It uses the same file as the GX15 and is untested.

## 0.3.1 (2026-12-25)

Based on EdgeTX 2.12.5. **Only the ELRS settings screen changed.** If you have 0.3.0, you do not need to install the firmware again.

| Part | Version | Change | What to do |
|---|---|---|---|
| Firmware, bootloader | 0.3.0 | Same | Nothing |
| Voices | 0.2.0 | Same | Nothing |
| Images | 0.1.0 | Same | Nothing |
| ExpressLRS settings screen | 0.2.0 (Lua r16) → **0.3.0 (Lua r18)** | Changed | Copy `SCRIPTS/TOOLS/elrsV3.lua` and delete `elrsV3.luac` in the same folder |
| Model Locator (based on 1.12) | 0.2.0 | Same | Nothing |

Also copy `kharma-versions.txt` to the root of the SD card. The [README](../../README.md#if-you-have-030-two-small-files-only) has the steps. If you
do not install the firmware again, the `KHARMA FPV` row of the version page still shows 0.3.0.

**Changed**

- The ELRS settings screen is based on the official **Lua r18** and is expected to work with ExpressLRS 4.1.0 too. The
  [README](../../README.md#expresslrs-elrs) lists the expected versions and the ones tested on a real device.
- The title shows the name of the open folder, and Back goes up one level in a folder inside a folder.
- With ExpressLRS 4.0.1 or older the list has one more row, `Bad/Good`, as in the official r18.
- The TX16S MK1 (the original TX16S) is in the list of radios. It uses the same file as the MK2 and is untested.

**Fixed**

- The ELRS settings screen could close with an error or stop when a value was changed while the list was loading. The official script
  has this problem too.

## 0.3.0 (2026-12-25)

Based on EdgeTX 2.12.5.

> [!WARNING]
> The files for the **GX15** and the **TX16S MK2** are **untested**: nobody has installed them on a radio yet. Their
> screens were checked in the simulator only.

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
  Glance, warning screens, bootloader and both apps. The GX15 Max has not been checked either.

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
