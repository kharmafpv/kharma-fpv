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

#include "model_battery.h"

#include "edgetx.h"
#include "level_color.h"
#include "numberedit.h"
#include "segments.h"
#include "toggleswitch.h"

#if defined(BATTERY_LEVELS)

#define SET_DIRTY() storageDirty(EE_MODEL)

// Radio battery: meter range and "Battery low" alarm, in 0.1V
static constexpr struct {
  uint8_t min, max, low;
} RADIO_BATTERIES[] = {
    {BATTERY_MIN, BATTERY_MAX, BATTERY_WARN},
    {62, 84, 68},  // Li-ion 2S
    {70, 84, 72},  // LiPo 2S
};

static int radioBatteryType()
{
  for (int i = 0; i < (int)DIM(RADIO_BATTERIES); i += 1) {
    auto& b = RADIO_BATTERIES[i];
    if (g_eeGeneral.vBatMin + 90 == b.min && g_eeGeneral.vBatMax + 120 == b.max &&
        g_eeGeneral.vBatWarn == b.low)
      return i;
  }
  return -1;
}

static void setRadioBatteryType(int i)
{
  auto& b = RADIO_BATTERIES[i];
  g_eeGeneral.vBatMin = b.min - 90;
  g_eeGeneral.vBatMax = b.max - 120;
  g_eeGeneral.vBatWarn = b.low;
  storageDirty(EE_GENERAL);
}

static Level zoneLevel(int i) { return Level(LEVEL_CRITICAL - i); }

ModelBatteryPage::ModelBatteryPage() :
    SubPage(ICON_MODEL_TELEMETRY, STR_MENUTELEMETRY, "Battery and signal", true)
{
  constexpr coord_t ROW_W = LCD_W - PAD_SMALL * 2 - PAD_MEDIUM * 2;
  constexpr coord_t WIDE_X = LCD_W * 3 / 10;
  constexpr coord_t WIDE_W = ROW_W - WIDE_X + PAD_MEDIUM - PAD_LARGE;
  constexpr coord_t NUM_X = LCD_W * 2 / 5;
  constexpr coord_t NUM_W = EdgeTxStyles::EDIT_FLD_WIDTH_NARROW;

  body->padBottom(PAD_LARGE * 2);

  line("Battery type", WIDE_X, [=](Window* w, coord_t x, coord_t y) {
    type = new Segments(
        w, {x, y, WIDE_W, 0}, {"LiPo", "LiHV", "Li-ion", "Custom"},
        []() { return (int)g_model.battType; },
        [=](int value) {
          // Custom starts from the values that are shown now
          if (value == BATTERY_CUSTOM) setLimit(LOW, batteryLimits().low);
          g_model.battType = value;
          SET_DIRTY();
          refresh();
        });
  });

  line("Cells", NUM_X, [=](Window* w, coord_t x, coord_t y) {
    auto edit = new NumberEdit(w, {x, y, NUM_W, 0}, 0, 14,
                               GET_SET_DEFAULT(g_model.battCells));
    edit->setZeroText("Auto");
    edit->setSuffix("S");
  });

  line("Full / Low / Critical", NUM_X, [=](Window* w, coord_t x, coord_t y) {
    for (int i = FULL; i <= CRITICAL; i += 1) {
      limits[i] = new NumberEdit(
          w, {(coord_t)(x + i * (NUM_W + PAD_SMALL)), y, NUM_W, 0}, 240, 440,
          [=]() {
            auto l = batteryLimits();
            return i == FULL ? l.full : i == LOW ? l.low : l.critical;
          },
          [=](int value) { setLimit(i, value); }, PREC2);
      limits[i]->setSuffix("V");
      lv_obj_set_style_text_color(limits[i]->getLvObj(), levelColor(Level(i), true), LV_PART_MAIN);
    }
  });

  // Where the colors change, from empty to full
  constexpr coord_t ZONE_H = LCD_W >= 800 ? 12 : 8;
  auto bar = new Window(body, {PAD_MEDIUM, y, ROW_W, ZONE_H + PAD_LARGE * 2});
  bar->padAll(PAD_ZERO);
  y += bar->height();
  zoneWidth = ROW_W - PAD_LARGE * 2;
  for (int i = 0; i < 3; i += 1) {
    zones[i] = lv_obj_create(bar->getLvObj());
    lv_obj_clear_flag(zones[i], LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_height(zones[i], ZONE_H);
    lv_obj_set_y(zones[i], PAD_LARGE);
    lv_obj_set_style_radius(zones[i], ZONE_H / 2, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(zones[i], LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(zones[i], levelColor(zoneLevel(i)), LV_PART_MAIN);
  }

  line("Signal: Low / Critical", NUM_X, [=](Window* w, coord_t x, coord_t y) {
    signal[0] = new NumberEdit(w, {x, y, NUM_W, 0}, 5, 100,
                               GET_SET_WITH_OFFSET(g_model.signalLow, 70));
    signal[1] = new NumberEdit(w, {(coord_t)(x + NUM_W + PAD_SMALL), y, NUM_W, 0}, 0, 95,
                               GET_SET_WITH_OFFSET(g_model.signalCritical, 50));
    signal[0]->setAvailableHandler([](int value) { return value > 50 + g_model.signalCritical; });
    signal[1]->setAvailableHandler([](int value) { return value < 70 + g_model.signalLow; });
    for (int i = 0; i < 2; i += 1) {
      signal[i]->setSuffix("%");
      lv_obj_set_style_text_color(signal[i]->getLvObj(), levelColor(Level(i + 1), true), LV_PART_MAIN);
    }
  });

  line("Voice alerts", NUM_X, [=](Window* w, coord_t x, coord_t y) {
    new ToggleSwitch(w, {x, y, 0, 0}, GET_SET_DEFAULT(g_model.battAlert));
  });

  line("Radio battery", WIDE_X, [=](Window* w, coord_t x, coord_t y) {
    radioType = new Segments(
        w, {x, y, WIDE_W, 0}, {"Default", "Li-ion 2S", "LiPo 2S"}, radioBatteryType,
        [=](int value) {
          setRadioBatteryType(value);
          refresh();
        });
  });

  line("Radio battery low", NUM_X, [=](Window* w, coord_t x, coord_t y) {
    radioLow = new NumberEdit(
        w, {x, y, NUM_W, 0}, 30, 120, []() { return (int)g_eeGeneral.vBatWarn; },
        [=](int value) {
          g_eeGeneral.vBatWarn = value;
          storageDirty(EE_GENERAL);
          radioType->update();
        },
        PREC1);
    radioLow->setSuffix("V");
    lv_obj_set_style_text_color(radioLow->getLvObj(), levelColor(LEVEL_CRITICAL, true), LV_PART_MAIN);
  });

  refresh();
  enableRefresh();
}

void ModelBatteryPage::line(const char* title, coord_t x,
                            std::function<void(Window*, coord_t, coord_t)> create)
{
  auto w = new SetupLine(body, y, x, PAD_SMALL, title, create);
  y += w->height() + PAD_TINY;
}

void ModelBatteryPage::setLimit(int which, int value)
{
  auto l = batteryLimits();
  if (which == FULL) l.full = value;
  if (which == LOW) l.low = value;
  if (which == CRITICAL) l.critical = value;
  g_model.battType = BATTERY_CUSTOM;
  g_model.battFull = l.full - 420;
  g_model.battLow = l.low - 350;
  g_model.battCritical = l.critical - 330;
  SET_DIRTY();
  refresh();
}

void ModelBatteryPage::refresh()
{
  auto l = batteryLimits();
  // Full > Low > Critical
  if (limits[FULL]) {
    limits[FULL]->setMin(l.low + 10);
    limits[LOW]->setMin(l.critical + 5);
    limits[LOW]->setMax(l.full - 10);
    limits[CRITICAL]->setMax(l.low - 5);
    for (auto edit : limits) edit->update();
  }
  if (type) type->update();
  if (radioType) radioType->update();
  if (radioLow) radioLow->update();

  int empty = l.critical - 10;
  int ends[] = {empty, l.critical, l.low, l.full};
  for (int i = 0; i < 3; i += 1) {
    if (!zones[i]) return;
    coord_t x1 = zoneWidth * (ends[i] - empty) / (l.full - empty);
    coord_t x2 = zoneWidth * (ends[i + 1] - empty) / (l.full - empty);
    lv_obj_set_x(zones[i], PAD_LARGE + x1);
    lv_obj_set_width(zones[i], x2 - x1 - (i < 2 ? PAD_TINY : 0));
  }
}

#endif
