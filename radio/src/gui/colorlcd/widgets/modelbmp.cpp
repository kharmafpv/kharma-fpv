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

#include <memory>

#include "edgetx.h"
#include "widget.h"

#define ETX_STATE_BG_FILL LV_STATE_USER_1

class ModelBitmapWidget : public Widget
{
 public:
  ModelBitmapWidget(const WidgetFactory* factory, Window* parent, const rect_t& rect,
                    int screenNum, int zoneNum) :
      Widget(factory, parent, rect, screenNum, zoneNum)
  {
    etx_obj_add_style(lvobj, styles->bg_opacity_transparent, LV_PART_MAIN);
    etx_obj_add_style(lvobj, styles->bg_opacity_cover,
                      LV_PART_MAIN | ETX_STATE_BG_FILL);

    delayLoad();
  }

  void delayedInit() override
  {
    card = etx_card_create(lvobj, width(), height());

    label = new StaticText(this, rect_t{}, "");
    label->hide();

    image = new StaticBitmap(this, {0, 0, width(), height()});
    image->hide();

    checkEvents();
  }

  void checkEvents() override
  {
    if (!loaded) return;

    Widget::checkEvents();

    if (getHash() != deps_hash) {
      update();
    }

    char s[LEN_MODEL_NAME + 1];
    strAppend(s, g_model.header.name, LEN_MODEL_NAME);
    if (label->getText() != s) {
      label->setText(s);
      setLabelFont();
    }
  }

  // Font size from options[1], or smaller when the name is too long
  void setLabelFont()
  {
    auto font = (FontIndex)getPersistentData()->options[1].value.unsignedValue;
    coord_t w = width() - (isLarge ? LARGE_LBL_X + CARD_GAP + PAD_SMALL : 0);
    const char* s = label->getText().c_str();
    if (font >= FONT_L_INDEX && getTextWidth(s, 0, LcdFlags(font) << 8u) > w)
      font = FONT_STD_INDEX;
    if (font <= FONT_BOLD_INDEX && getTextWidth(s, 0, LcdFlags(font) << 8u) > w)
      font = FONT_XS_INDEX;
    etx_font(label->getLvObj(), font);
  }

  void update() override
  {
    if (!loaded) return;

    auto widgetData = getPersistentData();

    isLarge = rect.h >= LARGE_H && rect.w >= LARGE_W;

    setLabelFont();

    // set font colour from options[0], if use theme color option off
    if (widgetData->options[4].value.boolValue) {
      etx_txt_color(label->getLvObj(), COLOR_THEME_PRIMARY1_INDEX,
                    LV_PART_MAIN);
    } else {
      etx_txt_color_from_flags(label->getLvObj(), widgetData->options[0].value.unsignedValue);
    }

    // Set label position
    if (isLarge)
      lv_obj_set_pos(label->getLvObj(), LARGE_LBL_X, LARGE_LBL_Y);
    else
      lv_obj_set_pos(label->getLvObj(), 0, 0);

    // get fill color from options[3]
    etx_bg_color_from_flags(lvobj, widgetData->options[3].value.unsignedValue);

    // Set background opacity from options[2]
    if (widgetData->options[2].value.boolValue)
      lv_obj_add_state(lvobj, ETX_STATE_BG_FILL);
    else
      lv_obj_clear_state(lvobj, ETX_STATE_BG_FILL);

    if (widgetData->options[2].value.boolValue || screenNum < 0)
      lv_obj_add_flag(card, LV_OBJ_FLAG_HIDDEN);
    else
      lv_obj_clear_flag(card, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_size(card, width() - CARD_GAP * 2, height() - CARD_GAP * 2);

    coord_t xo = isLarge ? CARD_GAP + PAD_LARGE : 0;
    coord_t w = width() - xo * 2;
    coord_t h = height() - (isLarge ? LARGE_IMG_H + CARD_GAP + PAD_LARGE : 0);
    bool sizeChg = (w != image->width()) || (h != image->height());

    if (sizeChg)
      image->setRect({xo, isLarge ? LARGE_IMG_H : 0, w, h});

    if (!image->hasImage() || deps_hash != getHash() || sizeChg) {
      if (g_model.header.bitmap[0]) {
        char filename[LEN_BITMAP_NAME + 1];
        strAppend(filename, g_model.header.bitmap, LEN_BITMAP_NAME);
        std::string fullpath =
            std::string(BITMAPS_PATH PATH_SEPARATOR) + filename;

        image->setSource(fullpath.c_str());
      } else {
        image->clearSource();
      }
      deps_hash = getHash();
    }

    image->show(image->hasImage());

    label->show(isLarge || !image->hasImage());
  }

  static const WidgetOption options[];

 protected:
  bool isLarge = false;
  uint32_t deps_hash = 0;
  lv_obj_t* card = nullptr;
  StaticText* label = nullptr;
  StaticBitmap* image = nullptr;

  uint32_t getHash() { return hash(g_model.header.bitmap, LEN_BITMAP_NAME); }

  static LAYOUT_VAL_SCALED(LARGE_W, 120)
  static LAYOUT_VAL_SCALED(LARGE_H, 96)
  static LAYOUT_VAL_SCALED(LARGE_LBL_X, 19)
  static LAYOUT_VAL_SCALED(LARGE_LBL_Y, 14)
  static LAYOUT_VAL_SCALED(LARGE_IMG_H, 52)
};

const WidgetOption ModelBitmapWidget::options[] = {
    {STR_COLOR, WidgetOption::Color, COLOR2FLAGS(COLOR_THEME_SECONDARY1_INDEX)},
    {STR_SIZE, WidgetOption::TextSize, FONT_L_INDEX},
    {STR_FILL_BACKGROUND, WidgetOption::Bool, false},
    {STR_BG_COLOR, WidgetOption::Color, COLOR2FLAGS(COLOR_THEME_SECONDARY3_INDEX)},
    {STR_USE_THEME_COLOR, WidgetOption::Bool, true},
    {nullptr, WidgetOption::Bool}};

BaseWidgetFactory<ModelBitmapWidget> modelBitmapWidget(
    "ModelBmp", ModelBitmapWidget::options, STR_WIDGET_MODELBMP);
