# Betaflight TX Lua Scripts

- Source: https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.8.0 (commit c93054d0e1b9bb8530b6ab12e49edd01933c385b, downloaded 2026-12-31)
- License: GPL-3.0 (LICENSE.txt in this folder). The scripts are separate files on the SD card, not part of the GPL-2.0 firmware.
- `v1.8.0/`: the `obj` folder of the release zip, unchanged. SHA-256 of the zip: 79406ddbfefe68971eaff2746c2e57c9347829bd406f8d43c313995a4c8370ac
- `v1.7.0/`, `v1.6.0/`: the `obj` folder of the release zips [1.7.0](https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.7.0) and [1.6.0](https://github.com/betaflight/betaflight-tx-lua-scripts/releases/tag/1.6.0), unchanged. SHA-256: 4af43682af0e4c428a27cea872e04cd4d3c1c0c87e8ec2c9a854c87fd40a7ca0, ce49d2df5e74dd216aeeda8e17b3e8bc85810fdea3b19e214fa7a6fb298b7eb5
- `kharma/`: version 0.1.0 modified by KHARMA FPV in December 2026. Not an official Betaflight script. All changes are in `kharma.patch`.
  - New: `SCRIPTS/BF/ui_kharma.lua` (look and touch), `SCRIPTS/BF/TEMPLATES/800x480.lua`
  - Changed: `SCRIPTS/BF/ui.lua`, `SCRIPTS/BF/radios.lua`, `SCRIPTS/BF/COMPILE/scripts.lua`, `SCRIPTS/TOOLS/bf.lua`
  - The parts that talk to the aircraft (MSP, PAGES) are unchanged.
- The four files in `SOUNDS/en` only work in the en voice folder, so the page does not write them.
