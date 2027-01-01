# Versions and branches

## Branches

| Branch | Use |
|---|---|
| `main` | Latest release, tested on a radio |
| `develop` | Daily work for the next release |
| `release/<version>` | Final checks before a release, then merged into `main` and `develop` |
| `support/<EdgeTX version>` | Fixes for an older EdgeTX version, created when `develop` moves to a newer one |

## Version numbers

KHARMA FPV has its own version, separate from EdgeTX: **KHARMA FPV 0.6.1, based on EdgeTX 2.12.6**. The tag is
`kharma-v0.6.1`, so it does not mix with the tags of EdgeTX. The first release has the older name `v2.12.5-kharma.1`
and counts as 0.1.0.

Each part has its own version too:

| Part | Where it is | In `kharma-versions.txt` |
|---|---|---|
| Firmware: interface and themes | `.uf2` file (`.bin` for the TX16S MK2 and MK1) | `firmware` |
| Bootloader | Same file | `bootloader` |
| Voices | SD card, `SOUNDS` | `voices` |
| Images | SD card, `IMAGES` | `images` |
| ExpressLRS script | SD card, `SCRIPTS/TOOLS` | `elrs-script` |
| Model Locator | SD card, `SCRIPTS/TOOLS` | `model-locator` |
| [Betaflight settings screen](BETAFLIGHT.md) | [`web/radio-update/parts/betaflight`](../../web/radio-update/parts/betaflight), option of the radio update page, not in the SD card zip file | `betaflight-script` |
| [Radio update page](RADIO-UPDATE.md), now **0.3.1** (test version) | [`web/radio-update`](../../web/radio-update), published on GitHub Pages | Not in the file. Change `VERSION` in `public/i18n.js` |

- `kharma` is the version of the whole release and goes up with every release.
- A part goes up only when that part changes.
- Last number: fixes only. Middle number: something added or changed, or a newer EdgeTX 2.12.x. First number: users
  have to set something up again, or a new EdgeTX series such as 2.13.
- The firmware of the ExpressLRS module is not part of this project. Release notes say which version was tested.

All numbers except the one of the radio update page are in one file, [`sdcard/kharma-versions.txt`](../../sdcard/kharma-versions.txt). The firmware build, the
file names and the version page on the radio use it.

## Make a release

1. Change the numbers in `sdcard/kharma-versions.txt`.
2. Add the release to [CHANGELOG.md](CHANGELOG.md) and [CHANGELOG.ko.md](CHANGELOG.ko.md), with the table of parts and
   what users have to do.
3. Build each radio with `tools/kharma-build.sh <new folder> <radio>` (`tx16smk3`, `gx15`, `tx16s`), install the TX16S MK3
   file on a radio and check it. Check the screens of the other radios in the simulator.
4. Add the previous version to `olderFirmware` in `web/radio-update/downloads.json`, so that it can still be chosen on the radio update page.
   Change the version and the links in the download table at the top of both README files, and the version in both guides (`GUIDE.md`, `GUIDE.ko.md`).
5. Commit, merge into `main`, tag `kharma-v<version>`, and build the release files from that commit.
6. The release notes come from the changelog and start with the download links. Say what was tested on a radio and what was not:
   the GX15 (and GX15 Max) and TX16S (MK2 and MK1) files are marked **untested** until someone has checked them on the radio. For radios and ExpressLRS versions,
   keep "expected to work" and "tested on a real device" in separate columns.
7. After the release is published, run the *Radio update page* workflow on `main`, so that the page gets the new firmware. A push to `main`
   that changes `sdcard` runs it too, and it fails until the release files exist.

## Add an EdgeTX version

1. Create `support/<current version>` from `main`.
2. In `develop`, merge the official EdgeTX release tag, never the EdgeTX `main` branch.
3. Build the simulator and run the EdgeTX tests. Seven `Lcd_colorlcd` tests compare the original EdgeTX colors
   and fail because of the new palette; everything else must pass.
4. Check all screens in both themes, then test on the radio with the propellers removed.
5. Add the version to the table in the [guide](GUIDE.md).

## Add an ExpressLRS script version

See [tools/elrs-theme](../../tools/elrs-theme/README.md). ExpressLRS versions do not depend on the EdgeTX
version, so one firmware release can support several.
