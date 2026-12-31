KHARMA FPV - SD card content for RadioMaster TX16S MK3, TX16S MK2, TX16S MK1, GX15 Max and GX15
https://github.com/kharmafpv/kharma-fpv

INSTALL
1. Back up the SD card of the radio.
2. Copy IMAGES, SCRIPTS, SOUNDS and kharma-versions.txt to the root of the SD card.
   Files with the same name are replaced. Models and settings are not included.
3. If SCRIPTS/TOOLS/elrsV3.luac exists on the SD card, delete it.
4. Select a voice in Radio Settings > Voice.
You can leave out the voice folders you do not want.

SOURCE AND CHANGES
Source code and build scripts: https://github.com/kharmafpv/kharma-fpv
Changes in each release: docs/kharma/CHANGELOG.md in the source code
Changed from the originals in December 2026:
- SCRIPTS/TOOLS/elrsV3.lua (from ExpressLRS, Lua r18): new look and touch control
- SCRIPTS/TOOLS/locator_by_rssi/app.lua (from EdgeTX, 1.12): new look
- SOUNDS/korean-female (from EdgeTX): playback speed 1.2x

LICENSES
There is no warranty.
- Lua apps: GNU General Public License, version 2, see LICENSE.txt.
  You may share and change them under the same license. The ExpressLRS project
  itself uses version 3, see LICENSE-GPL-3.0.txt.
- Voices: different terms for each voice, see SOUNDS/CREDITS.md.
  VOICEVOX:Haruka Nana and VOICEVOX:Akatsuki Mitama are not GPL.
  Akatsuki Mitama is for non-commercial use only.
- Images: not GPL, property of their owners, see IMAGES/README.md.
Not an official product of EdgeTX, ExpressLRS, RadioMaster or VOICEVOX.
