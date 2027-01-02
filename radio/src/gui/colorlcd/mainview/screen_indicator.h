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

#pragma once

#include "etx_lv_theme.h"
#include "dataconstants.h"
#include "edgetx_types.h"

enum IndicatorStyle : uint8_t {
  INDICATOR_NUMBER,
  INDICATOR_DOTS,
  INDICATOR_OFF,
};

// Kept in their own small file, like the warning screen
IndicatorStyle loadIndicatorStyle();
void saveIndicatorStyle(IndicatorStyle style);

// How long it shows, in seconds. Also for the hint in full screen.
constexpr int INDICATOR_TIME_MIN = 1;
constexpr int INDICATOR_TIME_MAX = 5;
int loadIndicatorTime();
void saveIndicatorTime(int seconds);

// Go around from the last screen to the first one, or stop there
enum EndlessScreens : uint8_t {
  ENDLESS_SWIPE = 1,
  ENDLESS_PAGE = 2,  // PAGE buttons
};
bool isEndless(EndlessScreens what);
void setEndless(EndlessScreens what, bool on);

// "2 / 4" or dots below the top bar, for a moment after the screen changes
class ScreenIndicator
{
 public:
  void create(lv_obj_t* parent);
  void show(unsigned view, unsigned count);
  // How to leave the full screen, at the bottom for a moment
  void showExitHint();
  void hide();
  void check();

 protected:
  void open(lv_align_t align, coord_t y);

  lv_obj_t* pill = nullptr;
  lv_obj_t* label = nullptr;
  lv_obj_t* dots[MAX_CUSTOM_SCREENS] = {};
  tmr10ms_t hideTime = 0;
  bool visible = false;
};
