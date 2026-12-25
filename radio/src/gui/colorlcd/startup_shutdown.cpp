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

#include "hal/abnormal_reboot.h"
#include "inactivity_timer.h"
#include "edgetx.h"
#include "os/sleep.h"
#include "stamp.h"
#include "startup_shutdown.h"
#include "theme_manager.h"

extern void checkSpeakerVolume();

constexpr const char* strip_leading_hyphen(const char* str) {
    return (str[0] == '-') ? str + 1 : str;
}

#if defined(VERSION_TAG)
const std::string ver_str = "" VERSION_TAG;
const std::string nam_str = "" CODENAME;
#else
const std::string ver_str = "" VERSION_PREFIX VERSION;
const std::string nam_str = strip_leading_hyphen("" VERSION_SUFFIX);
const std::string git_str = "(" GIT_STR ")";
#endif

const uint8_t __bmp_splash_logo[] __FLASH = {
#include "splash_logo.lbm"
};

// These screens look the same in every theme
#define SCREEN_BG lv_color_make(25, 25, 25)
#define SCREEN_TRACK lv_color_make(66, 66, 66)
#define SCREEN_TEXT lv_color_make(239, 239, 239)
#define SCREEN_TEXT2 lv_color_make(165, 165, 165)

static lv_obj_t* plainBox(lv_obj_t* parent, coord_t x, coord_t y, coord_t w,
                          coord_t h, coord_t radius, lv_color_t color)
{
  auto obj = lv_obj_create(parent);
  lv_obj_clear_flag(obj, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_pos(obj, x, y);
  lv_obj_set_size(obj, w, h);
  lv_obj_set_style_radius(obj, radius, LV_PART_MAIN);
  lv_obj_set_style_bg_color(obj, color, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(obj, LV_OPA_COVER, LV_PART_MAIN);
  return obj;
}

static void centeredText(Window* parent, coord_t y, FontIndex font,
                         const char* text, lv_color_t color)
{
  auto label = etx_label_create(parent->getLvObj(), font);
  lv_obj_set_pos(label, 0, y);
  lv_obj_set_width(label, parent->width());
  lv_obj_set_style_text_align(label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_set_style_text_color(label, color, LV_PART_MAIN);
  lv_label_set_text(label, text);
}

static Window* splashScreen = nullptr;
static lv_obj_t* splashBar = nullptr;

static LAYOUT_VAL_SCALED(SPLASH_BAR_W, 146)
static LAYOUT_VAL_SCALED(SPLASH_BAR_H, 4)

void drawSplash()
{
  if (!sdMounted()) sdInit();

  splashScreen = new Window(MainWindow::instance(), {0, 0, LCD_W, LCD_H});
  lv_obj_set_parent(splashScreen->getLvObj(), lv_layer_top());

  lv_obj_set_style_bg_color(splashScreen->getLvObj(), SCREEN_BG, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(splashScreen->getLvObj(), LV_OPA_COVER, LV_PART_MAIN);

  auto bg = new StaticImage(splashScreen, {0, 0, LCD_W, LCD_H},
                            BITMAPS_PATH "/" SPLASH_FILE);
  bg->show(bg->hasImage());

  if (!bg->hasImage()) {
    LZ4Bitmap* logo = (LZ4Bitmap*)__bmp_splash_logo;
    coord_t x = (LCD_W - logo->width) / 2;
    coord_t y = LCD_H * 7 / 20 - logo->height / 2;
    new StaticLZ4Image(splashScreen, x, y, logo);

    x = (LCD_W - SPLASH_BAR_W) / 2;
    y = LCD_H * 57 / 80;
    plainBox(splashScreen->getLvObj(), x, y, SPLASH_BAR_W, SPLASH_BAR_H,
             SPLASH_BAR_H / 2, SCREEN_TRACK);
    splashBar = plainBox(splashScreen->getLvObj(), x, y, SPLASH_BAR_H, SPLASH_BAR_H,
                         SPLASH_BAR_H / 2, SCREEN_TEXT);

    centeredText(splashScreen, LCD_H * 63 / 80, FONT_STD_INDEX,
                 "Based on EdgeTX " VERSION, SCREEN_TEXT2);
  }

  MainWindow::instance()->setActiveScreen();
  lv_refr_now(nullptr);
}

static tmr10ms_t splashStartTime = 0;
static bool splashRunning = false;

// The bar shows how much of the splash time has passed. It never moves back,
// as the splash time is only known once the radio settings are loaded.
void updateSplash()
{
  if (!splashBar) return;
  tmr10ms_t total = SPLASH_TIMEOUT;
  tmr10ms_t elapsed = get_tmr10ms() - splashStartTime;
  coord_t w = (elapsed >= total) ? SPLASH_BAR_W : SPLASH_BAR_W * elapsed / total;
  if (w > lv_obj_get_style_width(splashBar, LV_PART_MAIN)) {
    lv_obj_set_width(splashBar, w);
    lv_refr_now(nullptr);
  }
}

void startSplash()
{
  if (!UNEXPECTED_SHUTDOWN()) {
    splashStartTime = get_tmr10ms();
    splashRunning = true;
    drawSplash();
  }
}

void cancelSplash()
{
  if (splashScreen) {
    splashScreen->deleteLater();
    splashScreen = nullptr;
    splashBar = nullptr;
    MainWindow::instance()->setActiveScreen();
    splashStartTime = 0;
  }
}

void waitSplash()
{
  // Handle color splash screen
  if (splashRunning) {
    inactivityCheckInputs();
    tmr10ms_t splashEndTime = splashStartTime + SPLASH_TIMEOUT;

#if defined(PWR_BUTTON_DUAL)
    // Wait for dual power buttons to be released
    while (pwrPressed()) {
      WDG_RESET();
      sleep_ms(10);
    }
    // Kill SYS and/or MDL events
    killAllEvents();
    MainWindow::instance()->run();
#endif

    while (splashEndTime >= get_tmr10ms()) {
      updateSplash();
      LvglWrapper::instance()->run();
      MainWindow::instance()->run();
      WDG_RESET();
      checkSpeakerVolume();
      checkBacklight();
      sleep_ms(10);
      auto evt = getEvent();
      if (evt || inactivityCheckInputs()) {
        if (evt) killEvents(evt);
        break;
      }
#if defined(SIMU)
      // Allow simulator to exit if closed while splash showing
      uint32_t pwr_check = pwrCheck();
      if (pwr_check == e_power_off) {
        break;
      }
#endif  // defined(SIMU)
    }

    // Reset timer so special/global functions set to !1x don't get triggered
    START_SILENCE_PERIOD();
  }

  cancelSplash();
}

static LAYOUT_VAL_SCALED(SHUTDOWN_RING_D, 140)
static LAYOUT_VAL_SCALED(SHUTDOWN_RING_W, 7)
static constexpr coord_t SHUTDOWN_RING_CY = LCD_H * 5 / 12;

static Window* shutdownWindow = nullptr;
static lv_obj_t* shutdownRing = nullptr;
static BitmapBuffer* shutdownSplashImg = nullptr;

static void createShutdownWindow()
{
  shutdownWindow = new Window(MainWindow::instance(), {0, 0, LCD_W, LCD_H});
  shutdownWindow->setWindowFlag(OPAQUE);
  lv_obj_set_style_bg_color(shutdownWindow->getLvObj(), SCREEN_BG, LV_PART_MAIN);
  lv_obj_set_style_bg_opa(shutdownWindow->getLvObj(), LV_OPA_COVER, LV_PART_MAIN);
}

static void addPowerIcon()
{
  auto icon = new StaticIcon(shutdownWindow, 0, 0, ICON_SHUTDOWN, COLOR_WHITE_INDEX);
  icon->center(LCD_W, SHUTDOWN_RING_CY * 2);
}

void drawSleepBitmap()
{
  if (shutdownWindow) {
    shutdownWindow->clear();
    lv_obj_clean(shutdownWindow->getLvObj());
    shutdownRing = nullptr;
  } else {
    createShutdownWindow();
  }

  addPowerIcon();

  LvglWrapper::instance()->run();
}

void cancelShutdownAnimation()
{
  if (shutdownWindow) {
    shutdownWindow->deleteLater();
    shutdownWindow = nullptr;
    shutdownRing = nullptr;
  }
}

void drawShutdownAnimation(uint32_t duration, uint32_t totalDuration,
                           const char* message)
{
  if (totalDuration == 0) return;

  if (shutdownWindow == nullptr) {
    createShutdownWindow();

    if (sdMounted() && !shutdownSplashImg) {
      shutdownSplashImg = BitmapBuffer::loadBitmap(
          BITMAPS_PATH "/" SHUTDOWN_SPLASH_FILE, BMP_RGB565);
      if (shutdownSplashImg)
        shutdownSplashImg->addCanvas(shutdownWindow);
    }

    shutdownRing = lv_arc_create(shutdownWindow->getLvObj());
    lv_obj_clear_flag(shutdownRing, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_style(shutdownRing, nullptr, LV_PART_KNOB);
    lv_obj_set_pos(shutdownRing, (LCD_W - SHUTDOWN_RING_D) / 2,
                   SHUTDOWN_RING_CY - SHUTDOWN_RING_D / 2);
    lv_obj_set_size(shutdownRing, SHUTDOWN_RING_D, SHUTDOWN_RING_D);
    lv_arc_set_rotation(shutdownRing, 270);
    lv_arc_set_bg_angles(shutdownRing, 0, 360);
    lv_arc_set_range(shutdownRing, 0, 100);
    lv_obj_set_style_arc_width(shutdownRing, SHUTDOWN_RING_W, LV_PART_MAIN);
    lv_obj_set_style_arc_color(shutdownRing, SCREEN_TRACK, LV_PART_MAIN);
    lv_obj_set_style_arc_opa(shutdownRing, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_arc_width(shutdownRing, SHUTDOWN_RING_W, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(shutdownRing, SCREEN_TEXT, LV_PART_INDICATOR);
    lv_obj_set_style_arc_opa(shutdownRing, LV_OPA_COVER, LV_PART_INDICATOR);

    addPowerIcon();

    coord_t y = SHUTDOWN_RING_CY + SHUTDOWN_RING_D / 2 + EdgeTxStyles::STD_FONT_HEIGHT;
    centeredText(shutdownWindow, y, FONT_BOLD_INDEX, "Hold to power off", SCREEN_TEXT);
    centeredText(shutdownWindow, y + EdgeTxStyles::STD_FONT_HEIGHT * 5 / 4,
                 FONT_STD_INDEX, "Release to cancel", SCREEN_TEXT2);
  }

  if (shutdownRing) {
    uint32_t pct = duration * 100 / totalDuration;
    lv_arc_set_value(shutdownRing, pct > 100 ? 100 : pct);
  }

  LvglWrapper::instance()->run();
}

void buildInfoScreen(Window* parent, EdgeTxIcon icon, const char* title,
                     const char* line1, const char* line2)
{
  static LAYOUT_VAL_SCALED(CARD_H, 226)
  static LAYOUT_VAL_SCALED(DISC, 76)
  constexpr coord_t CARD_W = LAYOUT_SCALE(335) < LCD_W - PAD_LARGE * 2
                                 ? LAYOUT_SCALE(335)
                                 : LCD_W - PAD_LARGE * 2;

  new HeaderIcon(parent, ICON_EDGETX);

  auto card = new Window(parent, {(LCD_W - CARD_W) / 2, (LCD_H - CARD_H) / 2, CARD_W, CARD_H});
  card->setWindowFlag(NO_FOCUS);
  etx_solid_bg(card->getLvObj(), COLOR_THEME_PRIMARY2_INDEX);
  lv_obj_set_style_radius(card->getLvObj(), CARD_RADIUS, LV_PART_MAIN);

  coord_t y = PAD_LARGE * 2;
  auto disc = new Window(card, {(CARD_W - DISC) / 2, y, DISC, DISC});
  disc->setWindowFlag(NO_FOCUS);
  etx_solid_bg(disc->getLvObj(), COLOR_THEME_FOCUS_INDEX);
  etx_obj_add_style(disc->getLvObj(), styles->circle, LV_PART_MAIN);
  (new StaticIcon(disc, 0, 0, icon, COLOR_THEME_SECONDARY3_INDEX))->center(DISC, DISC);

  y += DISC + PAD_LARGE;
  new StaticText(card, {0, y, CARD_W, LV_SIZE_CONTENT}, title,
                 COLOR_THEME_PRIMARY1_INDEX, FONT(L) | CENTERED);
  y += EdgeTxStyles::STD_FONT_HEIGHT * 2;
  new StaticText(card, {0, y, CARD_W, EdgeTxStyles::STD_FONT_HEIGHT}, line1,
                 COLOR_THEME_DISABLED_INDEX, CENTERED);
  y += EdgeTxStyles::STD_FONT_HEIGHT * 3 / 2;
  new StaticText(card, {0, y, CARD_W, EdgeTxStyles::STD_FONT_HEIGHT}, line2,
                 COLOR_THEME_DISABLED_INDEX, CENTERED);
}

// Shown in flight, after the radio restarted by itself: nothing here moves or
// needs the SD card
static void buildEmergencyScreen(Window* parent, const char* message)
{
  const lv_color_t red = lv_color_make(230, 40, 41);
  auto obj = parent->getLvObj();
  static LAYOUT_VAL_SCALED(EDGE, 10)
  static LAYOUT_VAL_SCALED(HEAD_H, 73)
  static LAYOUT_VAL_SCALED(BOX_H, 210)
  constexpr coord_t X = LCD_W / 9;
  constexpr coord_t W = LCD_W - X * 2;
  constexpr coord_t Y = (LCD_H - BOX_H) / 2;

  lv_obj_set_style_bg_color(obj, lv_color_make(25, 4, 0), LV_PART_MAIN);
  plainBox(obj, 0, 0, LCD_W, EDGE, 0, red);
  plainBox(obj, 0, LCD_H - EDGE, LCD_W, EDGE, 0, red);
  plainBox(obj, X, Y, W, BOX_H, CARD_RADIUS, lv_color_make(41, 8, 8));
  plainBox(obj, X, Y, W, HEAD_H, CARD_RADIUS, red);
  plainBox(obj, X, Y + HEAD_H / 2, W, HEAD_H - HEAD_H / 2, 0, red);

  centeredText(parent, Y + (HEAD_H - getFontHeight(FONT(XL))) / 2, FONT_XL_INDEX,
               message, lv_color_make(0, 0, 0));
  coord_t y = Y + HEAD_H + EdgeTxStyles::STD_FONT_HEIGHT * 5 / 4;
  centeredText(parent, y, FONT_BOLD_INDEX, "Radio restarted unexpectedly", SCREEN_TEXT);
  centeredText(parent, y + EdgeTxStyles::STD_FONT_HEIGHT * 2, FONT_STD_INDEX,
               "Land as soon as you can", SCREEN_TEXT);
}

void drawFatalErrorScreen(const char* message)
{
  static Window* fatalErrorWindow = nullptr;

  if (!fatalErrorWindow) {
    fatalErrorWindow =
        new Window(MainWindow::instance(), {0, 0, LCD_W, LCD_H});
    fatalErrorWindow->setWindowFlag(OPAQUE);
    etx_solid_bg(fatalErrorWindow->getLvObj(), COLOR_THEME_SECONDARY3_INDEX);

    if (!strcmp(message, STR_EMERGENCY_MODE))
      buildEmergencyScreen(fatalErrorWindow, message);
    else if (!strcmp(message, STR_NO_SDCARD))
      buildInfoScreen(fatalErrorWindow, ICON_SD_CARD, message,
                      "Turn off the radio", "and insert the card");
    else
      new StaticText(fatalErrorWindow, rect_t{0, LCD_H / 2 - EdgeTxStyles::STD_FONT_HEIGHT, LCD_W, EdgeTxStyles::STD_FONT_HEIGHT * 2},
                     message, COLOR_THEME_PRIMARY1_INDEX, FONT(XL) | CENTERED);
  }

  backlightEnable(100);
  LvglWrapper::instance()->run();
}

void runFatalErrorScreen(const char* message)
{
  lcdInitDisplayDriver();

  drawFatalErrorScreen(message);

  // On startup wait for power button to be released
  while (pwrPressed()) {
    WDG_RESET();
  }

  while (true) {
    drawFatalErrorScreen(message);
    WDG_RESET();

    // loop as long as PWR button is pressed
    while (true) {
      uint32_t pwr_check = pwrCheck();
      if (pwr_check == e_power_off) {
        boardOff();
        return;  // only happens in SIMU, required for proper shutdown
      } else if (pwr_check == e_power_on) {
        break;
      }
      WDG_RESET();
    }
  }
}
