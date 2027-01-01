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
#include "page.h"

class NumberEdit;
class Segments;

// Battery type and the limits for the colors and voice alerts
class ModelBatteryPage : public SubPage
{
 public:
  ModelBatteryPage();

 protected:
  enum { FULL, LOW, CRITICAL };

  Segments* type = nullptr;
  Segments* radioType = nullptr;
  NumberEdit* limits[3] = {};
  NumberEdit* signal[2] = {};
  NumberEdit* radioLow = nullptr;
  lv_obj_t* zones[3] = {};
  coord_t zoneWidth = 0;

  void line(const char* title, coord_t x, std::function<void(Window*, coord_t, coord_t)> create);
  void setLimit(int which, int value);
  void refresh();
};
