# ExpressLRS settings script theme

Applies the KHARMA FPV look to the ExpressLRS settings script (`elrsV3.lua`, or `elrs.lua` since Lua r18). Only the drawing and touch code
changes, and in Lua r18 the reading of incomplete replies. The tool stops if a function that talks to the module would change.

Touch works on the row you tap (the original script runs the selected row wherever you tap):

- Tap a value, then `<` and `>` to change it and `Save` to send it. A tap on another row leaves without saving.
- Commands such as Bind need two taps, so they do not start by accident.
- Drag up or down to scroll, swipe left to go back. The button at the top left goes back, or closes the script in the first list.
- The wheel and the buttons work as before.

```
python3 elrs_theme.py <original elrsV3.lua> <output file>
```

Copy the output to `/SCRIPTS/TOOLS/elrsV3.lua` on the SD card and delete `elrsV3.luac` next to it.
Updating the script from ExpressLRS brings the original look back; run the tool again if the new version is
supported.

## Supported versions

| Script version | File | Notes |
|---|---|---|
| **Lua r18** (in use) | `versions/r18.py` | Input: `legacy/elrs.lua` of [ExpressLRS/Lua](https://github.com/ExpressLRS/Lua) 1.2.0, the same file as `elrs.lua` of ExpressLRS 4.1.0. Unmodified script only, checked by SHA-256. Also fixes a stop of the original when a value is changed while the list loads. Tested with ExpressLRS 3.6.4 on the internal module of the TX16S MK3 |
| Lua r16 | `versions/r16.py` | Unmodified script only, checked by SHA-256. Tested with ExpressLRS 3.6.4 on the internal dual-band module of the TX16S MK3 |

## Add a version

1. Copy the newest file in `versions/` to `versions/rNN.py` and set `SHA256` to the hash of the original script
   (LF line ends).
2. Run the tool. It stops at each part of the script that no longer matches; update that part.
3. Compare the commands sent to the module with the original script for the same key presses: change a value,
   run a command, confirm and cancel.
4. Test on the radio and add the version to the table here and in the [guide](../../docs/kharma/GUIDE.md).

The shared drawing functions are in `ui.lua`. A change there affects every version, so test all of them.

The ExpressLRS script says GPLv2 in its header, and the output and this tool use the same license. The ExpressLRS
project itself is under GPLv3. Both texts are in [docs/kharma/licenses](../../docs/kharma/licenses/README.md).
