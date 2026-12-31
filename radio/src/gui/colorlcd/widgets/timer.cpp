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

#include "bitmaps.h"
#include "edgetx.h"
#include "widget.h"

#define ETX_STATE_BG_WARNING LV_STATE_USER_1
#define ETX_NAME_TXT_WARNING LV_STATE_USER_2
#define ETX_NAME_COLOR_WHITE LV_STATE_USER_3
#define ETX_VALUE_SMALL_FONT LV_STATE_USER_1
#define ETX_VALUE_LARGE_FONT LV_STATE_USER_3

class TimerWidget : public Widget
{
 public:
  TimerWidget(const WidgetFactory* factory, Window* parent, const rect_t& rect,
              int screenNum, int zoneNum) :
      Widget(factory, parent, rect, screenNum, zoneNum)
  {
    delayLoad();
  }

  void delayedInit() override
  {
    etx_solid_bg(lvobj, COLOR_THEME_WARNING_INDEX,
                 LV_PART_MAIN | ETX_STATE_BG_WARNING);

    lv_style_init(&style);
    lv_style_set_width(&style, lv_pct(100));
    lv_style_set_height(&style, LV_SIZE_CONTENT);

    timerBg = etx_card_create(lvobj, width(), height());
    etx_bg_color(timerBg, COLOR_THEME_WARNING_INDEX, ETX_STATE_BG_WARNING);

    // Timer name
    nameLabel = etx_label_create(lvobj, FONT_XS_INDEX);
    lv_label_set_text(nameLabel, "");
    lv_obj_add_style(nameLabel, &style, LV_PART_MAIN);
    etx_obj_add_style(nameLabel, styles->text_align_left, LV_PART_MAIN);
    etx_txt_color(nameLabel, COLOR_THEME_SECONDARY1_INDEX);
    etx_txt_color(nameLabel, COLOR_WHITE_INDEX,
                  LV_PART_MAIN | ETX_NAME_TXT_WARNING);
    etx_txt_color(nameLabel, COLOR_THEME_PRIMARY1_INDEX,
                  LV_PART_MAIN | ETX_NAME_COLOR_WHITE);

    // Timer value - on small size widgets
    valLabel = etx_label_create(lvobj);
    lv_label_set_text(valLabel, "");
    lv_obj_add_style(valLabel, &style, LV_PART_MAIN);
    etx_txt_color(valLabel, COLOR_THEME_PRIMARY1_INDEX);
    etx_font(valLabel, FONT_XS_INDEX, LV_PART_MAIN | ETX_VALUE_SMALL_FONT);
    etx_font(valLabel, FONT_XL_INDEX, LV_PART_MAIN | ETX_VALUE_LARGE_FONT);
    etx_txt_color(valLabel, COLOR_WHITE_INDEX,
                  LV_PART_MAIN | ETX_NAME_TXT_WARNING);

    // Progress - on large widgets
    for (auto o : {&track, &fill}) {
      *o = lv_obj_create(lvobj);
      lv_obj_clear_flag(*o, LV_OBJ_FLAG_CLICKABLE);
      etx_obj_add_style(*o, styles->circle, LV_PART_MAIN);
      etx_solid_bg(*o, (o == &track) ? COLOR_THEME_SECONDARY2_INDEX : COLOR_THEME_FOCUS_INDEX);
    }

    update();
    checkEvents();
  }

  void checkEvents() override
  {
    if (!loaded) return;

    Widget::checkEvents();

    auto widgetData = getPersistentData();

    uint32_t index = widgetData->options[0].value.unsignedValue;
    TimerData& timerData = g_model.timers[index];
    TimerState& timerState = timersStates[index];

    if (lastValue != timerState.val || lastStartValue != timerData.start) {
      lastValue = timerState.val;
      lastStartValue = timerData.start;

      int val = lastValue;
      if (lastStartValue && timerData.showElapsed &&
          (int)lastStartValue != lastValue)
        val = (int)lastStartValue - lastValue;

      char str[LEN_TIMER_STRING];
      TimerOptions timerOptions;
      timerOptions.options = (abs(val) >= 3600) ? SHOW_TIME : SHOW_TIMER;
      getTimerString(str, val, timerOptions);
      lv_label_set_text(valLabel, str);

      if (!isLarge && width() <= SMALL_TXT_MAX_W && height() <= SMALL_TXT_MAX_H && abs(val) >= 3600)
        lv_obj_add_state(valLabel, ETX_VALUE_SMALL_FONT);
      else
        lv_obj_clear_state(valLabel, ETX_VALUE_SMALL_FONT);

      if (isLarge) {
        // Remaining (or elapsed) part of a countdown
        coord_t w = lv_obj_get_style_width(track, LV_PART_MAIN);
        coord_t l = 0;
        if (lastStartValue && lastValue > 0) {
          l = w * min<int>(lastValue, lastStartValue) / (int)lastStartValue;
          if (timerData.showElapsed) l = w - l;
        }
        lv_obj_set_width(fill, max<coord_t>(l, BAR_H));
        if (l > 0)
          lv_obj_clear_flag(fill, LV_OBJ_FLAG_HIDDEN);
        else
          lv_obj_add_flag(fill, LV_OBJ_FLAG_HIDDEN);
      }
    }

    // Set colors if timer has elapsed.
    bool warning = (lastValue < 0) && BLINK_ON_PHASE;
    if (warning != lastWarning) {
      lastWarning = warning;
      if (warning) {
        if (isLarge) {
          lv_obj_add_state(nameLabel, ETX_NAME_TXT_WARNING);
          lv_obj_add_state(valLabel, ETX_NAME_TXT_WARNING);
          lv_obj_clear_state(lvobj, ETX_STATE_BG_WARNING);
          lv_obj_add_state(timerBg, ETX_STATE_BG_WARNING);
        } else {
          lv_obj_add_state(lvobj, ETX_STATE_BG_WARNING);
        }
      } else {
        if (isLarge) {
          lv_obj_clear_state(nameLabel, ETX_NAME_TXT_WARNING);
          lv_obj_clear_state(valLabel, ETX_NAME_TXT_WARNING);
          lv_obj_clear_state(timerBg, ETX_STATE_BG_WARNING);
        }
        lv_obj_clear_state(lvobj, ETX_STATE_BG_WARNING);
      }
    }
  }

  static const WidgetOption options[];

  static LAYOUT_VAL_SCALED(SMALL_TXT_MAX_W, 100)
  static LAYOUT_VAL_SCALED(SMALL_TXT_MAX_H, 40)
  static LAYOUT_VAL_SCALED(VAL_LBL_Y, 20)
  static LAYOUT_VAL_SCALED(TMR_LRG_W, 180)
  static LAYOUT_VAL_SCALED(TMR_LRG_H, 70)
  static LAYOUT_VAL_SCALED(BAR_H, 8)
  static constexpr coord_t INSET = CARD_GAP + PAD_LARGE + PAD_TINY;

 protected:
  tmrval_t lastValue = 0;
  uint32_t lastStartValue = -1;
  int8_t lastWarning = -1;
  bool isLarge = false;
  lv_style_t style;
  lv_obj_t* nameLabel = nullptr;
  lv_obj_t* valLabel = nullptr;
  lv_obj_t* track = nullptr;
  lv_obj_t* fill = nullptr;
  lv_obj_t* timerBg = nullptr;

  void update() override
  {
    if (!loaded) return;

    auto widgetData = getPersistentData();

    // Set up widget from options.
    char s[16];

    uint32_t index = widgetData->options[0].value.unsignedValue;
    TimerData& timerData = g_model.timers[index];

    bool hasName = ZLEN(timerData.name) > 0;

    // Force value and color refresh
    lastStartValue = -1;
    lastWarning = -1;

    if (width() >= TMR_LRG_W && height() >= TMR_LRG_H) {
      isLarge = true;
      coord_t h = EdgeTxStyles::STD_FONT_HEIGHT + getFontHeight(FONT(XL)) + PAD_LARGE + BAR_H;
      coord_t y = (height() - h) / 2, w = width() - INSET * 2;
      lv_obj_set_size(timerBg, width() - CARD_GAP * 2, height() - CARD_GAP * 2);
      lv_obj_set_pos(nameLabel, INSET, y);
      lv_obj_set_width(nameLabel, w);
      y += EdgeTxStyles::STD_FONT_HEIGHT;
      lv_obj_set_pos(valLabel, INSET, y);
      lv_obj_add_state(valLabel, ETX_VALUE_LARGE_FONT);
      y += getFontHeight(FONT(XL)) + PAD_LARGE;
      for (auto o : {track, fill}) {
        lv_obj_set_pos(o, INSET, y);
        lv_obj_set_size(o, w, BAR_H);
        lv_obj_clear_flag(o, LV_OBJ_FLAG_HIDDEN);
      }
      lv_obj_clear_state(nameLabel, ETX_NAME_COLOR_WHITE);
      lv_obj_clear_flag(timerBg, LV_OBJ_FLAG_HIDDEN);
    } else {
      isLarge = false;
      lv_obj_set_pos(nameLabel, PAD_TINY, 0);
      lv_obj_set_width(nameLabel, lv_pct(100));
      lv_obj_add_state(nameLabel, ETX_NAME_COLOR_WHITE);

      lv_obj_set_pos(valLabel, PAD_THREE, VAL_LBL_Y);
      lv_obj_clear_state(valLabel, ETX_VALUE_LARGE_FONT);
      for (auto o : {track, fill, timerBg}) lv_obj_add_flag(o, LV_OBJ_FLAG_HIDDEN);
    }

    // name
    if (hasName) {
      strAppend(s, timerData.name, LEN_TIMER_NAME);
    } else {  // user name not exist "TMRn"
      formatNumberAsString(s, 16, index + 1, 1, 0, isLarge ? "Timer " : "TMR");
    }
    lv_label_set_text(nameLabel, s);
    lastStartValue = -1;  // redraw the value
  }

};

const WidgetOption TimerWidget::options[] = {
    {STR_TIMER_SOURCE, WidgetOption::Timer, 0},
    {nullptr, WidgetOption::Bool}};

BaseWidgetFactory<TimerWidget> timerWidget("Timer", TimerWidget::options,
                                           STR_WIDGET_TIMER);
