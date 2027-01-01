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

#include "battery_levels.h"
#include "etx_lv_theme.h"

// The White theme is active (green part of RGB565)
inline bool isLightTheme()
{
  return ((lcdColorTable[COLOR_THEME_PRIMARY2_INDEX] >> 5) & 0x3F) >= 32;
}

// Green, yellow and red. Text on the White theme is darker, so it can be read.
inline lv_color_t levelColor(Level level, bool text = false)
{
  bool dark = text && isLightTheme();
  switch (level) {
    case LEVEL_CRITICAL:
      return dark ? lv_color_make(0xC6, 0x28, 0x28) : lv_color_make(0xF4, 0x43, 0x36);
    case LEVEL_LOW:
      return dark ? lv_color_make(0x9A, 0x67, 0x00) : lv_color_make(0xFF, 0xC1, 0x07);
    default:
      return dark ? lv_color_make(0x2E, 0x7D, 0x32) : lv_color_make(0x4C, 0xAF, 0x50);
  }
}
