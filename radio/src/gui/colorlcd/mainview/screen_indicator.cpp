/*
 * Copyright (C) EdgeTX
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

// Added by KHARMA FPV, 2027-01-02

#include "screen_indicator.h"

#include "edgetx.h"
#include "sdcard.h"

#define INDICATOR_STYLE_FILE RADIO_PATH PATH_SEPARATOR "indicator.txt"

static constexpr char STYLES[] = "NDO";
static int8_t style = -1;
static uint8_t seconds = 2;
static uint8_t endless = ENDLESS_SWIPE | ENDLESS_PAGE;

// The file has the style, the seconds and what is endless, such as "N23".
// Without the last one, as in 0.7.1, both are.
static void load()
{
  if (style >= 0 || !sdMounted()) return;
  style = INDICATOR_NUMBER;

  FIL file;
  char text[3] = {};
  UINT n = 0;
  if (f_open(&file, INDICATOR_STYLE_FILE, FA_READ) != FR_OK) return;
  f_read(&file, text, sizeof(text), &n);
  f_close(&file);

  if (text[0] == 'D') style = INDICATOR_DOTS;
  if (text[0] == 'O') style = INDICATOR_OFF;
  int t = text[1] - '0';
  if (t >= INDICATOR_TIME_MIN && t <= INDICATOR_TIME_MAX) seconds = t;
  int e = text[2] - '0';
  if (e >= 0 && e <= (ENDLESS_SWIPE | ENDLESS_PAGE)) endless = e;
}

static void save()
{
  FIL file;
  UINT n;
  if (sdMounted() && f_open(&file, INDICATOR_STYLE_FILE, FA_CREATE_ALWAYS | FA_WRITE) == FR_OK) {
    char text[4] = {STYLES[style], (char)('0' + seconds), (char)('0' + endless), '\n'};
    f_write(&file, text, sizeof(text), &n);
    f_close(&file);
  }
}

IndicatorStyle loadIndicatorStyle()
{
  load();
  return style < 0 ? INDICATOR_NUMBER : IndicatorStyle(style);
}

void saveIndicatorStyle(IndicatorStyle value)
{
  load();
  style = value;
  save();
}

int loadIndicatorTime()
{
  load();
  return seconds;
}

void saveIndicatorTime(int value)
{
  style = loadIndicatorStyle();
  seconds = value;
  save();
}

bool isEndless(EndlessScreens what)
{
  load();
  return endless & what;
}

void setEndless(EndlessScreens what, bool on)
{
  style = loadIndicatorStyle();
  endless = on ? endless | what : endless & ~what;
  save();
}

static constexpr coord_t PILL_H = LCD_W >= 800 ? 30 : 22;
static constexpr coord_t DOT = LCD_W >= 800 ? 8 : 6;
static constexpr coord_t DOT_LONG = DOT * 3;

void ScreenIndicator::create(lv_obj_t* parent)
{
  pill = lv_obj_create(parent);
  lv_obj_clear_flag(pill, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_size(pill, LV_SIZE_CONTENT, PILL_H);
  lv_obj_set_style_radius(pill, LV_RADIUS_CIRCLE, LV_PART_MAIN);
  lv_obj_set_style_pad_hor(pill, PILL_H / 2 - 2, LV_PART_MAIN);
  lv_obj_set_style_pad_ver(pill, 0, LV_PART_MAIN);
  lv_obj_set_style_pad_column(pill, DOT - 1, LV_PART_MAIN);
  lv_obj_set_flex_flow(pill, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(pill, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  etx_solid_bg(pill, COLOR_THEME_PRIMARY1_INDEX);
  // A ring in the color of the page keeps it apart from what is behind it
  lv_obj_set_style_outline_width(pill, LCD_W >= 800 ? 3 : 2, LV_PART_MAIN);
  lv_obj_set_style_outline_color(pill, makeLvColor(COLOR_THEME_SECONDARY3), LV_PART_MAIN);

  label = etx_label_create(pill, LCD_W >= 800 ? FONT_BOLD_INDEX : FONT_XS_INDEX);
  etx_txt_color(label, COLOR_THEME_PRIMARY2_INDEX);

  for (auto& dot : dots) {
    dot = lv_obj_create(pill);
    lv_obj_clear_flag(dot, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_size(dot, DOT, DOT);
    lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, LV_PART_MAIN);
    etx_solid_bg(dot, COLOR_THEME_PRIMARY2_INDEX);
  }

  lv_obj_add_flag(pill, LV_OBJ_FLAG_HIDDEN);
}

static void setVisible(lv_obj_t* obj, bool on)
{
  if (on)
    lv_obj_clear_flag(obj, LV_OBJ_FLAG_HIDDEN);
  else
    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
}

void ScreenIndicator::show(unsigned view, unsigned count)
{
  auto s = loadIndicatorStyle();
  if (s == INDICATOR_OFF || count < 2) return;

  setVisible(label, s == INDICATOR_NUMBER);
  if (s == INDICATOR_NUMBER) lv_label_set_text_fmt(label, "%u / %u", view + 1, count);
  for (unsigned i = 0; i < MAX_CUSTOM_SCREENS; i += 1) {
    setVisible(dots[i], s == INDICATOR_DOTS && i < count);
    lv_obj_set_width(dots[i], i == view ? DOT_LONG : DOT);
    lv_obj_set_style_bg_opa(dots[i], i == view ? LV_OPA_COVER : LV_OPA_40, LV_PART_MAIN);
  }
  open(LV_ALIGN_TOP_MID, EdgeTxStyles::MENU_HEADER_HEIGHT + PAD_TINY);
}

void ScreenIndicator::showExitHint()
{
  setVisible(label, true);
  lv_label_set_text(label, "Hold RTN to exit");
  for (auto dot : dots) setVisible(dot, false);
  open(LV_ALIGN_BOTTOM_MID, -PAD_LARGE);
}

void ScreenIndicator::open(lv_align_t align, coord_t y)
{
  lv_obj_align(pill, align, 0, y);
  setVisible(pill, true);
  visible = true;
  hideTime = get_tmr10ms() + loadIndicatorTime() * 100;
}

void ScreenIndicator::hide()
{
  setVisible(pill, false);
  visible = false;
}

void ScreenIndicator::check()
{
  if (visible && (int32_t)(get_tmr10ms() - hideTime) >= 0) hide();
}
