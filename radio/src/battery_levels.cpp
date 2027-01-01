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

#include "battery_levels.h"

#include <string.h>

#include "edgetx.h"
#include "translations/tts/tts.h"

BatteryLimits batteryTypeLimits(uint8_t type)
{
  switch (type) {
    case BATTERY_LIHV:
      return {435, 350, 330};
    case BATTERY_LIION:
      return {420, 320, 300};
    default:
      return {420, 350, 330};
  }
}

BatteryLimits batteryLimits()
{
#if defined(BATTERY_LEVELS)
  if (g_model.battType == BATTERY_CUSTOM)
    return {420 + g_model.battFull, 350 + g_model.battLow, 330 + g_model.battCritical};
  return batteryTypeLimits(g_model.battType);
#else
  return batteryTypeLimits(BATTERY_LIPO);
#endif
}

static int findSensor(const char* label)
{
  for (int i = 0; i < MAX_TELEMETRY_SENSORS; i += 1)
    if (g_model.telemetrySensors[i].isAvailable() &&
        strncmp(g_model.telemetrySensors[i].label, label, TELEM_LABEL_LEN) == 0)
      return i;
  return -1;
}

bool telemetryValue(const char* label, uint8_t prec, int& value)
{
  int i = findSensor(label);
  if (i < 0) return false;
  TelemetryItem& item = telemetryItems[i];
  if (!item.isAvailable() || item.isOld()) return false;
  value = item.value;
  int p = g_model.telemetrySensors[i].prec;
  for (; p < prec; p += 1) value *= 10;
  for (; p > prec; p -= 1) value = divRoundClosest(value, 10);
  return true;
}

CraftBattery craftBattery()
{
  // Cells found when the battery was connected. Kept when the link is lost for a
  // moment: a half empty 4S would be found as a full 3S when it comes back.
  static uint8_t found = 0;
  static tmr10ms_t lastSeen = 0;
  constexpr tmr10ms_t KEEP = 3000;  // 30 seconds

  tmr10ms_t now = get_tmr10ms();

  int lq = 0, v = 0;
  if (!telemetryValue("RQly", 0, lq) || lq <= 0) {
    if ((tmr10ms_t)(now - lastSeen) > KEEP) found = 0;
    return {};
  }
  if (!telemetryValue("RxBt", 2, v) || v <= 200) return {};
  lastSeen = now;

  int cells = 0;
#if defined(BATTERY_LEVELS)
  cells = g_model.battCells;
#endif
  if (cells == 0) {
    // A local copy: this runs in the menus and in the telemetry task
    cells = found;
    if (cells == 0 || v / cells > 440 || v / cells < 250)
      cells = limit<int>(1, (v + 435) / 436, 15);
    found = cells;
  }

  BatteryLimits lim = batteryLimits();
  int cell = v / cells;
  int empty = lim.critical - 10;
  int percent = (cell - empty) * 100 / max(1, lim.full - empty);
  Level level = cell <= lim.critical ? LEVEL_CRITICAL
                : cell <= lim.low    ? LEVEL_LOW
                                     : LEVEL_OK;
  return {true, v, cells, cell, limit<int>(1, percent, 100), level};
}

// The limits are for the link quality in %. Other receivers send a RSSI in dB,
// which has its own alarm values in the telemetry settings.
static bool hasLinkQuality() { return findSensor("RQly") >= 0; }

int signalLow()
{
#if defined(BATTERY_LEVELS)
  if (hasLinkQuality()) return 70 + g_model.signalLow;
#endif
  return g_model.rfAlarms.warning;
}

int signalCritical()
{
#if defined(BATTERY_LEVELS)
  if (hasLinkQuality()) return 50 + g_model.signalCritical;
#endif
  return g_model.rfAlarms.critical;
}

Level signalLevel(int value)
{
  return value <= signalCritical() ? LEVEL_CRITICAL
         : value <= signalLow()    ? LEVEL_LOW
                                   : LEVEL_OK;
}

Level radioBatteryLevel()
{
  // Red is the "Battery low" alarm of the radio, yellow starts 0.3V above it
  if (IS_TXBATT_WARNING()) return LEVEL_CRITICAL;
  return g_vbat100mV <= g_eeGeneral.vBatWarn + 3 ? LEVEL_LOW : LEVEL_OK;
}

void checkBatteryAlert()
{
#if defined(BATTERY_LEVELS)
  static Level last = LEVEL_OK;
  static tmr10ms_t since = 0;
  static tmr10ms_t next = 0;
  static Level told = LEVEL_OK;

  if (!g_model.battAlert) return;

  tmr10ms_t now = get_tmr10ms();
  CraftBattery batt = craftBattery();
  Level level = batt.valid ? batt.level : LEVEL_OK;

  if (level != last) {
    // A short drop under full throttle is not an alert: wait 3 seconds
    if (last == LEVEL_OK) {
      since = now;
      told = LEVEL_OK;
    }
    if (level > told) next = now;
    last = level;
  }
  if (level == LEVEL_OK || (int32_t)(now - since) < 300 || (int32_t)(now - next) < 0)
    return;

  told = max(told, level);
  if (level == LEVEL_CRITICAL) {
    audioEvent(AU_WARNING3);
    next = now + 1000;
  } else {
    audioEvent(AU_WARNING1);
    next = now + 3000;
  }
  playNumber(divRoundClosest(batt.volts, 10), UNIT_VOLTS, PREC1, 0);
#endif
}
