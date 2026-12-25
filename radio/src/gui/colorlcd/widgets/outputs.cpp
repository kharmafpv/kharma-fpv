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

#include "edgetx.h"
#include "widget.h"
#include <cstdint>

constexpr int16_t OUTPUT_INVALID_VALUE = INT16_MIN;

#define ETX_STATE_BG_FILL LV_STATE_USER_1

class ChannelValue : public Window
{
 public:
  ChannelValue(Widget* parent, uint8_t col, uint8_t row, coord_t colWidth,
               uint8_t channel, LcdFlags txtColor, LcdFlags barColor) :
      Window(parent,
             {(coord_t)(INSET + col * (colWidth + INSET)), (coord_t)(CARD_GAP + PAD_MEDIUM + row * ROW_HEIGHT), colWidth, ROW_HEIGHT}),
      channel(channel), txtColor(txtColor), barColor(barColor)
  {
    setWindowFlag(NO_FOCUS);

    lv_obj_clear_flag(lvobj, LV_OBJ_FLAG_CLICKABLE);

    delayLoad();
  }

  void delayedInit() override
  {
    padAll(PAD_ZERO);

    lv_style_init(&style);
    lv_style_set_width(&style, lv_pct(100));
    lv_style_set_height(&style, lv_pct(100));

    auto track = lv_obj_create(lvobj);
    lv_obj_clear_flag(track, LV_OBJ_FLAG_CLICKABLE);
    // Room for the number and a 6 letter channel name before the bar
    barX = width() * (LCD_W >= 800 ? 34 : 38) / 100;
    barW = width() * (LCD_W >= 800 ? 42 : 34) / 100;
    lv_obj_set_pos(track, barX, BAR_Y);
    lv_obj_set_size(track, barW, BAR_H);
    etx_obj_add_style(track, styles->circle, LV_PART_MAIN);
    etx_solid_bg(track, COLOR_THEME_SECONDARY2_INDEX);

    bar = lv_obj_create(lvobj);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_clear_flag(bar, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_size(bar, 0, BAR_H);
    etx_obj_add_style(bar, styles->circle, LV_PART_MAIN);
    etx_bg_color_from_flags(bar, barColor);

    valueLabel = etx_label_create(lvobj, FONT_XS_INDEX);
    etx_obj_add_style(valueLabel, styles->text_align_right, LV_PART_MAIN);
    etx_txt_color_from_flags(valueLabel, txtColor);
    lv_obj_add_style(valueLabel, &style, LV_PART_MAIN);
    lv_label_set_text(valueLabel, "");

    chanLabel = etx_label_create(lvobj, FONT_XS_INDEX);
    etx_obj_add_style(chanLabel, styles->text_align_left, LV_PART_MAIN);
    etx_txt_color_from_flags(chanLabel, txtColor);
    lv_label_set_long_mode(chanLabel, LV_LABEL_LONG_CLIP);
    lv_obj_set_width(chanLabel, barX - PAD_TINY);
    lv_label_set_text(chanLabel, "");

    chanHasName = g_model.limitData[channel].name[0] != 0;
    setChannel();

    checkEvents();
  }

  void setChannel()
  {
    char s[16];
    if (chanHasName) {
      formatNumberAsString(s, 16, channel + 1, LEADING0, 2, "", " ");
      strAppend(s + 3, g_model.limitData[channel].name, LEN_CHANNEL_NAME);
    } else {
      getSourceString(s, MIXSRC_FIRST_CH + channel);
    }
    lv_label_set_text(chanLabel, s);
  }

  void checkEvents() override
  {
    if (!loaded) return;

    int16_t value = channelOutputs[channel];

    if (value != lastValue || lastExtendedLimits != g_model.extendedLimits) {
      lastValue = value;
      lastExtendedLimits = g_model.extendedLimits;

      std::string s;
      if (g_eeGeneral.ppmunit == PPM_US)
        s = formatNumberAsString(PPM_CH_CENTER(channel) + value / 2, 0, 0, "", STR_US);
      else if (g_eeGeneral.ppmunit == PPM_PERCENT_PREC1)
        s = formatNumberAsString(calcRESXto1000(value), PREC1, 0, "", "%");
      else
        s = formatNumberAsString(calcRESXto100(value), 0, 0, "", "%");

      if (s != lastText) {
        lastText = s;
        lv_label_set_text(valueLabel, s.c_str());
      }

      const int lim = (g_model.extendedLimits ? (1024 * LIMIT_EXT_PERCENT / 100) : 1024);
      coord_t w = barW;
      int16_t scaledValue = divRoundClosest(w * limit<int16_t>(-lim, value, lim), lim * 2);

      if (scaledValue != lastScaledValue) {
        lastScaledValue = scaledValue;

        // A dot at the center when there is no output
        coord_t fillW = max<coord_t>(abs(scaledValue) + BAR_H / 2, BAR_H);
        coord_t x = barX + (scaledValue > 0 ? w / 2 - BAR_H / 2 : w / 2 + BAR_H / 2 - fillW);
        if (x < barX) { fillW -= barX - x; x = barX; }
        if (x + fillW > barX + w) fillW = barX + w - x;

        lv_obj_set_pos(bar, x, BAR_Y);
        lv_obj_set_size(bar, fillW, BAR_H);
      }
    }

    bool hasName = g_model.limitData[channel].name[0] != 0;
    if (hasName != chanHasName) {
      chanHasName = hasName;
      setChannel();
    }

    Window::checkEvents();
  }

  static LAYOUT_VAL_SCALED(ROW_HEIGHT, 16)
  static constexpr coord_t BAR_H = 8;
  static constexpr coord_t INSET = CARD_GAP + PAD_LARGE;
  static constexpr coord_t BAR_Y = (ROW_HEIGHT - BAR_H) / 2;

 protected:
  uint8_t channel;
  coord_t barX = 0;
  coord_t barW = 0;
  LcdFlags txtColor;
  LcdFlags barColor;
  int16_t lastValue = OUTPUT_INVALID_VALUE;
  int16_t lastScaledValue = OUTPUT_INVALID_VALUE;
  std::string lastText;
  bool lastExtendedLimits = false;
  bool chanHasName = false;
  lv_style_t style;
  lv_obj_t* valueLabel = nullptr;
  lv_obj_t* chanLabel = nullptr;
  lv_obj_t* bar = nullptr;
};

class OutputsWidget : public Widget
{
 public:
  OutputsWidget(const WidgetFactory* factory, Window* parent, const rect_t& rect,
                int screenNum, int zoneNum) :
      Widget(factory, parent, rect, screenNum, zoneNum)
  {
    padAll(PAD_ZERO);

    lv_style_init(&style);
    lv_obj_add_style(lvobj, &style, LV_PART_MAIN);

    etx_obj_add_style(lvobj, styles->bg_opacity_transparent, LV_PART_MAIN);
    etx_obj_add_style(lvobj, styles->bg_opacity_cover,
                      LV_PART_MAIN | ETX_STATE_BG_FILL);

    update();
  }

  void update() override
  {
    auto widgetData = getPersistentData();

    // get background color from options[2]
    etx_bg_color_from_flags(lvobj, widgetData->options[2].value.unsignedValue);

    // Set background opacity from options[1]
    if (widgetData->options[1].value.boolValue)
      lv_obj_add_state(lvobj, ETX_STATE_BG_FILL);
    else
      lv_obj_clear_state(lvobj, ETX_STATE_BG_FILL);

    if (height() <= SHOW_MIN_H || width() <= SHOW_MIN_W)
      return;

    bool changed = false;

    if (fill != widgetData->options[1].value.boolValue) {
      fill = widgetData->options[1].value.boolValue;
      changed = true;
    }

    // Colors
    LcdFlags f = widgetData->options[3].value.unsignedValue;
    if (f != txtColor) { txtColor = f; changed = true; }
    f = widgetData->options[4].value.unsignedValue;
    if (f != barColor) { barColor = f; changed = true; }

    // Setup channels
    uint8_t chan = widgetData->options[0].value.unsignedValue;
    if (chan != firstChan) { firstChan= chan; changed = true; }

    // Get size
    if (width() != lastWidth) { lastWidth = width(); changed = true; }
    if (height() != lastHeight) { lastHeight = height(); changed = true; }
    uint8_t n = (lastHeight - (CARD_GAP + PAD_MEDIUM) * 2) / ChannelValue::ROW_HEIGHT;
    if (n != rows) { rows = n; changed = true; }
    n = (lastWidth > COLS_MIN_W) ? 2 : 1;
    if (n != cols) { cols = n; changed = true; }

    if (changed) {
      clear();
      if (!widgetData->options[1].value.boolValue)
        etx_card_create(lvobj, lastWidth, lastHeight);
      coord_t colWidth = (lastWidth - ChannelValue::INSET * (cols + 1)) / cols;
      uint8_t chan = firstChan;
      for (uint8_t c = 0; c < cols && chan <= MAX_OUTPUT_CHANNELS; c += 1) {
        for (uint8_t r = 0; r < rows && chan <= MAX_OUTPUT_CHANNELS;
             r += 1, chan += 1) {
          new ChannelValue(this, c, r, colWidth, chan - 1, txtColor, barColor);
        }
      }
    }
  }

  static const WidgetOption options[];

 protected:
  coord_t lastWidth = -1;
  coord_t lastHeight = -1;
  uint8_t firstChan = 255;
  bool fill = false;
  uint8_t cols = 0;
  uint8_t rows = 0;
  LcdFlags txtColor = 0;
  LcdFlags barColor = 0;
  lv_style_t style;

  static LAYOUT_VAL_SCALED(SHOW_MIN_W, 100)
  static LAYOUT_VAL_SCALED(SHOW_MIN_H, 20)
  static LAYOUT_VAL_SCALED(COLS_MIN_W, 300)
};

const WidgetOption OutputsWidget::options[] = {
    {STR_FIRST_CHANNEL, WidgetOption::Integer, {1}, {1}, {32}},
    {STR_FILL_BACKGROUND, WidgetOption::Bool, false},
    {STR_BG_COLOR, WidgetOption::Color, COLOR2FLAGS(COLOR_THEME_SECONDARY3_INDEX)},
    {STR_TEXT_COLOR, WidgetOption::Color, COLOR2FLAGS(COLOR_THEME_PRIMARY1_INDEX)},
    {STR_COLOR, WidgetOption::Color, COLOR2FLAGS(COLOR_THEME_FOCUS_INDEX)},
    {nullptr, WidgetOption::Bool}};

BaseWidgetFactory<OutputsWidget> outputsWidget("Outputs",
                                               OutputsWidget::options,
                                               STR_WIDGET_OUTPUTS);
