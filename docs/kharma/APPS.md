# Apps: ExpressLRS and Model Locator

**English** | [한국어](APPS.ko.md) | [Guide contents](GUIDE.md)

Open them from the logo at the top left › **Radio Settings** › **Apps** tab (icon with four squares). They follow the Dark and White themes and are in the SD card content.

- [ExpressLRS settings](#expresslrs-settings)
- [Model Locator](#model-locator)
- Betaflight settings: [separate guide](BETAFLIGHT.md)

## ExpressLRS settings

The ELRS settings screen has the same design. It is in the SD card content, so there is nothing else to download.

![ELRS settings screen and Model Locator](apps.png)

| ExpressLRS version of the module | Supported |
|---|---|
| 3.0.0 to 4.1.0 | Yes |
| 2.x or older | No |

- **Find your version:** it is at the bottom of the ELRS settings screen, for example `3.6.4`.
- **If something does not work:** delete `SCRIPTS/TOOLS/elrsV3.lua` from the SD card and extract the [official script](https://github.com/ExpressLRS/Lua/releases/latest) to the root of
  the card.
- **This screen changes settings only.** The firmware sends the control signals, not the script.
- **Open it:** logo at the top left › **Radio Settings** › **Apps** tab (icon with four squares) › **ExpressLRS**
- **Change a value:** tap the row, choose with `<` `>`, then tap **Save**
- **Commands such as Bind and WiFi** need two taps.
- The **firmware of the ELRS module and receivers is not included** and does not change. Update it with
  [ExpressLRS](https://www.expresslrs.org).

The tool that makes this screen is in [tools/elrs-theme](../../tools/elrs-theme/README.md).

## Model Locator

Finds a model by its signal strength. It is Model Locator by RSSI 1.12, and the changed file is [app.lua](../../tools/locator-theme/app.lua).

Other Lua tools keep their own look.
