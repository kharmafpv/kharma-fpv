/*
 * Copyright (C) EdgeTX
 *
 * Based on code named
 *   opentx - https://github.com/opentx/opentx
 *   th9x - http://code.google.com/p/th9x
 *   er9x - http://code.google.com/p/er9x
 *   gruvin9x - http://code.google.com/p/gruvin9x
 *
 * License GPLv2: http://www.gnu.org/licenses/gpl-2.0.html
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

// Modified by KHARMA FPV, 2026-12-25: interface redesign

#include "board.h"
#include "strhelpers.h"
#include "fw_version.h"
#include "lcd.h"
#include "etx_lv_theme.h"
#include "bitmaps.h"

#include "translations/bl_translations.h"

#include "bootloader/boot.h"
#include "bootloader/firmware_files.h"

#include <lvgl/lvgl.h>

#define BL_GREEN      COLOR2FLAGS(RGB(73, 219, 62))
#define BL_RED        COLOR2FLAGS(RGB(229, 32, 30))
#define BL_BACKGROUND COLOR_BLACK
#define BL_FOREGROUND COLOR_WHITE
#define BL_SELECTED   COLOR2FLAGS(RGB(11, 65, 244)) // deep blue

static constexpr coord_t LINE_H = 2;

LAYOUT_VAL_SCALED(TITLE_Y1, 28)
LAYOUT_VAL_SCALED(TITLE_Y2, 56)

LAYOUT_ORIENTATION(FOOTER_X1, PAD_LARGE * 2, LCD_W / 2)
LAYOUT_ORIENTATION(FOOTER_X2, LCD_W - 1 - PAD_LARGE * 2, LCD_W / 2)
LAYOUT_ORIENTATION(FOOTER_ALIGN1, LEFT, CENTERED)
LAYOUT_ORIENTATION(FOOTER_ALIGN2, RIGHT, LEFT)
LAYOUT_VAL_SCALED(FOOTER_Y1, 30)
LAYOUT_ORIENTATION_SCALED(FOOTER_Y2, 30, 58)
LAYOUT_ORIENTATION_SCALED(FOOTER_LY, 38, 62)

constexpr coord_t PROGRESS_W = LCD_W * 3 / 4;
constexpr coord_t PROGRESS_X = (LCD_W - PROGRESS_W) / 2;
LAYOUT_VAL_SCALED(PROGRESS_H, 31)

extern BitmapBuffer lcd;

#if defined(USB_SW_GPIO)
#include "hal/gpio.h"
#include "stm32_gpio.h"
  #define USB_SW_TO_INTERNAL_MODULE() gpio_set(USB_SW_GPIO);
  #define USB_SW_TO_MCU()             gpio_clear(USB_SW_GPIO);
  static bool rfUsbAccess = false;
#endif

void blExit(void)
{
  lcdClear();
  lcdRefresh();
  lcdRefreshWait();
}

#if !defined(KHARMA_BOOTLOADER)

static void bootloaderDrawTitle(const char* text)
{
  lcd.drawText(LCD_W / 2, TITLE_Y1, text, CENTERED | BL_FOREGROUND);
  lcd.drawSolidFilledRect(PAD_LARGE, TITLE_Y2, LCD_W - PAD_LARGE * 2, LINE_H, BL_FOREGROUND);
}

static void bootloaderDrawFooter()
{
  lcd.drawSolidFilledRect(PAD_LARGE, LCD_H - FOOTER_LY, LCD_W - PAD_LARGE * 2, LINE_H, BL_FOREGROUND);
}

static void bootloaderDrawVerFooter()
{
  bootloaderDrawFooter();
  if (LCD_W < LCD_H)
    lcd.drawText(LCD_W / 2, LCD_H - FOOTER_Y2 + PAD_TINY, TR_BL_CURRENT_FW, CENTERED | BL_FOREGROUND);
  const char* fw_ver = getFirmwareVersion();
  if (!fw_ver) fw_ver = TR_BL_NO_VERSION;
  lcd.drawText(LCD_W / 2, LCD_H - FOOTER_Y1, fw_ver, CENTERED | BL_FOREGROUND);
}

static void bootloaderDrawBackground()
{
  lcd.clear(BL_BACKGROUND);
}

#endif

bool bootloaderRadioMenu(uint32_t menuItem, event_t event)
{
#if defined(USB_SW_GPIO)
  #define RADIO_MENU_LEN 2

  static int pos = 0;

  if (IS_NEXT_EVENT(event)) {
    if (pos < RADIO_MENU_LEN-1)
      pos++;
  } else if (IS_PREVIOUS_EVENT(event)) {
    if (pos > 0)
      pos--;
  } else if (event == EVT_KEY_BREAK(KEY_ENTER)) {
    switch (pos) {
      case 0:
        if (rfUsbAccess)
        {
            rfUsbAccess = false;
            INTERNAL_MODULE_OFF();
            USB_SW_TO_MCU();
        } else {
            rfUsbAccess = true;
            INTERNAL_MODULE_ON();
            USB_SW_TO_INTERNAL_MODULE();
        }
        break;
      case 1: // fall through
      default:
        rfUsbAccess = false;
        INTERNAL_MODULE_OFF();
        USB_SW_TO_MCU();
        pos = 0;
        return true;
    }
  } else if (event == EVT_KEY_BREAK(KEY_EXIT)) {
    rfUsbAccess = false;
    INTERNAL_MODULE_OFF();
    USB_SW_TO_MCU();
    pos = 0;
    return true;
  }
  bootloaderDrawScreen(ST_RADIO_MENU, pos, nullptr);
  return false;
#else
  return true;
#endif
}

#if defined(KHARMA_BOOTLOADER)

// Only text and filled shapes are used here, so that the
// bootloader needs no other drawing code than before.

// Shades of grey, from 0 to 255
static constexpr uint8_t G_BG = 25, G_CARD = 41, G_TRACK = 66, G_TEXT = 239;

#define GREY(g)     COLOR2FLAGS(RGB(g, g, g))
#define BL_BG       GREY(G_BG)
#define BL_TEXT     GREY(G_TEXT)
#define BL_TEXT2    GREY(165)
#define BL_LOGO     "A"  // in lv_font_bl_icons
#define BL_USB_SIGN "B"
#define BL_WRITE    "C"
#define BL_EXIT     "D"
#define BL_FILE     "E"

// Laid out on 800 x 480, smaller on 480 wide screens
static constexpr coord_t BL_SIZE(int v) { return LCD_W >= 800 ? v : (v * 3 + 2) / 5; }

static constexpr coord_t CARD_X = BL_SIZE(60), CARD_Y = BL_SIZE(116), CARD_W = LCD_W - CARD_X * 2;
static constexpr coord_t CARD_H = LCD_H - CARD_Y - BL_SIZE(64);
static constexpr coord_t DISC_D = BL_SIZE(88), USB_SIGN_H = LCD_W >= 800 ? 44 : 30;
static constexpr coord_t BAR_X = CARD_X + BL_SIZE(50), BAR_W = CARD_W - BL_SIZE(100), BAR_H = BL_SIZE(14);
static constexpr coord_t BAR_Y = CARD_Y + CARD_H / 2 - BL_SIZE(4);
static constexpr coord_t HINT_Y = CARD_Y + CARD_H + BL_SIZE(14);

void bootloaderInitScreen()
{
  lcdInitDisplayDriver();
  backlightEnable(BACKLIGHT_LEVEL_MAX);
}

// LVGL is built without rounded corners here, and the bootloader has no room
// for pictures of them: draw the rows one by one, with smooth ends
static void drawRounded(coord_t x, coord_t y, coord_t w, coord_t h, coord_t r,
                        uint8_t color, uint8_t background)
{
  lcd.drawSolidFilledRect(x, y + r, w, h - r * 2, GREY(color));

  for (coord_t row = 0; row < r; row += 1) {
    coord_t y2 = y + h - 1 - row;
    coord_t col = 0;
    for (; col < r; col += 1) {
      // How many of the 4 x 4 points in this pixel are in the circle
      int in = 0;
      for (int i = 0; i < 16; i += 1) {
        int dx = (r - col) * 8 - 1 - (i % 4) * 2;
        int dy = (r - row) * 8 - 1 - (i / 4) * 2;
        if (dx * dx + dy * dy <= r * r * 64) in += 1;
      }
      if (in == 16) break;
      if (in > 0) {
        uint8_t g = background + (color - background) * in / 16;
        for (coord_t px : {(coord_t)(x + col), (coord_t)(x + w - 1 - col)}) {
          lcd.drawSolidFilledRect(px, row + y, 1, 1, GREY(g));
          lcd.drawSolidFilledRect(px, y2, 1, 1, GREY(g));
        }
      }
    }
    if (w > col * 2) {
      lcd.drawSolidFilledRect(x + col, y + row, w - col * 2, 1, GREY(color));
      lcd.drawSolidFilledRect(x + col, y2, w - col * 2, 1, GREY(color));
    }
  }
}

static void bootloaderDrawFrame(bool readVersion, const char* title = "Bootloader",
                                const char* text = nullptr)
{
  // The flash memory must not be read while it is written
  static char version[48] = "";
  if (readVersion) {
    const char* v = getFirmwareVersion();
    if (v) {
      // Leave out the name of the radio
      constexpr char prefix[] = "edgetx-" FLAVOUR "-";
      constexpr char kharma[] = "kharma-";
      if (!strncmp(v, prefix, sizeof(prefix) - 1)) v += sizeof(prefix) - 1;
      char* s = strAppend(version, "Firmware ");
      if (!strncmp(v, kharma, sizeof(kharma) - 1)) {
        v += sizeof(kharma) - 1;
        s = strAppend(s, "KHARMA FPV ");
      }
      strAppend(s, v, sizeof(version) - 21);
    } else {
      strAppend(version, TR_BL_NO_VERSION);
    }
  }

  lcd.clear(BL_BG);
  lcd.drawText(BL_SIZE(16), BL_SIZE(16), BL_LOGO, FONT(XXL) | BL_TEXT);
  lcd.drawText(BL_SIZE(92), BL_SIZE(14), title, FONT(BOLD) | BL_TEXT);
  lcd.drawText(BL_SIZE(92), BL_SIZE(52), text ? text : version, BL_TEXT2);
}

static void drawCard()
{
  drawRounded(CARD_X, CARD_Y, CARD_W, CARD_H, BL_SIZE(24), G_CARD, G_BG);
}

static void bootloaderDrawMessage(const char* title, const char* text)
{
  drawCard();
  constexpr coord_t y = CARD_Y + (CARD_H - BL_SIZE(228)) / 2;
  drawRounded((LCD_W - DISC_D) / 2, y, DISC_D, DISC_D, DISC_D / 2, G_TEXT, G_CARD);
  lcd.drawText(LCD_W / 2, y + (DISC_D - USB_SIGN_H) / 2, BL_USB_SIGN, FONT(XXL) | CENTERED | BL_BG);
  lcd.drawText(LCD_W / 2, y + DISC_D + BL_SIZE(24), title, FONT(BOLD) | CENTERED | BL_TEXT);
  lcd.drawText(LCD_W / 2, y + DISC_D + BL_SIZE(70), text, CENTERED | BL_TEXT2);
}

static void drawHint(const char* text)
{
  lcd.drawText(LCD_W / 2, HINT_Y, text, CENTERED | BL_TEXT2);
}

static void bootloaderDrawProgress(const char* title, int opt, const char* text,
                                   LcdFlags color)
{
  if (opt > 100) opt = 100;
  if (opt < 0) opt = 0;

  drawCard();
  lcd.drawText(BAR_X, BAR_Y - BL_SIZE(60), title, FONT(BOLD) | BL_TEXT);
  char pct[8];
  strAppend(strAppendUnsigned(pct, opt), "%");
  lcd.drawText(BAR_X + BAR_W, BAR_Y - BL_SIZE(60), pct, FONT(BOLD) | RIGHT | BL_TEXT);

  drawRounded(BAR_X, BAR_Y, BAR_W, BAR_H, BAR_H / 2, G_TRACK, G_CARD);
  coord_t w = BAR_W * opt / 100;
  if (w > 0)
    drawRounded(BAR_X, BAR_Y, w < BAR_H ? BAR_H : w, BAR_H, BAR_H / 2, G_TEXT, G_CARD);

  lcd.drawText(BAR_X, BAR_Y + BL_SIZE(38), text, color);
}

#if defined(FIRMWARE_FORMAT_UF2)

void bootloaderDrawDFUScreen()
{
  bootloaderDrawFrame(true);
  bootloaderDrawMessage("DFU mode", "Connected to the computer");
}

void bootloaderDrawScreen(BootloaderState st, int opt, const char* str)
{
  bootloaderDrawFrame(st == ST_START || st == ST_USB);

  if (st == ST_START) {
    bootloaderDrawMessage("Connect USB", "Use a USB cable to connect the radio to a computer");
    drawHint("Hold " BL_EXIT_KEY " to exit");
  } else if (st == ST_USB) {
    bootloaderDrawMessage("Ready to install", "Copy the .uf2 file to the KHARMA_UF2 drive");
    drawHint("Do not eject the SD card drive while copying");
  } else if (st == ST_FLASHING) {
    bootloaderDrawProgress("Writing firmware", opt, "Do not turn off the radio or unplug USB", BL_TEXT2);
  } else if (st == ST_FLASH_DONE) {
    bootloaderDrawProgress("Writing complete", 100, "Unplug USB to restart the radio", BL_TEXT);
  }
}

#else

static constexpr coord_t ROW_H = BL_SIZE(63), ROW_STEP = BL_SIZE(73), ROW_Y = BL_SIZE(110);
static_assert(ROW_Y + ROW_STEP * MAX_NAMES_ON_SCREEN <= HINT_Y, "Too many files on the screen");

static void drawRow(int row, const char* icon, const char* text, bool selected)
{
  coord_t y = ROW_Y + row * ROW_STEP;
  LcdFlags color = selected ? BL_BG : BL_TEXT;
  drawRounded(CARD_X, y, CARD_W, ROW_H, BL_SIZE(20), selected ? G_TEXT : G_CARD, G_BG);
  lcd.drawText(CARD_X + 14, y + (ROW_H - 18) / 2, icon, FONT(XXL) | color);
  lcd.drawSizedText(CARD_X + 44, y + (ROW_H - EdgeTxStyles::STD_FONT_HEIGHT) / 2 + 4, text, 40, color);
}

void bootloaderDrawFilename(const char* str, uint8_t line, bool selected)
{
  drawRow(line, BL_FILE, str, selected);
}

uint32_t bootloaderGetMenuItemCount(int baseCount) { return baseCount; }

void bootloaderDrawScreen(BootloaderState st, int opt, const char* str)
{
  if (st == ST_START) {
    bootloaderDrawFrame(true);
    drawRow(0, BL_WRITE, "Write firmware", opt == 0);
    drawRow(1, BL_EXIT, TR_BL_EXIT, opt == 1);

    constexpr coord_t H = BL_SIZE(140), Y = LCD_H - BL_SIZE(36) - H, X = CARD_X + BL_SIZE(30);
    drawRounded(CARD_X, Y, CARD_W, H, BL_SIZE(24), G_CARD, G_BG);
    drawRounded(X, Y + (H - DISC_D) / 2, DISC_D, DISC_D, DISC_D / 2, G_TEXT, G_CARD);
    lcd.drawText(X + DISC_D / 2, Y + (H - USB_SIGN_H) / 2, BL_USB_SIGN, FONT(XXL) | CENTERED | BL_BG);
    lcd.drawText(X + DISC_D + BL_SIZE(30), Y + BL_SIZE(30), "Or plug in a USB cable", FONT(BOLD) | BL_TEXT);
    lcd.drawText(X + DISC_D + BL_SIZE(30), Y + BL_SIZE(74), "to copy files to the SD card", BL_TEXT2);
  } else if (st == ST_USB) {
    bootloaderDrawFrame(true);
    bootloaderDrawMessage("USB storage", "Connected to the computer");
    drawHint("Eject the drive before you unplug USB");
  } else if (st == ST_FLASHING) {
    bootloaderDrawFrame(false);
    bootloaderDrawProgress("Writing firmware", opt, "Do not turn off the radio", BL_TEXT2);
  } else if (st == ST_FLASH_DONE) {
    bootloaderDrawFrame(false);
    bootloaderDrawProgress("Writing complete", 100, "Hold " BL_EXIT_KEY " to restart the radio", BL_TEXT);
  } else if (st == ST_FLASH_ERROR) {
    // The bar stays where the write gave up
    bootloaderDrawFrame(false);
    bootloaderDrawProgress("Writing failed", opt, "Press " BL_EXIT_KEY " and write the firmware again", BL_RED);
  } else {
    bootloaderDrawFrame(false, "Write firmware", "SD card /FIRMWARE");

    if (st == ST_FILE_LIST) {
      drawHint(BL_SELECT_KEY " to select, " BL_EXIT_KEY " to go back");
      return;
    }

    constexpr coord_t X = CARD_X + BL_SIZE(40), Y = CARD_Y + BL_SIZE(50);
    const char* title = str;
    const char* text = "";
    const char* hint = BL_EXIT_KEY " to go back";
    LcdFlags color = BL_TEXT2;
    char version[64];

    drawCard();
    if (st == ST_DIR_CHECK) {
      title = "No firmware files";
      text = "Copy a .bin file to /FIRMWARE on the SD card";
    } else if (st == ST_FLASH_CHECK && opt == FC_ERROR) {
      text = "This is not a firmware file";
      color = BL_RED;
    } else if (st == ST_FLASH_CHECK && opt == FC_OK) {
      VersionTag tag;
      memset(&tag, 0, sizeof(tag));
      getFileFirmwareVersion(&tag);
      char* s = strAppend(version, tag.fork, 6);
      s = strAppend(s, " ");
      strAppend(s, tag.version, sizeof(version) - 8);
      text = version;
      lcd.drawText(X, Y + BL_SIZE(96), "Radio", BL_TEXT2);
      lcd.drawText(X + BL_SIZE(90), Y + BL_SIZE(96), tag.flavour, BL_TEXT);
      hint = "Hold " BL_SELECT_KEY " to write, " BL_EXIT_KEY " to go back";
    }
    // The bold font does not have all the characters of a file name
    lcd.drawSizedText(X, Y, title, 40, (title == str ? 0 : FONT(BOLD)) | BL_TEXT);
    lcd.drawText(X, Y + BL_SIZE(54), text, color);
    drawHint(hint);
  }
}

#endif

#elif defined(FIRMWARE_FORMAT_UF2)

void bootloaderInitScreen()
{
  lcdInitDisplayDriver();
  backlightEnable(BACKLIGHT_LEVEL_MAX);
}

void bootloaderDrawDFUScreen()
{
  bootloaderDrawBackground();
  lcd.drawText(LCD_W / 2, LCD_H / 2, TR_BL_DFU_MODE, CENTERED | BL_FOREGROUND);
}

void bootloaderDrawScreen(BootloaderState st, int opt, const char* str)
{
  bootloaderDrawBackground();

  bootloaderDrawTitle(BOOTLOADER_TITLE);

  if (st == ST_START || st == ST_USB) {

    const char* msg = (st == ST_START) ? TR_BL_PLUG_USB : TR_BL_COPY_UF2;

    lcd.drawText(LCD_W / 2, LCD_H / 2 - TITLE_Y1, msg, CENTERED | BL_FOREGROUND);
    if (st != ST_USB)
      lcd.drawText(LCD_W / 2, LCD_H / 2 + TITLE_Y1, LV_SYMBOL_NEW_LINE " " TR_BL_EXIT_KEY, CENTERED | BL_FOREGROUND);

    bootloaderDrawVerFooter();

  } else if (st == ST_FLASHING || st == ST_FLASH_DONE) {

    const coord_t pb_y = (LCD_H - PROGRESS_H) / 2;

    const char* msg = (st == ST_FLASH_DONE) ? TR_BL_WRITING_COMPL : TR_BL_WRITING_FW;
    lcd.drawText(PROGRESS_X, pb_y - TITLE_Y1, msg, BL_FOREGROUND);
    lcd.drawRect(PROGRESS_X, pb_y, PROGRESS_W, PROGRESS_H, LINE_H, SOLID, BL_SELECTED);

    LcdFlags color = (st == ST_FLASH_DONE) ? BL_GREEN : BL_RED;
    lcd.drawSolidFilledRect(PROGRESS_X + PAD_SMALL, pb_y + PAD_SMALL, ((PROGRESS_W - PAD_SMALL * 2) * opt) / 100, PROGRESS_H - PAD_SMALL * 2, color);
  }
}

#else

LAYOUT_ORIENTATION_SCALED(SYM_X, 102, 38)
LAYOUT_ORIENTATION_SCALED(LBL_X, 124, 60)
LAYOUT_VAL_SCALED(SYM_Y, 75)
LAYOUT_VAL_SCALED(SYM_H, 35)

LAYOUT_VAL_SCALED(BOX_GAP, 8)
LAYOUT_VAL_SCALED(BOX_Y, 71)
LAYOUT_VAL_SCALED(BOX_H, 27)

LAYOUT_ORIENTATION_SCALED(OPTBOX_X, 92, 28)

LAYOUT_ORIENTATION_SCALED(USB_ICN_X, 60, 105)
LAYOUT_ORIENTATION_SCALED(USB_ICN_Y, 106, 185)
LAYOUT_ORIENTATION_SCALED(USB_TXT_X, 195, 160)
LAYOUT_ORIENTATION_SCALED(USB_TXT_Y1, 97, 125)
LAYOUT_ORIENTATION_SCALED(USB_TXT_Y2, 72, 100)
LAYOUT_ORIENTATION(USB_TXT_ALIGN, 0, CENTERED)

LAYOUT_ORIENTATION_SCALED(USB_PLG_X, 136, 134)
LAYOUT_ORIENTATION_SCALED(USB_PLG_TXT_YO, 30, 58)

LAYOUT_ORIENTATION_SCALED(FILENAM_X1, 94, 28)
LAYOUT_ORIENTATION_SCALED(FILENAM_X2, 124, 58)
LAYOUT_VAL_SCALED(FILENAM_Y1, 75)
LAYOUT_VAL_SCALED(FILENAM_H, 25)
LAYOUT_ORIENTATION_SCALED(FILESEL_X, 119, 53)
LAYOUT_ORIENTATION_SCALED(FILESEL_W, 278, 240)

LAYOUT_ORIENTATION_SCALED(VERCHK_X, 168, 112)
LAYOUT_ORIENTATION_SCALED(VERCHK_Y, 138, 240)
LAYOUT_ORIENTATION_SCALED(VERCHK_ICN_X, 78, 22)

const uint8_t __bmp_plug_usb[] {
  #include "bmp_plug_usb.lbm"
};
LZ4BitmapBuffer BMP_PLUG_USB(BMP_ARGB4444);

const uint8_t __bmp_usb_plugged[] {
  #include "bmp_usb_plugged.lbm"
};
LZ4BitmapBuffer BMP_USB_PLUGGED(BMP_ARGB4444);

void bootloaderInitScreen()
{
  BMP_PLUG_USB.load((LZ4Bitmap*)__bmp_plug_usb);
  BMP_USB_PLUGGED.load((LZ4Bitmap*)__bmp_usb_plugged);

  lcdInitDisplayDriver();
  backlightEnable(BACKLIGHT_LEVEL_MAX);
}

void bootloaderDrawItem(const char* symbol, const char* text, coord_t& y, coord_t& lastX, coord_t symXO = 0)
{
  lcd.drawText(SYM_X - symXO, y, symbol, BL_FOREGROUND);
  coord_t nx = lcd.drawText(LBL_X, y, text, BL_FOREGROUND) + BOX_GAP;
  if (nx > lastX) lastX = nx;
  y += SYM_H;
}

void bootloaderDrawSelected(coord_t boxX2, int opt)
{
  boxX2 -= OPTBOX_X;
  lcd.drawSolidRect(OPTBOX_X, BOX_Y + (opt * SYM_H), boxX2, BOX_H, PAD_TINY, BL_SELECTED);
}

void bootloaderDrawScreen(BootloaderState st, int opt, const char* str)
{
  bootloaderDrawBackground();

  coord_t y = SYM_Y, boxX2 = 0;

  if (st == ST_START) {
    bootloaderDrawTitle(BOOTLOADER_TITLE);

    bootloaderDrawItem(LV_SYMBOL_CHARGE, TR_BL_WRITE_FW, y, boxX2);

#if defined(SPI_FLASH)
    bootloaderDrawItem(LV_SYMBOL_SD_CARD, TR_BL_ERASE_FLASH, y, boxX2);
#endif

#if defined(USB_SW_GPIO)
#if defined(RADIO_NV14_FAMILY)
    if (hardwareOptions.pcbrev == PCBREV_EL18)
#endif
      bootloaderDrawItem(LV_SYMBOL_WIFI, TR_BL_RF_USB_ACCESS, y, boxX2);
#endif

    bootloaderDrawItem(LV_SYMBOL_NEW_LINE, TR_BL_EXIT, y, boxX2, PAD_TINY);

    bootloaderDrawSelected(boxX2, opt);

    lcd.drawBitmap(USB_ICN_X, LCD_H - USB_ICN_Y, (const BitmapBuffer*)&BMP_PLUG_USB);
    lcd.drawText(USB_TXT_X, LCD_H - USB_TXT_Y1, TR_BL_USB_PLUGIN, USB_TXT_ALIGN | BL_FOREGROUND);
    lcd.drawText(USB_TXT_X, LCD_H - USB_TXT_Y2, TR_BL_USB_MASS_STORE, USB_TXT_ALIGN | BL_FOREGROUND);

    bootloaderDrawVerFooter();
  }
#if defined(SPI_FLASH)
  else if (st == ST_CLEAR_FLASH_CHECK) {
    bootloaderDrawTitle(TR_BL_ERASE_INT_FLASH);

    bootloaderDrawItem(LV_SYMBOL_SD_CARD, TR_BL_ERASE_FLASH, y, boxX2);

    bootloaderDrawSelected(boxX2, opt);

    bootloaderDrawFooter();
    int pos = lcd.drawText(FOOTER_X1, LCD_H - FOOTER_Y1, LV_SYMBOL_SD_CARD " " TR_BL_ERASE_KEY, FOOTER_ALIGN1 | BL_FOREGROUND);
#if LANDSCAPE
    pos = 0;
#else    
    if (pos != 0) {
      pos = (pos - FOOTER_X1) / 2;
    }
#endif
    lcd.drawText(FOOTER_X2 - pos, LCD_H - FOOTER_Y2, LV_SYMBOL_NEW_LINE " " TR_BL_EXIT_KEY, FOOTER_ALIGN2 | BL_FOREGROUND);
  }
  else if (st == ST_CLEAR_FLASH) {
    bootloaderDrawTitle(TR_BL_ERASE_INT_FLASH);

    lcd.drawText(LCD_W / 2, SYM_Y, TR_BL_ERASE_FLASH_MSG, CENTERED | BL_FOREGROUND);
    bootloaderDrawFooter();
  }
#endif
#if defined(USB_SW_GPIO)
  else if (st == ST_RADIO_MENU) {
    bootloaderDrawTitle(TR_BL_RF_USB_ACCESS);

    bootloaderDrawItem(LV_SYMBOL_USB, rfUsbAccess ? TR_BL_DISABLE : TR_BL_ENABLE, y, boxX2);

    bootloaderDrawSelected(boxX2, opt);

    bootloaderDrawFooter();
    int pos = lcd.drawText(FOOTER_X1, LCD_H - FOOTER_Y1, LV_SYMBOL_USB " " TR_BL_TOGGLE_KEY, FOOTER_ALIGN1 | BL_FOREGROUND);
#if LANDSCAPE
    pos = 0;
#else    
    if (pos != 0) {
      pos = (pos - FOOTER_X1) / 2;
    }
#endif
    lcd.drawText(FOOTER_X2 - pos, LCD_H - FOOTER_Y2, LV_SYMBOL_NEW_LINE " " TR_BL_EXIT_KEY, FOOTER_ALIGN2 | BL_FOREGROUND);
  }
#endif
  else if (st == ST_USB) {
    y = (LCD_H - BMP_USB_PLUGGED.height()) / 2;
    lcd.drawBitmap(USB_PLG_X, y, (const BitmapBuffer*)&BMP_USB_PLUGGED);
    lcd.drawText(USB_TXT_X, y + USB_PLG_TXT_YO, TR_BL_USB_CONNECTED, USB_TXT_ALIGN | BL_FOREGROUND);
  }
  else if (st == ST_FILE_LIST || st == ST_DIR_CHECK || st == ST_FLASH_CHECK ||
           st == ST_FLASHING || st == ST_FLASH_DONE || st == ST_FLASH_ERROR) {

    bootloaderDrawTitle(LV_SYMBOL_SD_CARD " /FIRMWARE");

    if (st == ST_FLASHING || st == ST_FLASH_DONE || st == ST_FLASH_ERROR) {
      LcdFlags color = BL_RED;

      if (st == ST_FLASH_DONE) {
        color = BL_GREEN;
        opt = 100;  // Completed > 100%
      } else if (st == ST_FLASH_ERROR) {
        // the bar stays where the write gave up
        lcd.drawText(LCD_W / 2, (LCD_H - PROGRESS_H) / 2 - EdgeTxStyles::STD_FONT_HEIGHT,
                     LV_SYMBOL_CLOSE " " TR_BL_WRITING_FAILED, CENTERED | BL_FOREGROUND);
      }

      lcd.drawRect(PROGRESS_X, (LCD_H - PROGRESS_H) / 2, PROGRESS_W, PROGRESS_H, LINE_H, SOLID, BL_SELECTED);
      lcd.drawSolidFilledRect(PROGRESS_X + PAD_SMALL, (LCD_H - PROGRESS_H) / 2 + PAD_SMALL, ((PROGRESS_W - PAD_SMALL * 2) * opt) / 100, PROGRESS_H - PAD_SMALL * 2, color);
    } else if (st == ST_DIR_CHECK) {
      if (opt == FR_NO_PATH) {
        lcd.drawText(LCD_W / 2, LCD_H / 2, LV_SYMBOL_CLOSE " " TR_BL_DIR_MISSING, CENTERED | BL_FOREGROUND);
      } else {
        lcd.drawText(LCD_W / 2, LCD_H / 2, LV_SYMBOL_CLOSE " " TR_BL_DIR_EMPTY,  CENTERED | BL_FOREGROUND);
      }
    } else if (st == ST_FLASH_CHECK) {
      bootloaderDrawFilename(str, 0, true);

      if (opt == FC_ERROR) {
        lcd.drawText(LCD_W / 2, LCD_H / 2, LV_SYMBOL_CLOSE " " TR_BL_INVALID_FIRMWARE,  CENTERED | BL_FOREGROUND);
      } else if (opt == FC_OK) {
        VersionTag tag;
        memset(&tag, 0, sizeof(tag));
        getFileFirmwareVersion(&tag);

        if (strcmp(tag.flavour, FLAVOUR)) {
          lcd.drawText(LCD_W / 2, LCD_H / 2, LV_SYMBOL_CLOSE " " TR_BL_INVALID_FIRMWARE, CENTERED | BL_FOREGROUND);
        } else {
          lcd.drawText(VERCHK_X, VERCHK_Y, TR_BL_FORK, RIGHT | BL_FOREGROUND);
          lcd.drawSizedText(VERCHK_X + PAD_MEDIUM, VERCHK_Y, tag.fork, 6, BL_FOREGROUND);

          lcd.drawText(VERCHK_X, VERCHK_Y + EdgeTxStyles::STD_FONT_HEIGHT, TR_BL_VERSION, RIGHT | BL_FOREGROUND);
          lcd.drawText(VERCHK_X + PAD_MEDIUM, VERCHK_Y + EdgeTxStyles::STD_FONT_HEIGHT, tag.version, BL_FOREGROUND);

          lcd.drawText(VERCHK_X, VERCHK_Y + EdgeTxStyles::STD_FONT_HEIGHT * 2, TR_BL_RADIO, RIGHT | BL_FOREGROUND);
          lcd.drawText(VERCHK_X + PAD_MEDIUM, VERCHK_Y + EdgeTxStyles::STD_FONT_HEIGHT * 2, tag.flavour, BL_FOREGROUND);

          lcd.drawText(VERCHK_ICN_X, VERCHK_Y + EdgeTxStyles::STD_FONT_HEIGHT, LV_SYMBOL_OK, BL_GREEN);
        }
      }
    }

    bootloaderDrawFooter();

    int pos = 0;
    int align = FOOTER_ALIGN2;
    if ( st != ST_DIR_CHECK && (st != ST_FLASH_CHECK || opt == FC_OK)) {
      if (st == ST_FILE_LIST) {
        pos = lcd.drawText(FOOTER_X1, LCD_H - FOOTER_Y1, LV_SYMBOL_CHARGE " " TR_BL_SELECT_KEY, FOOTER_ALIGN1 | BL_FOREGROUND);
      }
      else if (st == ST_FLASH_CHECK && opt == FC_OK) {
        pos = lcd.drawText(FOOTER_X1, LCD_H - FOOTER_Y1, LV_SYMBOL_CHARGE " " TR_BL_FLASH_KEY, FOOTER_ALIGN1 | BL_FOREGROUND);
      }
      else if (st == ST_FLASHING) {
        pos = lcd.drawText(LCD_W / 2, LCD_H - FOOTER_Y1, LV_SYMBOL_CHARGE " " TR_BL_WRITING_FW, CENTERED | BL_FOREGROUND);
      }
      else if (st == ST_FLASH_DONE) {
        pos = lcd.drawText(FOOTER_X1, LCD_H - FOOTER_Y1, LV_SYMBOL_CHARGE " " TR_BL_WRITING_COMPL, FOOTER_ALIGN1 | BL_FOREGROUND);
      }
      else if (st == ST_FLASH_ERROR) {
        pos = lcd.drawText(FOOTER_X1, LCD_H - FOOTER_Y1, LV_SYMBOL_CHARGE " " TR_BL_RETRY_OR_DFU, FOOTER_ALIGN1 | BL_FOREGROUND);
      }
    }
#if LANDSCAPE
    pos = 0;
#else
    if (pos != 0) {
      pos = (pos - FOOTER_X1) / 2;
    } else {
      align = FOOTER_ALIGN1;
    }
#endif
    if (st != ST_FLASHING) {
      lcd.drawText(FOOTER_X2 - pos, LCD_H - FOOTER_Y2, LV_SYMBOL_NEW_LINE " " TR_BL_EXIT_KEY, align | BL_FOREGROUND);
    }        
  }
}

void bootloaderDrawFilename(const char* str, uint8_t line, bool selected)
{
  lcd.drawText(FILENAM_X1, FILENAM_Y1 + (line * FILENAM_H), LV_SYMBOL_FILE, BL_FOREGROUND);
  lcd.drawText(FILENAM_X2, FILENAM_Y1 + (line * FILENAM_H), str, BL_FOREGROUND);

  if (selected) {
    lcd.drawSolidRect(FILESEL_X, BOX_Y + (line * FILENAM_H), FILESEL_W, BOX_H, PAD_TINY, BL_SELECTED);
  }
}

uint32_t bootloaderGetMenuItemCount(int baseCount)
{
  uint8_t n = 0;
#if defined(USB_SW_GPIO)
#if defined(RADIO_NV14_FAMILY)
  if(hardwareOptions.pcbrev == PCBREV_EL18)
#endif
    n = 1;
#endif
  return baseCount + n;
}

#endif
