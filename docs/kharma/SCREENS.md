# Screens and themes

**English** | [한국어](SCREENS.ko.md) | [Guide contents](GUIDE.md)

- [Default screens](#default-screens)
- [Change screens](#change-screens)
- [Add, remove and edit screens](#add-remove-and-edit-screens)
- [Glance](#glance)
- [Full screen](#full-screen)
- [Theme](#theme)
- [Warning screen](#warning-screen)
- [Use your own logos](#use-your-own-logos)

## Default screens

A new model has four screens.

![The four default screens](screens.png)

1. **Glance** with the model picture
2. Timer, channels and model picture, with sliders and trims
3. **Glance** without the picture, with larger battery and signal values
4. All channels

Models you already have keep their own screens.

## Change screens

- Swipe left or right, or press a **PAGE** button.
- **The screens go around.** After the last one comes the first one, and the other way too. You can [turn this off](#stop-at-the-last-screen).
- The **number of the screen** shows at the top center for a moment. It does not show if there is only one screen.

![Number and dots](images/screens/indicator.png)

Choose how it looks: logo at the top left › **Radio Settings** › **Themes** tab › *Screen indicator*.

| Setting | Shows |
|---|---|
| **Number** (default) | Numbers, such as `2 / 4` |
| **Dots** | Dots, with a longer one for the current screen |
| **Off** | Nothing |

The `2s` next to the name sets how long it shows, from **1 to 5 seconds** (2 by default). The hint in [full screen](#full-screen) uses the same time.

![Themes page](images/screens/themes.png)

### Stop at the last screen

Use *Endless* on the same **Themes** page. While a button is on, the screens go around. Turn it off to stop at the first and the last screen. Both are on by default.

| Button | Used for |
|---|---|
| **Swipe** | Swiping left and right |
| **PAGE** | The **PAGE** buttons |

## Add, remove and edit screens

Press **TELE**, or open **UI Setup** in the quick menu.

- **Add:** `+` tab › **Add Screen**. A model can have up to 10 screens.
- **Remove:** **Remove screen** at the bottom of the tab with the number
- **Edit:** choose the *Layout*, and the widgets with **Setup widgets**, on the tab with the number.

## Glance

A built-in widget that shows the flight information on one screen. It needs a full-screen layout (`Full screen` or `App mode`) with sliders and trims off.

- **Battery:** voltage, number of cells, voltage per cell and a level bar
- **Signal:** link quality, strength, transmit power and the link state (`No signal`, `Connected`, `Signal lost`). Without the top bar, the link state is at the top center
- **Time, Used mAh, Current A, Satellites**

[Battery and signal](BATTERY.md) sets where the colors change to yellow and red. *Picture* in the widget settings turns the model picture off.

It reads the telemetry sensors `RxBt`, `RQly`, `1RSS`, `TPWR`, `Capa`, `Curr` and `Sats`, the names used by ExpressLRS and Crossfire.
Run **Discover new** on the **Telemetry** page of the model first. A value without a sensor shows `--`.

If your SD card has a Lua widget that is also named Glance, delete `WIDGETS/Glance/main.lua`. Otherwise the Lua version replaces the built-in one.

## Full screen

1. Hold a widget and choose **Full screen**.
2. To go back, hold the **RTN** button for about a second. `Hold RTN to exit` shows at the bottom for a moment when full screen starts.

<img src="images/screens/fullscreen.png" width="400" alt="Hint in full screen">

## Theme

Open the quick menu with the logo at the top left, then **Radio Settings** and the **Themes** tab (palette
icon). Tap **Dark** or **White**. The whole interface changes at once and the choice is saved.

![White theme](white.png)

## Warning screen

On the same **Themes** page, tap **Type A** or **Type B** under *Warning screen*.

![Warning screens Type A and Type B](warnings.png)

## Use your own logos

Step 2 of the [radio update page](RADIO-UPDATE.md) has **My logos**: replace the logos of the start screen, the menu button and the quick menu with
your own pictures. They are stored in `IMAGES` on the SD card, so they stay after a firmware update. Restart the radio to see them. To go back, press
**Use default logo** in the same place and write.

| Logo | File | TX16S MK3 | TX16S MK2, MK1 | GX15 Max, GX15 | Color |
|---|---|---|---|---|---|
| Start screen | `splash.png` | 800x480 | 480x272 | 480x320 | Colors of the picture |
| Menu button | `logo_menu_button.png` | 44x47 | 32x35 | 32x35 | Theme color |
| Quick menu | `logo_quick_menu.png` | 168x60 | 122x44 | 122x44 | Theme color |

The files of the menu button and the quick menu are black shapes on white and must have exactly the size in the table. The page converts your
picture to this form.
