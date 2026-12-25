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

#include "view_statistics.h"
#include "os/task.h"

#include "edgetx.h"
#include "tasks.h"
#include "tasks/mixer_task.h"
#include "mixer_scheduler.h"
#include "lua/lua_states.h"
#include "quick_menu.h"

#if LANDSCAPE
static const lv_coord_t dbg_4col_dsc[] = {LV_GRID_FR(2), LV_GRID_FR(3),
                                          LV_GRID_FR(3), LV_GRID_FR(3),
                                          LV_GRID_TEMPLATE_LAST};
#else
static const lv_coord_t dbg_2col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1),
                                          LV_GRID_TEMPLATE_LAST};
static const lv_coord_t dbg_3col_dsc[] = {LV_GRID_FR(1), LV_GRID_FR(1),
                                          LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
#endif

static const lv_coord_t row_dsc[] = {LV_GRID_CONTENT, LV_GRID_TEMPLATE_LAST};

static LAYOUT_ORIENTATION(DBG_COL_CNT, 4, 3)
static LAYOUT_ORIENTATION(DBG_B_WIDTH, (LCD_W - 20) * 3 / 11, (LCD_W - 20) / 2)
static LAYOUT_VAL_SCALED(DBG_B_HEIGHT, 20)
static constexpr coord_t CV_MAX = 32;  // Highest value in the throttle trace
static constexpr coord_t RST_BTN_H = EdgeTxStyles::UI_ELEMENT_HEIGHT;

template <class T>
class DebugInfoNumber : public Window
{
 public:
  DebugInfoNumber(Window* parent, const rect_t& rect,
                  std::function<T()> numberHandler,
                  const char* prefix = nullptr) :
      Window(parent, rect)
  {
    coord_t prefixSize = 0;
    if (prefix != nullptr) {
      prefixSize = getTextWidth(prefix, 0, FONT(XS));
      new StaticText(this, {0, 1, prefixSize, rect.h}, prefix, COLOR_THEME_PRIMARY1_INDEX, FONT(XS));
    }
    new DynamicNumber<uint32_t>(this,
                                {prefixSize, 0, rect.w - prefixSize, rect.h},
                                numberHandler);
  }
};

class ThrottleCurveWindow : public Window
{
 public:
  ThrottleCurveWindow(Window* parent, const rect_t& rect) : Window(parent, rect)
  {
    setWindowFlag(NO_FOCUS);

    axis[0] = {0, (lv_coord_t)(height() - 1)};
    axis[1] = {(lv_coord_t)width(), (lv_coord_t)(height() - 1)};
    auto axisLine = lv_line_create(lvobj);
    etx_obj_add_style(axisLine, styles->div_line, LV_PART_MAIN);
    lv_line_set_points(axisLine, axis, 2);

    line = lv_line_create(lvobj);
    etx_obj_add_style(line, styles->graph_line, LV_PART_MAIN);
  }

  void checkEvents() override
  {
    Window::checkEvents();
    // Copy current value as mixer may update it
    uint16_t traceWr = s_traceWr;
    if (previousTraceWr != traceWr) {
      previousTraceWr = traceWr;

      // The newest values that fit, oldest first
      int size = min<int>(min<int>(traceWr, MAXTRACE), width());
      for (int x = 0; x < size; x += 1) {
        uint8_t val = s_traceBuf[(traceWr - size + x) % MAXTRACE];
        graph[x] = {(lv_coord_t)x, (lv_coord_t)((height() - PAD_THREE) * (CV_MAX - min<int>(val, CV_MAX)) / CV_MAX)};
      }
      lv_line_set_points(line, graph, size);
    }
  }

 protected:
  unsigned previousTraceWr = 0;
  lv_point_t graph[MAXTRACE];
  lv_point_t axis[2];
  lv_obj_t* line = nullptr;
};

// Everything fits on the screen at 480x272 too
static constexpr bool LOW_SCREEN = LANDSCAPE && LCD_H < 300;
static constexpr coord_t STAT_CARD_H = LOW_SCREEN ? 44 : LAYOUT_SCALE(48);
static constexpr coord_t STAT_PAD = LOW_SCREEN ? PAD_TINY : PAD_SMALL;

static Window* statCard(Window* parent, const rect_t& rect, const char* title,
                        std::function<std::string()> value = nullptr)
{
  auto card = new Window(parent, rect);
  card->setWindowFlag(NO_FOCUS);
  etx_solid_bg(card->getLvObj(), COLOR_THEME_PRIMARY2_INDEX);
  lv_obj_set_style_radius(card->getLvObj(), PAD_LARGE, LV_PART_MAIN);

  coord_t w = rect.w - PAD_LARGE * 2;
  new StaticText(card, {PAD_LARGE, STAT_PAD, w, LV_SIZE_CONTENT}, title,
                 COLOR_THEME_DISABLED_INDEX, FONT(XS));
  if (value)
    new DynamicText(card, {PAD_LARGE, (coord_t)(rect.h - EdgeTxStyles::STD_FONT_HEIGHT - STAT_PAD),
                           w, EdgeTxStyles::STD_FONT_HEIGHT},
                    value, COLOR_THEME_PRIMARY1_INDEX, FONT(BOLD));
  return card;
}

StatisticsViewPage::StatisticsViewPage(PageDef& pageDef) :
    PageGroupItem(pageDef)
{
}

void StatisticsViewPage::build(Window* window)
{
  window->padAll(PAD_ZERO);

  constexpr coord_t GAP = PAD_MEDIUM;
  constexpr coord_t FULL_W = LCD_W - PAD_MEDIUM * 2;
  coord_t y = 0;

  // Session, battery and throttle times
  constexpr int COLS = LANDSCAPE ? 4 : 2;
  coord_t w = (FULL_W - GAP * (COLS - 1)) / COLS;
  auto cell = [&](int i, const char* title, std::function<std::string()> value) {
    statCard(window, {(coord_t)(PAD_MEDIUM + (i % COLS) * (w + GAP)),
                      (coord_t)(y + (i / COLS) * (STAT_CARD_H + GAP)), w, STAT_CARD_H},
             title, std::move(value));
  };
  cell(0, STR_SESSION, [] { return getTimerString(sessionTimer); });
  cell(1, STR_BATT_LABEL,
       [] { return getTimerString(g_eeGeneral.globalTimer + sessionTimer); });
  cell(2, STR_THROTTLE_LABEL, [] { return getTimerString(s_timeCumThr); });
  cell(3, STR_THROTTLE_PERCENT_LABEL,
       [] { return getTimerString(s_timeCum16ThrP / 16); });
  y += (4 / COLS) * (STAT_CARD_H + GAP);

  // Timers
  w = (FULL_W - GAP * (TIMERS - 1)) / TIMERS;
  for (int i = 0; i < TIMERS; i += 1) {
    std::string title = std::string(STR_TIMER_LABEL) + " " + std::to_string(i + 1);
    statCard(window, {(coord_t)(PAD_MEDIUM + i * (w + GAP)), y, w, STAT_CARD_H},
             title.c_str(), [=] { return getTimerString(timersStates[i].val); });
  }
  y += STAT_CARD_H + GAP;

  // Throttle curve
  constexpr coord_t BTN_H = EdgeTxStyles::UI_ELEMENT_HEIGHT;
  constexpr coord_t TITLE_H = EdgeTxStyles::STD_FONT_HEIGHT;
  coord_t h = max<coord_t>(window->height() - y - GAP * 2 - BTN_H, LOW_SCREEN ? 56 : LAYOUT_SCALE(80));
  auto card = statCard(window, {PAD_MEDIUM, y, FULL_W, h}, STR_THROTTLE_LABEL);
  new ThrottleCurveWindow(card, {PAD_LARGE, TITLE_H + PAD_SMALL, FULL_W - PAD_LARGE * 2,
                                 (coord_t)(h - TITLE_H - PAD_SMALL - PAD_LARGE)});
  y += h + GAP;

  // Reset
  new TextButton(window, rect_t{PAD_MEDIUM, y, FULL_W, BTN_H}, STR_RESET,
                 [=]() -> uint8_t {
                   g_eeGeneral.globalTimer = 0;
                   storageDirty(EE_GENERAL);
                   sessionTimer = 0;
                   s_timeCumThr = 0;
                   s_timeCum16ThrP = 0;
                   s_traceWr = 0;
                   return 0;
                 });
}

DebugViewPage::DebugViewPage(PageDef& pageDef) :
    PageGroupItem(pageDef)
{
}

void DebugViewPage::build(Window* window)
{
  window->setFlexLayout(LV_FLEX_FLOW_COLUMN, PAD_ZERO);

#if LANDSCAPE
  FlexGridLayout grid(dbg_4col_dsc, row_dsc, PAD_ZERO);
  FlexGridLayout grid2(dbg_4col_dsc, row_dsc, PAD_ZERO);
#else
  FlexGridLayout grid(dbg_2col_dsc, row_dsc, PAD_ZERO);
  FlexGridLayout grid2(dbg_3col_dsc, row_dsc, PAD_ZERO);
#endif

  auto line = window->newLine(grid);
  line->padAll(PAD_TINY);

  // Mixer data
  static std::string pad_STR_MS = " " + std::string(STR_MS);
  static std::string pad_STR_PERIOD = std::string(STR_PERIOD) + ": ";
  new StaticText(line, rect_t{}, STR_TMIXMAXMS);
  new DynamicNumber<uint16_t>(
      line, rect_t{}, [] { return DURATION_MS_PREC2(maxMixerDuration); },
      COLOR_THEME_PRIMARY1_INDEX, PREC2, nullptr, pad_STR_MS.c_str());

  new DynamicNumber<uint16_t>(
          line, rect_t{}, [] { return getMixerSchedulerPeriod() / 1000; },
          COLOR_THEME_PRIMARY1_INDEX, 0, pad_STR_PERIOD.c_str(), pad_STR_MS.c_str());

  line = window->newLine(grid);
  line->padAll(PAD_TINY);

  // Free mem
  static std::string pad_STR_BYTES = " " + std::string(STR_BYTES);
  new StaticText(line, rect_t{}, STR_FREE_MEM_LABEL);
  new DynamicNumber<int32_t>(
      line, rect_t{}, [] { return availableMemory(); }, COLOR_THEME_PRIMARY1_INDEX, 0,
      nullptr, pad_STR_BYTES.c_str());

#if defined(LUA)
  line = window->newLine(grid);
  line->padAll(PAD_TINY);

  // LUA timing data
  new StaticText(line, rect_t{}, STR_LUA_SCRIPTS_LABEL);
#if PORTRAIT
  line = window->newLine(grid);
  line->padAll(PAD_ZERO);
  line->padLeft(PAD_LARGE);
#endif
  new DebugInfoNumber<uint16_t>(
      line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
      [] { return 10 * maxLuaDuration; }, STR_DURATION_MS);
  new DebugInfoNumber<uint16_t>(
      line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
      [] { return 10 * maxLuaInterval; }, STR_INTERVAL_MS);

  line = window->newLine(grid);
  line->padAll(PAD_ZERO);
#if PORTRAIT
  line->padLeft(PAD_LARGE);
#else
  grid.nextCell();
#endif

  // lUA memory data
  new DebugInfoNumber<uint32_t>(
      line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
      [] { return luaGetMemUsed(lsScripts); }, STR_MEM_USED_SCRIPT);
  new DebugInfoNumber<uint32_t>(
      line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
      [] { return luaGetMemUsed(lsWidgets); }, STR_MEM_USED_WIDGET);

#if PORTRAIT
  line = window->newLine(grid);
  line->padAll(PAD_ZERO);
  line->padLeft(PAD_LARGE);
#endif

  new DebugInfoNumber<uint32_t>(
      line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
      [] { return luaExtraMemoryUsage; }, STR_MEM_USED_EXTRA);
#endif

  line = window->newLine(grid);
  line->padAll(PAD_TINY);

  // Stacks data
  new StaticText(line, rect_t{}, STR_FREE_STACK);
#if PORTRAIT
  line = window->newLine(grid2);
  line->padAll(PAD_ZERO);
  line->padLeft(PAD_LARGE);
#endif
  new DebugInfoNumber<uint32_t>(
      line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
      [] { return task_get_stack_usage(&menusTaskId); }, STR_STACK_MENU);
  new DebugInfoNumber<uint32_t>(
      line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
      [] { return task_get_stack_usage(&mixerTaskId); }, STR_STACK_MIX);
#if defined(AUDIO)
  new DebugInfoNumber<uint32_t>(
      line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
      [] { return task_get_stack_usage(&audioTaskId); }, STR_STACK_AUDIO);
#endif

#if defined(DEBUG_LATENCY)
  line = window->newLine(grid2);
  line->padAll(PAD_TINY);

  new StaticText(line, rect_t{}, STR_HEARTBEAT_LABEL);
  if (heartbeatCapture.valid)
    new DebugInfoNumber<uint16_t>(
        line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
        [] { return heartbeatCapture.count; }, COLOR_THEME_PRIMARY1);
  else
    new StaticText(window, grid.getFieldSlot(), "---");
#endif

#if defined(INTERNAL_GPS)
  if (serialGetModePort(UART_MODE_GPS) >= 0) {
    line = window->newLine(grid);
    line->padAll(PAD_TINY);

    new StaticText(line, rect_t{}, STR_INT_GPS_LABEL);
#if PORTRAIT
    line = window->newLine(grid2);
    line->padAll(PAD_ZERO);
    line->padLeft(PAD_LARGE);
#endif
    new DynamicText(
        line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
        [] {
          return std::string(gpsData.fix ? STR_GPS_FIX_YES : STR_GPS_FIX_NO);
        });
    new DebugInfoNumber<uint8_t>(
        line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
        [] { return gpsData.numSat; }, STR_GPS_SATS);
    new DebugInfoNumber<uint16_t>(
        line, rect_t{0, 0, DBG_B_WIDTH, DBG_B_HEIGHT},
        [] { return gpsData.hdop; }, STR_GPS_HDOP);
  }
#endif

  line = window->newLine(grid2);
  line->padAll(PAD_SMALL);

  // Reset
  auto btn = new TextButton(line, rect_t{0, 0, 0, RST_BTN_H}, STR_MENUTORESET,
                            [=]() -> uint8_t {
                              maxMixerDuration = 0;
#if defined(LUA)
                              maxLuaInterval = 0;
                              maxLuaDuration = 0;
#endif
                              return 0;
                            });

  lv_obj_set_grid_cell(btn->getLvObj(), LV_GRID_ALIGN_STRETCH, 0, DBG_COL_CNT,
                       LV_GRID_ALIGN_CENTER, 0, 1);
}
