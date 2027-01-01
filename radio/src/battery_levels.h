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

#include <stdint.h>

// One set of limits for the battery and the signal. The colors on the screen
// and the voice alerts use the same values.

enum Level : uint8_t {
  LEVEL_OK,
  LEVEL_LOW,
  LEVEL_CRITICAL,
};

enum BatteryType : uint8_t {
  BATTERY_LIPO,
  BATTERY_LIHV,
  BATTERY_LIION,
  BATTERY_CUSTOM,
};

// Per cell, in 0.01V
struct BatteryLimits {
  int full;
  int low;
  int critical;
};

struct CraftBattery {
  bool valid;
  int volts;    // 0.01V
  int cells;
  int cell;     // 0.01V
  int percent;  // for the level bar
  Level level;
};

BatteryLimits batteryTypeLimits(uint8_t type);
BatteryLimits batteryLimits();
CraftBattery craftBattery();

int signalLow();
int signalCritical();
Level signalLevel(int value);

Level radioBatteryLevel();

// Sensor value of the model, scaled to the requested number of decimals
bool telemetryValue(const char* label, uint8_t prec, int& value);

// Called once per second while the alarms are checked
void checkBatteryAlert();
