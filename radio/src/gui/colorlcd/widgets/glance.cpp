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

// Modified by KHARMA FPV, 2026-12-25: interface redesign

// Added by KHARMA FPV, 2026-12-25: flight information on one screen

#include "edgetx.h"
#include "static.h"
#include "widget.h"
#include "level_color.h"

#define ETX_STATE_ALERT LV_STATE_USER_1
#define ETX_STATE_DIM LV_STATE_USER_2
#define ETX_STATE_LOW LV_STATE_USER_3

// Sizes for 800x480, 480x320 and 480x272
static constexpr coord_t size(coord_t large, coord_t medium, coord_t low)
{
  return LCD_W >= 800 ? large : LCD_H >= 320 ? medium : low;
}

class GlanceWidget : public Widget
{
 public:
  GlanceWidget(const WidgetFactory* factory, Window* parent, const rect_t& rect,
               int screenNum, int zoneNum) :
      Widget(factory, parent, rect, screenNum, zoneNum)
  {
    delayLoad();
  }

  void delayedInit() override
  {
    moveLimits();
    build();
  }

  void update() override
  {
    if (loaded) build();
  }

  void checkEvents() override
  {
    if (!loaded) return;
    Widget::checkEvents();

    if (width() != builtW || height() != builtH) {
      build();
      return;
    }
    if (!ready) return;
    if (light != isLightTheme()) {
      build();
      return;
    }

    tmr10ms_t now = get_tmr10ms();
    if ((tmr10ms_t)(now - lastUpdate) < PERIOD) return;
    lastUpdate = now;
    refresh();
  }

  static const WidgetOption options[];

 protected:
  static constexpr tmr10ms_t PERIOD = 25;

  static constexpr coord_t MARGIN = size(20, 10, 10);
  static constexpr coord_t GAP = size(16, 12, 10);
  static constexpr coord_t INNER = size(20, 11, 11);
  static constexpr coord_t TITLE_Y = size(12, 8, 6);
  static constexpr coord_t SMALL_H = size(108, 80, 64);
  static constexpr coord_t SMALL_Y = size(44, 32, 21);
  static constexpr coord_t GAUGE_Y = size(40, 22, 16);        // value in a flat card
  static constexpr coord_t GAUGE_SUB_Y = size(58, 36, 29);
  static constexpr coord_t GAUGE_BAR = size(18, 10, 7);       // bar to the bottom edge
  static constexpr coord_t LARGE_Y = size(54, 34, 20);        // value in a tall card
  static constexpr coord_t LARGE_SUB = size(76, 48, 38);      // detail to the bottom edge
  static constexpr coord_t LARGE_BAR = size(24, 16, 11);
  static constexpr coord_t PICTURE_Y = size(48, 30, 26);
  static constexpr coord_t BAR_H = size(12, 7, 6);
  static constexpr coord_t MIN_W = size(700, 440, 440);
  static constexpr coord_t MIN_H = size(380, 260, 215);
  static constexpr FontIndex TEXT_FONT = LCD_W >= 800 ? FONT_STD_INDEX : FONT_XS_INDEX;

  // Large card: title, note, value, detail and a level bar
  struct Gauge {
    lv_obj_t* value;
    lv_obj_t* note;
    lv_obj_t* sub;
    lv_obj_t* fill;
  };

  coord_t builtW = 0, builtH = 0;
  coord_t barW = 0;
  bool ready = false;
  bool seen = false;
  tmr10ms_t lastUpdate = 0;
  std::string picName;
  bool light = false;
  int radioLevel = -1;
  lv_obj_t* modelName = nullptr;
  lv_obj_t* state = nullptr;
  lv_obj_t* radio = nullptr;
  lv_obj_t* clock = nullptr;
  lv_obj_t* noPicture = nullptr;
  StaticBitmap* picture = nullptr;
  Gauge batt = {}, link = {};
  lv_obj_t *timeVal = nullptr, *usedVal = nullptr, *ampVal = nullptr, *satsVal = nullptr;

  lv_obj_t* text(lv_obj_t* parent, coord_t x, coord_t y, coord_t w, FontIndex font,
                 LcdColorIndex color, lv_text_align_t align = LV_TEXT_ALIGN_LEFT)
  {
    auto l = etx_label_create(parent, font);
    lv_label_set_long_mode(l, LV_LABEL_LONG_CLIP);
    lv_obj_set_pos(l, x, y);
    lv_obj_set_width(l, w);
    lv_obj_set_style_text_align(l, align, LV_PART_MAIN);
    etx_txt_color(l, color);
    etx_txt_color(l, COLOR_THEME_DISABLED_INDEX, ETX_STATE_DIM);
    etx_txt_color(l, COLOR_THEME_WARNING_INDEX, ETX_STATE_ALERT);
    lv_obj_set_style_text_color(l, levelColor(LEVEL_LOW, true), ETX_STATE_LOW);
    lv_label_set_text(l, "");
    return l;
  }

  lv_obj_t* card(coord_t x, coord_t y, coord_t w, coord_t h, const char* title)
  {
    auto c = lv_obj_create(lvobj);
    lv_obj_clear_flag(c, LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_pos(c, x, y);
    lv_obj_set_size(c, w, h);
    lv_obj_set_style_radius(c, CARD_RADIUS, LV_PART_MAIN);
    etx_solid_bg(c, COLOR_THEME_PRIMARY2_INDEX);
    if (title)
      lv_label_set_text(text(c, INNER, TITLE_Y, w - INNER * 2, TEXT_FONT,
                             COLOR_THEME_DISABLED_INDEX), title);
    return c;
  }

  lv_obj_t* pill(lv_obj_t* parent, coord_t y, coord_t w, LcdColorIndex color)
  {
    auto o = lv_obj_create(parent);
    lv_obj_clear_flag(o, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_pos(o, INNER, y);
    lv_obj_set_size(o, w, BAR_H);
    etx_obj_add_style(o, styles->circle, LV_PART_MAIN);
    etx_solid_bg(o, color);
    return o;
  }

  void gauge(Gauge& g, coord_t x, coord_t y, coord_t w, coord_t h, const char* title)
  {
    auto c = card(x, y, w, h, title);
    bool large = h > SMALL_H * 3 / 2;
    g.note = text(c, w / 2, TITLE_Y, w / 2 - INNER, TEXT_FONT,
                  COLOR_THEME_DISABLED_INDEX, LV_TEXT_ALIGN_RIGHT);
    if (large) {
      g.value = text(c, INNER, LARGE_Y, w - INNER * 2, FONT_XXL_INDEX, COLOR_THEME_PRIMARY1_INDEX);
      g.sub = text(c, INNER, h - LARGE_SUB, w - INNER * 2, TEXT_FONT, COLOR_THEME_DISABLED_INDEX);
    } else {
      g.value = text(c, INNER, GAUGE_Y, w / 2 - INNER, FONT_XL_INDEX, COLOR_THEME_PRIMARY1_INDEX);
      g.sub = text(c, w / 2 - INNER, GAUGE_SUB_Y, w / 2, TEXT_FONT,
                   COLOR_THEME_DISABLED_INDEX, LV_TEXT_ALIGN_RIGHT);
    }
    coord_t y1 = h - BAR_H - (large ? LARGE_BAR : GAUGE_BAR);
    pill(c, y1, barW, COLOR_THEME_SECONDARY2_INDEX);
    g.fill = pill(c, y1, BAR_H, COLOR_THEME_FOCUS_INDEX);
    lv_obj_set_style_bg_color(g.fill, levelColor(LEVEL_OK), LV_PART_MAIN);
    lv_obj_set_style_bg_color(g.fill, levelColor(LEVEL_LOW), ETX_STATE_LOW);
    etx_bg_color(g.fill, COLOR_THEME_WARNING_INDEX, ETX_STATE_ALERT);
  }

  lv_obj_t* small(int i, coord_t y, const char* title)
  {
    coord_t w = (width() - MARGIN * 2 - GAP * 3) / 4;
    auto c = card(MARGIN + i * (w + GAP), y, w, SMALL_H, title);
    return text(c, INNER, SMALL_Y, w - INNER * 2, FONT_XL_INDEX, COLOR_THEME_PRIMARY1_INDEX);
  }

  // Until 0.6.1 every Glance had its own limits. Move them to the model once.
  void moveLimits()
  {
#if defined(BATTERY_LEVELS)
    auto& o = getPersistentData()->options;
    int cells = o[0].value.signedValue;
    int low = o[1].value.signedValue;
    int signal = o[2].value.signedValue;
    if (cells == 0 && low == 350 && signal == 70) return;
    if (cells && !g_model.battCells) g_model.battCells = cells;
    if (low != 350 && g_model.battType == BATTERY_LIPO) {
      g_model.battType = BATTERY_CUSTOM;
      g_model.battFull = 0;
      g_model.battLow = g_model.battCritical = low - 350;
    }
    if (signal != 70 && !g_model.signalLow && !g_model.signalCritical) {
      g_model.signalLow = signal - 70;
      g_model.signalCritical = max(signal - 20, 0) - 50;
    }
    o[0].value.signedValue = 0;
    o[1].value.signedValue = 350;
    o[2].value.signedValue = 70;
    storageDirty(EE_MODEL);
#endif
  }

  void build()
  {
    clear();
    lv_obj_clean(lvobj);
    picture = nullptr;
    noPicture = modelName = state = radio = clock = nullptr;
    picName.clear();
    light = isLightTheme();
    builtW = width();
    builtH = height();
    ready = builtW >= MIN_W && builtH >= MIN_H;

    if (!ready) {
      auto l = text(lvobj, PAD_SMALL, PAD_SMALL, builtW - PAD_SMALL * 2,
                    FONT_XS_INDEX, COLOR_THEME_DISABLED_INDEX);
      lv_label_set_long_mode(l, LV_LABEL_LONG_WRAP);
      lv_label_set_text(l, "Glance needs a full screen layout without sliders and trims");
      return;
    }

    // App mode has no top bar: show the model, link state and time here
    coord_t top = PAD_SMALL;
    if (builtH >= LCD_H - PAD_LARGE) {
      top = EdgeTxStyles::MENU_HEADER_HEIGHT + PAD_SMALL;
      coord_t y = (EdgeTxStyles::MENU_HEADER_HEIGHT - EdgeTxStyles::STD_FONT_HEIGHT) / 2;
      modelName = text(lvobj, size(84, 48, 48), y, size(230, 150, 150), FONT_BOLD_INDEX, COLOR_THEME_PRIMARY1_INDEX);
      state = text(lvobj, builtW / 2 - size(80, 45, 45), y, size(160, 110, 110), FONT_STD_INDEX,
                   COLOR_THEME_DISABLED_INDEX, LV_TEXT_ALIGN_CENTER);
      constexpr coord_t CLOCK_W = size(70, 46, 46);
      clock = text(lvobj, builtW - MARGIN - CLOCK_W, y, CLOCK_W, FONT_STD_INDEX,
                   COLOR_THEME_PRIMARY1_INDEX, LV_TEXT_ALIGN_RIGHT);
      radio = text(lvobj, builtW - MARGIN - CLOCK_W - size(100, 62, 62), y, size(80, 50, 50), FONT_STD_INDEX,
                   COLOR_THEME_PRIMARY1_INDEX, LV_TEXT_ALIGN_RIGHT);
    }

    coord_t w = (builtW - MARGIN * 2 - GAP) / 2;
    coord_t h = builtH - top - SMALL_H - GAP - MARGIN;
    barW = w - INNER * 2;

    if (getPersistentData()->options[3].value.boolValue) {
      coord_t hh = (h - GAP) / 2;
      gauge(batt, MARGIN, top, w, hh, "Battery");
      gauge(link, MARGIN, top + hh + GAP, w, hh, "Signal");
      auto c = card(MARGIN + w + GAP, top, w, h, nullptr);
      coord_t iy = INNER;
      if (!modelName) {
        modelName = text(c, INNER, TITLE_Y, w - INNER * 2, FONT_BOLD_INDEX, COLOR_THEME_PRIMARY1_INDEX);
        iy = PICTURE_Y;
      }
      noPicture = text(c, INNER, (h - EdgeTxStyles::STD_FONT_HEIGHT) / 2, w - INNER * 2, FONT_STD_INDEX,
                       COLOR_THEME_DISABLED_INDEX, LV_TEXT_ALIGN_CENTER);
      picture = new StaticBitmap(this, {(coord_t)(MARGIN + w + GAP + INNER), (coord_t)(top + iy),
                                        (coord_t)(w - INNER * 2), (coord_t)(h - iy - INNER)});
      picture->hide();
    } else {
      gauge(batt, MARGIN, top, w, h, "Battery");
      gauge(link, MARGIN + w + GAP, top, w, h, "Signal");
    }

    coord_t y = top + h + GAP;
    timeVal = small(0, y, "Time");
    usedVal = small(1, y, "Used mAh");
    ampVal = small(2, y, "Current A");
    satsVal = small(3, y, "Satellites");

    radioLevel = -1;
    if (picture) loadPicture(true);
    refresh();
  }

  static void setText(lv_obj_t* l, const char* s, lv_state_t st = 0)
  {
    if (!l) return;
    if (strcmp(lv_label_get_text(l), s)) lv_label_set_text(l, s);
    setState(l, st);
  }

  static void setState(lv_obj_t* o, lv_state_t st)
  {
    lv_state_t cur = lv_obj_get_state(o) & (ETX_STATE_ALERT | ETX_STATE_DIM | ETX_STATE_LOW);
    if (cur == st) return;
    lv_obj_clear_state(o, ETX_STATE_ALERT | ETX_STATE_DIM | ETX_STATE_LOW);
    if (st) lv_obj_add_state(o, st);
  }

  static lv_state_t levelState(Level level)
  {
    return level == LEVEL_CRITICAL ? ETX_STATE_ALERT : level == LEVEL_LOW ? ETX_STATE_LOW : 0;
  }

  void setBar(Gauge& g, int percent, Level level)
  {
    percent = limit<int>(0, percent, 100);
    if (percent == 0)
      lv_obj_add_flag(g.fill, LV_OBJ_FLAG_HIDDEN);
    else
      lv_obj_clear_flag(g.fill, LV_OBJ_FLAG_HIDDEN);
    coord_t w = BAR_H + (barW - BAR_H) * percent / 100;
    if (lv_obj_get_width(g.fill) != w) lv_obj_set_width(g.fill, w);
    setState(g.fill, levelState(level));
  }

  void loadPicture(bool force)
  {
    char name[LEN_BITMAP_NAME + 1];
    strAppend(name, g_model.header.bitmap, LEN_BITMAP_NAME);
    if (!force && picName == name) return;
    picName = name;

    picture->clearSource();
    if (name[0]) {
      // Large pictures first ("-l" is for the White theme), then /IMAGES
      std::string base(name);
      auto dot = base.rfind('.');
      std::string large = "/WIDGETS/Glance/img/";
      std::string files[] = {
          (light && dot != std::string::npos)
              ? large + base.substr(0, dot) + "-l" + base.substr(dot) : "",
          large + base, std::string(BITMAPS_PATH PATH_SEPARATOR) + base};
      for (auto& f : files) {
        if (f.empty() || !isFileAvailable(f.c_str())) continue;
        picture->setSource(f.c_str());
        if (picture->hasImage()) break;
      }
    }
    picture->show(picture->hasImage());
    lv_label_set_text(noPicture, picture->hasImage() ? "" : STR_NO_PICTURE);
  }

  void refresh()
  {
    char s[48];
    int v = 0;

    int lq = 0;
    bool live = telemetryValue("RQly", 0, lq) && lq > 0;
    // The link can be up before the model has an RQly sensor
    bool linked = live || TELEMETRY_STREAMING();
    if (linked) seen = true;
    const char* status = linked ? "Connected" : seen ? "Signal lost" : "No signal";
    lv_state_t statusColor = (!linked && seen) ? ETX_STATE_ALERT : 0;

    if (picture) loadPicture(false);
    if (modelName) {
      strAppend(s, g_model.header.name, LEN_MODEL_NAME);
      setText(modelName, s);
    }
    if (state)
      setText(state, status, statusColor);
    if (radio) {
      struct gtm t;
      gettime(&t);
      snprintf(s, sizeof(s), "%02d:%02d", t.tm_hour, t.tm_min);
      setText(clock, s);
      snprintf(s, sizeof(s), "%d.%dV", g_vbat100mV / 10, g_vbat100mV % 10);
      setText(radio, s);
      Level level = radioBatteryLevel();
      if (level != radioLevel) {
        radioLevel = level;
        lv_obj_set_style_text_color(radio, levelColor(level, true), LV_PART_MAIN);
      }
    }

    int sec = timersStates[0].val;
    snprintf(s, sizeof(s), "%s%d:%02d", sec < 0 ? "-" : "", abs(sec) / 60, abs(sec) % 60);
    setText(timeVal, s, sec < 0 ? ETX_STATE_ALERT : 0);

    CraftBattery b = craftBattery();
    if (b.valid) {
      lv_state_t st = levelState(b.level);
      snprintf(s, sizeof(s), "%d.%dV", b.volts / 100, b.volts % 100 / 10);
      setText(batt.value, s, b.level == LEVEL_CRITICAL ? ETX_STATE_ALERT : 0);
      setText(batt.note, b.level == LEVEL_CRITICAL ? "Very low" : b.level == LEVEL_LOW ? "Low" : "", st);
      snprintf(s, sizeof(s), "%dS   %d.%02dV per cell", b.cells, b.cell / 100, b.cell % 100);
      setText(batt.sub, s);
    } else {
      setText(batt.value, "--", ETX_STATE_DIM);
      setText(batt.note, "");
      setText(batt.sub, "");
    }
    setBar(batt, b.percent, b.level);

    Level level = live ? signalLevel(lq) : LEVEL_OK;
    if (live) {
      snprintf(s, sizeof(s), "%d%%", lq);
      setText(link.value, s, level == LEVEL_CRITICAL ? ETX_STATE_ALERT : 0);
      setText(link.note, level == LEVEL_CRITICAL ? "Very weak" : level == LEVEL_LOW ? "Weak" : state ? "" : status,
              levelState(level));
      int rssi = 0, power = 0;
      telemetryValue("1RSS", 0, rssi);
      telemetryValue("TPWR", 0, power);
      snprintf(s, sizeof(s), "%d dBm   %d mW", rssi, power);
      setText(link.sub, s);
    } else {
      setText(link.value, "--", ETX_STATE_DIM);
      setText(link.note, state ? "" : status, statusColor);
      setText(link.sub, "");
    }
    setBar(link, live ? lq : 0, level);

    showNumber(usedVal, live && telemetryValue("Capa", 0, v), v, 0);
    showNumber(ampVal, live && telemetryValue("Curr", 1, v), v, 1);
    showNumber(satsVal, live && telemetryValue("Sats", 0, v), v, 0);
  }

  static void showNumber(lv_obj_t* l, bool ok, int v, int prec)
  {
    char s[16] = "--";
    if (ok) {
      if (prec)
        snprintf(s, sizeof(s), "%s%d.%d", v < 0 ? "-" : "", abs(v) / 10, abs(v) % 10);
      else
        snprintf(s, sizeof(s), "%d", v);
    }
    setText(l, s, ok ? 0 : ETX_STATE_DIM);
  }
};

const WidgetOption GlanceWidget::options[] = {
    // Cells, low cell and low signal until 0.6.1: see moveLimits()
    {"", WidgetOption::Integer, {0}, {0}, {8}},
    {"", WidgetOption::Integer, {350}, {300}, {400}},
    {"", WidgetOption::Integer, {70}, {10}, {100}},
    {"Picture", WidgetOption::Bool, true},
    {nullptr, WidgetOption::Bool}};

BaseWidgetFactory<GlanceWidget> glanceWidget("Glance", GlanceWidget::options);
