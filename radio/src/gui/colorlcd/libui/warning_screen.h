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

// Added by KHARMA FPV, 2026-12-25: selectable alert screen design

#pragma once

#include <string>

#include "lvgl/lvgl.h"

#include "etx_lv_theme.h"

// Wide screens only: 480x272, 480x320 and 800x480
#if LANDSCAPE && LCD_W >= 480
  #define WARNING_SCREEN
#endif

class FullScreenDialog;

enum WarningStyle : uint8_t {
  WARNING_STYLE_A,  // hexagons and hazard stripes
  WARNING_STYLE_B,  // target ring
};

// Kept in its own small file, so the radio settings format does not change
WarningStyle loadWarningStyle();
void saveWarningStyle(WarningStyle style);

// Drawing helpers for FullScreenDialog
struct WarningLayout {
  lv_area_t message;
  lv_area_t button;
  bool centered;
};

WarningLayout warningLayout(WarningStyle style);
void drawWarningBackground(lv_draw_ctx_t* ctx, WarningStyle style, const char* title,
                           bool hasButton);
void drawWarningChips(lv_draw_ctx_t* ctx, WarningStyle style, const std::string& text);
lv_color_t warningRed();
