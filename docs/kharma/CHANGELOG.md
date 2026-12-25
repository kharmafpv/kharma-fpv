# Changelog

**English** | [한국어](CHANGELOG.ko.md)

Version numbers are explained in [VERSIONS.md](VERSIONS.md).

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
