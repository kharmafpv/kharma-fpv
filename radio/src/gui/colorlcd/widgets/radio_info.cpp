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

#include "hal/usb_driver.h"
#include "edgetx.h"
#include "theme_manager.h"
#include "widget.h"
#include "layout.h"
#include "level_color.h"

class TopBarWidget : public Widget
{
 public:
  TopBarWidget(const WidgetFactory* factory, Window* parent, const rect_t& rect,
               int screenNum, int zoneNum) :
      Widget(factory, parent, rect, screenNum, zoneNum)
  {
  }
};

// Radio status in one row, right aligned next to the date and time
class RadioInfoWidget : public TopBarWidget
{
 public:
  RadioInfoWidget(const WidgetFactory* factory, Window* parent, const rect_t& rect,
                  int screenNum, int zoneNum) :
      TopBarWidget(factory, parent, rect, screenNum, zoneNum)
  {
    logsIcon = new StaticIcon(this, 0, 0, ICON_DOT, COLOR_THEME_WARNING_INDEX);
    usbIcon = new StaticIcon(this, 0, 0, ICON_TOPMENU_USB,
                             COLOR_THEME_PRIMARY1_INDEX);

#if defined(AUDIO)
    for (int i = 0; i < 5; i += 1) {
      audioVol[i] = new StaticIcon(this, 0, 0,
                                   (EdgeTxIcon)(ICON_TOPMENU_VOLUME_0 + i),
                                   COLOR_THEME_PRIMARY1_INDEX);
      audioVol[i]->show(i == 0);
    }
#endif

#if defined(EXTERNAL_ANTENNA)
    extAntenna = new StaticIcon(this, 0, 0, ICON_TOPMENU_ANTENNA,
                                COLOR_THEME_PRIMARY1_INDEX);
#endif

    // GPS satellites, from telemetry
    gpsIcon = new StaticIcon(this, 0, 0, ICON_TOPMENU_GPS,
                             COLOR_THEME_PRIMARY3_INDEX);
    gpsSats = etx_label_create(lvobj);
    lv_label_set_long_mode(gpsSats, LV_LABEL_LONG_CLIP);
    lv_obj_set_size(gpsSats, W_SATS, EdgeTxStyles::STD_FONT_HEIGHT);
    etx_txt_color(gpsSats, COLOR_THEME_PRIMARY3_INDEX);
    etx_txt_color(gpsSats, COLOR_THEME_PRIMARY1_INDEX, LV_STATE_USER_1);
    lv_label_set_text(gpsSats, "-");

    // Signal strength
    for (int i = 0; i < RSSI_BARS; i += 1) {
      rssiBars[i] = lv_obj_create(lvobj);
      lv_obj_set_size(rssiBars[i], W_RSSI_BAR, H_ROW * (i + 2) / (RSSI_BARS + 1));
      lv_obj_set_style_radius(rssiBars[i], 2, LV_PART_MAIN);
      etx_solid_bg(rssiBars[i], COLOR_THEME_PRIMARY3_INDEX);
      for (int l = LEVEL_OK; l <= LEVEL_CRITICAL; l += 1)
        lv_obj_set_style_bg_color(rssiBars[i], levelColor(Level(l)), LV_STATE_USER_1 << l);
    }

    // Battery
#if defined(USB_CHARGER)
    batteryChargeIcon = new StaticIcon(this, 0, 0, ICON_TOPMENU_TXBATT_CHARGE,
                                       COLOR_THEME_PRIMARY1_INDEX);
#endif
    battery = lv_obj_create(lvobj);
    lv_obj_set_size(battery, W_BATT_FILL + BATT_EDGE * 2, H_BATT);
    etx_obj_add_style(battery, styles->border, LV_PART_MAIN);
    etx_border_color(battery, COLOR_THEME_PRIMARY1_INDEX);
    lv_obj_set_style_radius(battery, 6, LV_PART_MAIN);
    batteryTip = lv_obj_create(lvobj);
    lv_obj_set_size(batteryTip, W_BATT_TIP, H_BATT / 2 - 2);
    lv_obj_set_style_radius(batteryTip, 1, LV_PART_MAIN);
    etx_solid_bg(batteryTip, COLOR_THEME_PRIMARY1_INDEX);
    batteryFill = lv_obj_create(lvobj);
    lv_obj_set_size(batteryFill, 0, H_BATT - BATT_EDGE * 2);
    lv_obj_set_style_radius(batteryFill, 2, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(batteryFill, LV_OPA_COVER, LV_PART_MAIN);

    update();
    checkEvents();
  }

  void update() override
  {
    auto widgetData = getPersistentData();

    // get colors from options
    etx_bg_color_from_flags(batteryFill, widgetData->options[2].value.unsignedValue, LV_PART_MAIN);
    etx_bg_color_from_flags(batteryFill, widgetData->options[1].value.unsignedValue, LV_STATE_USER_1);
    etx_bg_color_from_flags(batteryFill, widgetData->options[0].value.unsignedValue, LV_STATE_USER_2);

    layout();
  }

  void checkEvents() override
  {
    TopBarWidget::checkEvents();

    uint8_t show = 0;

    if (usbPlugged()) show |= SHOW_USB;
    usbIcon->setColor((getSelectedUsbMode() == USB_UNSELECTED_MODE)
                          ? COLOR_THEME_PRIMARY3_INDEX
                          : COLOR_THEME_PRIMARY1_INDEX);

    if (!usbPlugged() && isFunctionActive(FUNCTION_LOGS)) show |= SHOW_LOGS;

#if defined(AUDIO)
    /* Audio volume */
    uint8_t vol = 4;
    if (requiredSpeakerVolume == 0 || g_eeGeneral.beepMode == e_mode_quiet)
      vol = 0;
    else if (requiredSpeakerVolume < 7)
      vol = 1;
    else if (requiredSpeakerVolume < 13)
      vol = 2;
    else if (requiredSpeakerVolume < 19)
      vol = 3;
    if (vol != lastVol) {
      audioVol[lastVol]->hide();
      audioVol[vol]->show();
      lastVol = vol;
    }
#endif

#if defined(USB_CHARGER)
    if (usbChargerLed()) show |= SHOW_CHARGE;
#endif

#if defined(EXTERNAL_ANTENNA)
    if (isExternalAntennaEnabled()) show |= SHOW_ANTENNA;
#endif

    // GPS satellites
    int sensor = findSatsSensor();
    int sats = -1;
    if (sensor >= 0) {
      show |= SHOW_GPS;
      TelemetryItem& item = telemetryItems[sensor];
      if (item.isAvailable() && !item.isOld()) sats = item.value;
    }
    if (sats != lastSats) {
      lastSats = sats;
      if (sats >= 0) {
        lv_label_set_text_fmt(gpsSats, "%d", sats);
        lv_obj_add_state(gpsSats, LV_STATE_USER_1);
      } else {
        lv_label_set_text(gpsSats, "-");
        lv_obj_clear_state(gpsSats, LV_STATE_USER_1);
      }
      gpsIcon->setColor(sats >= 0 ? COLOR_THEME_PRIMARY1_INDEX
                                  : COLOR_THEME_PRIMARY3_INDEX);
    }

    if (show != shown) {
      shown = show;
      layout();
    }

    logsIcon->show((show & SHOW_LOGS) && BLINK_ON_PHASE);

    // Battery level
    uint8_t bars = GET_TXBATT_BARS(W_BATT_FILL);
    Level level = radioBatteryLevel();
    if (bars != lastBatt || level != lastBattLevel) {
      lastBatt = bars;
      lastBattLevel = level;
      // Never empty, so the color can be seen
      lv_obj_set_width(batteryFill, max<coord_t>(bars, 4));
      lv_obj_clear_state(batteryFill, LV_STATE_USER_1 | LV_STATE_USER_2);
      if (level == LEVEL_CRITICAL)
        lv_obj_add_state(batteryFill, LV_STATE_USER_2);
      else if (level == LEVEL_LOW)
        lv_obj_add_state(batteryFill, LV_STATE_USER_1);
    }

    // RSSI
    const uint8_t rssiBarsValue[RSSI_BARS] = {30, 40, 50, 60, 80};
    uint8_t rssi = TELEMETRY_RSSI();
    Level signal = signalLevel(rssi);
    if (rssi != lastRSSI || signal != lastSignal) {
      lastRSSI = rssi;
      lastSignal = signal;
      for (int i = 0; i < RSSI_BARS; i += 1) {
        lv_obj_clear_state(rssiBars[i], LV_STATE_USER_1 | LV_STATE_USER_2 | LV_STATE_USER_3);
        // One bar is always on while there is a signal
        if (rssi >= rssiBarsValue[i] || (i == 0 && rssi > 0))
          lv_obj_add_state(rssiBars[i], LV_STATE_USER_1 << signal);
      }
    }
  }

  static const WidgetOption options[];

  static constexpr int RSSI_BARS = 5;
  static constexpr coord_t BATT_EDGE = 4;
  static LAYOUT_VAL_SCALED(H_ROW, 16)
  static LAYOUT_VAL_SCALED(H_BATT, 14)
  static LAYOUT_VAL_SCALED(W_BATT_FILL, 20)
  static LAYOUT_VAL_SCALED(W_BATT_TIP, 2)
  static LAYOUT_VAL_SCALED(W_RSSI_BAR, 3)
  static LAYOUT_VAL_SCALED(W_RSSI_STEP, 5)
  static LAYOUT_VAL_SCALED(W_SATS, 19)
  static constexpr coord_t GAP = LCD_W >= 800 ? 12 : 5;

 protected:
  enum {
    SHOW_USB = 1,
    SHOW_LOGS = 2,
    SHOW_CHARGE = 4,
    SHOW_ANTENNA = 8,
    SHOW_GPS = 16,
  };

  uint8_t shown = 0;
  uint8_t lastVol = 0;
  uint8_t lastBatt = 255;
  uint8_t lastRSSI = 0;
  Level lastBattLevel = LEVEL_OK;
  Level lastSignal = LEVEL_OK;
  int lastSats = -1;
  StaticIcon* logsIcon;
  StaticIcon* usbIcon;
#if defined(AUDIO)
  StaticIcon* audioVol[5];
#endif
#if defined(EXTERNAL_ANTENNA)
  StaticIcon* extAntenna;
#endif
  StaticIcon* gpsIcon;
  lv_obj_t* gpsSats = nullptr;
  lv_obj_t* rssiBars[RSSI_BARS] = {nullptr};
#if defined(USB_CHARGER)
  StaticIcon* batteryChargeIcon;
#endif
  lv_obj_t* battery = nullptr;
  lv_obj_t* batteryTip = nullptr;
  lv_obj_t* batteryFill = nullptr;

  static int findSatsSensor()
  {
    for (int i = 0; i < MAX_TELEMETRY_SENSORS; i += 1) {
      if (g_model.telemetrySensors[i].isAvailable() &&
          strncmp(g_model.telemetrySensors[i].label, "Sats", TELEM_LABEL_LEN) == 0)
        return i;
    }
    return -1;
  }

  // Place an icon to the left of x. Returns the new left edge.
  coord_t placeIcon(StaticIcon* icon, bool visible, coord_t x)
  {
    // No half icons when there is not enough room
    if (x < icon->width()) visible = false;
    icon->show(visible);
    if (!visible) return x;
    x -= icon->width();
    icon->setPos(x, (height() - icon->height()) / 2);
    return x - GAP;
  }

  // Place everything in one row, from right to left
  void layout()
  {
    coord_t x = width() - W_BATT_TIP;
    coord_t y = (height() - H_BATT) / 2;

    lv_obj_set_pos(batteryTip, x, y + (H_BATT - (H_BATT / 2 - 2)) / 2);
    x -= W_BATT_FILL + BATT_EDGE * 2 + 1;
    lv_obj_set_pos(battery, x, y);
    lv_obj_set_pos(batteryFill, x + BATT_EDGE, y + BATT_EDGE);
    x -= GAP;
#if defined(USB_CHARGER)
    x = placeIcon(batteryChargeIcon, shown & SHOW_CHARGE, x + GAP - PAD_TINY);
    if (!(shown & SHOW_CHARGE)) x -= GAP - PAD_TINY;
#endif

    x -= W_RSSI_STEP * (RSSI_BARS - 1) + W_RSSI_BAR;
    for (int i = 0; i < RSSI_BARS; i += 1) {
      coord_t h = H_ROW * (i + 2) / (RSSI_BARS + 1);
      lv_obj_set_pos(rssiBars[i], x + i * W_RSSI_STEP, (height() + H_ROW) / 2 - h);
    }
    x -= GAP;
#if defined(EXTERNAL_ANTENNA)
    x = placeIcon(extAntenna, shown & SHOW_ANTENNA, x);
#endif

    if (shown & SHOW_GPS) {
      x -= W_SATS;
      lv_obj_set_pos(gpsSats, x, (height() - EdgeTxStyles::STD_FONT_HEIGHT) / 2);
      lv_obj_clear_flag(gpsSats, LV_OBJ_FLAG_HIDDEN);
      x -= PAD_TINY;
    } else {
      lv_obj_add_flag(gpsSats, LV_OBJ_FLAG_HIDDEN);
    }
    x = placeIcon(gpsIcon, shown & SHOW_GPS, x);

#if defined(AUDIO)
    x -= audioVol[0]->width();
    for (int i = 0; i < 5; i += 1)
      audioVol[i]->setPos(x, (height() - audioVol[i]->height()) / 2);
    x -= GAP;
#endif

    x = placeIcon(usbIcon, shown & SHOW_USB, x);
    placeIcon(logsIcon, shown & SHOW_LOGS, x);
  }
};

const WidgetOption RadioInfoWidget::options[] = {
    {STR_LOW_BATT_COLOR, WidgetOption::Color, RGB2FLAGS(0xF4, 0x43, 0x36)},
    {STR_MID_BATT_COLOR, WidgetOption::Color, RGB2FLAGS(0xFF, 0xC1, 0x07)},
    {STR_HIGH_BATT_COLOR, WidgetOption::Color, RGB2FLAGS(0x4C, 0xAF, 0x50)},
    {nullptr, WidgetOption::Bool}};

BaseWidgetFactory<RadioInfoWidget> RadioInfoWidget("Radio Info", RadioInfoWidget::options,
                                                   STR_RADIO_INFO_WIDGET);

class DateTimeWidget : public TopBarWidget
{
 public:
  DateTimeWidget(const WidgetFactory* factory, Window* parent, const rect_t& rect,
                 int screenNum, int zoneNum) :
      TopBarWidget(factory, parent, rect, screenNum, zoneNum)
  {
    coord_t x = rect.w - HeaderDateTime::HDR_DATE_WIDTH - DT_XO;
    dateTime = new HeaderDateTime(this, x, PAD_THREE);
    update();
  }

  void update() override
  {
    auto widgetData = getPersistentData();

    // get color from options
    uint32_t color;
    memcpy(&color, &widgetData->options[0].value.unsignedValue, sizeof(color));
    dateTime->setColor(color);
    coord_t x = width() - HeaderDateTime::HDR_DATE_WIDTH - DT_XO;
    dateTime->setPos(x, PAD_THREE);
  }

  HeaderDateTime* dateTime = nullptr;
  int8_t lastMinute = -1;

  static const WidgetOption options[];

  // Adjustment to make main view date/time align with model/radio settings views
  static LAYOUT_VAL_SCALED(DT_XO, 1)
};

const WidgetOption DateTimeWidget::options[] = {
    {STR_COLOR, WidgetOption::Color, COLOR2FLAGS(COLOR_THEME_PRIMARY2_INDEX)},
    {nullptr, WidgetOption::Bool}};

BaseWidgetFactory<DateTimeWidget> DateTimeWidget("Date Time",
                                                 DateTimeWidget::options,
                                                 STR_DATE_TIME_WIDGET);

#if defined(INTERNAL_GPS)

class InternalGPSWidget : public TopBarWidget
{
 public:
  InternalGPSWidget(const WidgetFactory* factory, Window* parent, const rect_t& rect,
                    int screenNum, int zoneNum) :
      TopBarWidget(factory, parent, rect, screenNum, zoneNum)
  {
    icon =
        new StaticIcon(this, width() / 2 - PAD_LARGE - PAD_TINY, ICON_H,
                       ICON_TOPMENU_GPS, COLOR_THEME_PRIMARY3_INDEX);

    numSats = new DynamicNumber<uint16_t>(
        this, {0, 1, width(), SATS_H}, [=] { return gpsData.numSat; },
        COLOR_THEME_PRIMARY1_INDEX, CENTERED | FONT(XS));
  }

  void checkEvents() override
  {
    TopBarWidget::checkEvents();

    bool hasGPS = serialGetModePort(UART_MODE_GPS) >= 0;

    numSats->show(hasGPS && (gpsData.numSat > 0));
    icon->show(hasGPS);

    if (gpsData.fix)
      icon->setColor(COLOR_THEME_PRIMARY1_INDEX);
    else
      icon->setColor(COLOR_THEME_PRIMARY3_INDEX);
  }

 protected:
  StaticIcon* icon;
  DynamicNumber<uint16_t>* numSats;

  static LAYOUT_VAL_SCALED(ICON_H, 19)
  static LAYOUT_VAL_SCALED(SATS_H, 12)
};

BaseWidgetFactory<InternalGPSWidget> InternalGPSWidget("Internal GPS", nullptr,
                                                       STR_INT_GPS_LABEL);

#endif
