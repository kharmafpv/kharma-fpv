# Radio update page

**English** | [한국어](RADIO-UPDATE.ko.md) | [Back to README](../../README.md)

A web page that installs KHARMA FPV on a RadioMaster radio from the browser: the firmware in step 1, the SD card in step 2. You choose the
voices, the ELRS screen and the images, and it writes only those.

> [!WARNING]
> **Test version 0.3.1.** It has not been tested with a real SD card yet, so back up the card first. You can always use the
> [normal installation](../../README.md#install) instead.

![Step 2 with the settings matched to the SD card](images/radio-update/step2-en.png)

## Before you start

- **Charge the radio battery.** If power is lost while the firmware is written, the radio may not start.
- **Back up the whole SD card**, including `MODELS` and `RADIO`.
- **Remove the propellers**, and check the switches, arming, failsafe and voice alerts before you fly.
- Do not turn off the radio, unplug USB or close the tab while it writes.

## What you need

| | |
|---|---|
| Browser | **Chrome or Edge on a computer.** Safari, Firefox and phones cannot write to folders |
| Address | <https://kharmafpv.github.io/kharma-fpv/>, on the computer that the radio or card is connected to |
| SD card | **A card reader is recommended.** The USB of the radio is limited to about 1 MB/s, and thousands of small voice files make it slower |

| Radio | Step 1: firmware | Step 2: SD card |
|---|---|---|
| TX16S MK3, GX15 Max, GX15 | Yes | Yes |
| TX16S MK2, MK1 | No, they have no installation drive: [install it on the radio](../../README.md#first-installation) | Yes |

## Open the page

Open **<https://kharmafpv.github.io/kharma-fpv/>** in Chrome or Edge. There is nothing to install.

The files come from this repository and from the release pages of KHARMA FPV, EdgeTX, ExpressLRS and Betaflight. GitHub Actions
collects them and publishes the page: [source](../../web/radio-update).

To run it on your own computer, you need [Node.js](https://nodejs.org) 22 or newer, Python 3 and `unzip`:

```sh
node web/radio-update/build.mjs site
python3 -m http.server 8230 --bind 127.0.0.1 --directory site
```

Then open `http://localhost:8230`. The build downloads about 140 MB, and the `site` folder takes about 570 MB.

## Step 1: firmware

1. Choose your radio. **The wrong file can keep the radio from starting.** The latest version is selected. You can also choose a recent older
   version.
2. Turn the radio off, hold both horizontal trims inward and turn it on.
3. Connect USB. The drive `KHARMA_UF2` (or `EDGETX_UF2`) appears.
4. Press **Write firmware** and choose that drive. The page checks the file and warns you if the radio is a different one.
5. When the radio shows `Writing complete`, unplug USB.

## Step 2: SD card

1. Put the card in a card reader, or connect the radio by USB and choose *USB Storage*.
2. Press **Choose SD card folder** and choose the top folder of the card. **The settings change to match the card.**
3. Turn parts on or off, then press **Write**.
4. When it is complete, eject the card before you unplug it.

| Setting | What it does |
|---|---|
| Voices | At least one. Press ▶ to hear a few messages of a voice. *In use* marks the voice the radio uses now. Choose the voice to use after writing |
| ELRS settings screen | KHARMA, official (choose the version), or none |
| Betaflight settings screen | KHARMA, official (choose the version) or none (default). [Betaflight guide](BETAFLIGHT.md) |
| My logos | Replaces the logos of the start screen, the menu button and the quick menu with your own pictures. Drag to move, zoom to crop. The menu button and the quick menu use only the shape, in the theme color, and need firmware 0.6.0. To go back, press **Use default logo** and write |
| Model images | Groups of images, and your own images |
| What to write | Only what you chose, or also the official EdgeTX SD files (widgets, themes, templates) |
| Back up to this computer first | Saves a zip of the whole card, or of settings and models only |
| Erase everything first | Deletes the files on the card. `RADIO`, `MODELS` and your logos are kept unless you turn that off |
| Skip files that are already there | Off by default. If on, files with the same name and size are not downloaded, erased or written. The content is not compared, so an old file of the same size stays |
| Files at once | Automatic (1 to 8, by speed), or 1, 2, 4 or 8. The browser remembers it |

- **Everything you chose is written**, also over files that are already on the card. To save time, turn on *Skip files that are already
  there*.
- **If you turn off a part that is on the card, it is deleted.** The page shows the list and asks first.
- **Parts the page does not know**, such as your own widgets and voices, are listed as *Only on the card* and are not touched, unless you
  choose *Erase everything first*.
- If you turn off the KHARMA or official Betaflight screen, the VTX tables that the radio saved for it are deleted too.

![Progress window](images/radio-update/progress-en.png)

The progress window shows the step, the number of files at once and the speed. The backup and the download run at the same time. **Log** at
the bottom has the details and the time of each step.

After writing, the page checks that every file is on the card. If this takes long, press **Skip the check**. The rest is then checked in the
background, and the page tells you if a file is missing. If you remove the card before that, the rest is not checked.

## If the connection is lost

- **While downloading:** the download pauses and the page shows *Cannot connect to the server*. Check the internet connection and press **Reconnect**.
  It downloads only the rest. A backup continues in the meantime. **Stop** ends the work.
- **While writing:** nothing happens. All files are downloaded before the card is changed.
- **The card is removed while writing:** connect it again, choose the same card and press **Continue writing**. Only the rest is written.

## Troubleshooting

| Problem | What to do |
|---|---|
| `Failed to fetch` or *Cannot connect to the server* | Check the internet connection, then press **Reconnect** or reload the page |
| *This browser cannot write to folders* | Use Chrome or Edge on a computer |
| *This address is for viewing only* | Open <https://kharmafpv.github.io/kharma-fpv/> on a computer |
| Files that start with `._` on the card (Mac) | macOS makes them on FAT32 cards. They are not part of KHARMA FPV, and the page leaves them out of its file counts |
| Writing is slow | Use a card reader. If it is still slow or fails, set *Files at once* to 1 or 2 |
| *There is not enough space on the SD card* | Turn off voices you do not use. Each one takes about 40 to 70 MB |
| *The files on the server changed to a new version* | Reload the page and start again |

To go back to EdgeTX, see the [guide](GUIDE.md#before-you-use-it).

## Version and license

- Official EdgeTX voices on the page: Korean, Joshua Bardwell and GLaDOS style (synthetic). They work only with the KHARMA FPV firmware. Their
  sources and terms are next to each voice and in [CREDITS](../../sdcard/SOUNDS/CREDITS.md#edgetx-voices-for-the-web-update-page).
- The version is next to the title of the page. It is separate from the KHARMA FPV version: [Versions](VERSIONS.md).
- The terms of the voices, images and scripts are under *Licenses and sources* on the page and in [Licenses](licenses/README.md).
