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

#include "view_channels.h"

#include "channel_bar.h"
#include "libopenui.h"
#include "model_select.h"
#include "edgetx.h"
#if VERSION_MAJOR == 2
#include "view_logical_switches.h"
#endif

// TODO: find better way to detect only used channels!
#define ALL_CHANNELS true

//-----------------------------------------------------------------------------

class ChannelsViewFooter : public Window
{
 public:
  explicit ChannelsViewFooter(Window* parent) :
      Window(parent, {0, parent->height() - FOOTER_H, LCD_W, FOOTER_H})
  {
    etx_solid_bg(lvobj, COLOR_THEME_SECONDARY3_INDEX);

    coord_t x = addLegend(PAD_LARGE, STR_MONITOR_OUTPUT_DESC, COLOR_THEME_FOCUS_INDEX);
    addLegend(x + PAD_LARGE * 2, STR_MONITOR_MIXER_DESC, COLOR_THEME_DISABLED_INDEX);
  }

  coord_t addLegend(coord_t x, const char* text, LcdColorIndex color)
  {
    auto w = new Window(this, {x, (FOOTER_H - LEG_COLORBOX) / 2, LEG_COLORBOX, LEG_COLORBOX});
    w->setWindowFlag(NO_FOCUS);
    etx_solid_bg(w->getLvObj(), color);
    etx_obj_add_style(w->getLvObj(), styles->circle, LV_PART_MAIN);
    x += LEG_COLORBOX + PAD_SMALL;
    new StaticText(this, {x, (FOOTER_H - TXT_H) / 2, LV_SIZE_CONTENT, TXT_H}, text,
                   COLOR_THEME_DISABLED_INDEX, FONT(XS));
    return x + getTextWidth(text, 0, FONT(XS));
  }

  static LAYOUT_VAL_SCALED(LEG_COLORBOX, 8)
  static LAYOUT_VAL_SCALED(TXT_H, 15)
  static constexpr coord_t FOOTER_H = TXT_H + PAD_SMALL;
};

//-----------------------------------------------------------------------------

class ChannelCard : public Window
{
 public:
  ChannelCard(Window* parent, const rect_t& rect, uint8_t channel) :
      Window(parent, rect), channel(channel)
  {
    setWindowFlag(NO_FOCUS);
    etx_solid_bg(lvobj, COLOR_THEME_PRIMARY2_INDEX);
    lv_obj_set_style_radius(lvobj, PAD_LARGE, LV_PART_MAIN);

    coord_t w = width() - PAD_LARGE * 2;
    coord_t barY = height() - MIX_H - OUT_H - PAD_MEDIUM - PAD_TINY;
    coord_t textY = (barY - ChannelBar::VAL_H) / 2;

    // Number and name
    char s[LEN_CHANNEL_NAME + 10];
    strAppendSigned(strAppend(s, STR_CH), channel + 1);
    new StaticText(this, {PAD_LARGE, textY, NUM_W, ChannelBar::VAL_H}, s,
                   COLOR_THEME_PRIMARY1_INDEX, FONT(XS));
    coord_t x = PAD_LARGE + NUM_W;
    if (g_model.limitData[channel].name[0]) {
      strAppend(s, g_model.limitData[channel].name, LEN_CHANNEL_NAME);
      new StaticText(this, {x, textY, NAME_W, ChannelBar::VAL_H}, s,
                     COLOR_THEME_DISABLED_INDEX, FONT(XS));
    }
    x += NAME_W;

    // Overridden and inverted channels
#if defined(OVERRIDE_CHANNEL_FUNCTION)
    overrideIcon = new StaticIcon(this, x, textY, ICON_CHAN_MONITOR_LOCKED,
                                  COLOR_THEME_PRIMARY1_INDEX);
    overrideIcon->show(safetyCh[channel] != OVERRIDE_CHANNEL_UNDEFINED);
#endif
    x += ICON_W;
    if (limitAddress(channel)->revert)
      new StaticIcon(this, x, textY, ICON_CHAN_MONITOR_INVERTED,
                     COLOR_THEME_PRIMARY1_INDEX);

    // Values
    bool us = g_eeGeneral.ppmunit == PPM_US;
    x = width() - PAD_LARGE - VAL_W;
    addValue({x, textY, VAL_W, ChannelBar::VAL_H}, us, COLOR_THEME_PRIMARY1_INDEX);
    addValue({(coord_t)(x - VAL_W), textY, VAL_W, ChannelBar::VAL_H}, !us, COLOR_THEME_DISABLED_INDEX);

    // Bars
    (new OutputChannelBar(this, {PAD_LARGE, barY, w, OUT_H}, channel))
        ->setThin(COLOR_THEME_FOCUS_INDEX);
    (new MixerChannelBar(this, {PAD_LARGE, (coord_t)(barY + OUT_H + PAD_TINY), w, MIX_H}, channel))
        ->setThin(COLOR_THEME_DISABLED_INDEX);
  }

 protected:
  uint8_t channel;

  static LAYOUT_VAL_SCALED(OUT_H, 7)
  static LAYOUT_VAL_SCALED(MIX_H, 3)
  static LAYOUT_VAL_SCALED(NUM_W, 38)
  static LAYOUT_VAL_SCALED(NAME_W, 50)
  static LAYOUT_VAL_SCALED(ICON_W, 14)
  static LAYOUT_VAL_SCALED(VAL_W, 48)

  void addValue(const rect_t& r, bool us, LcdColorIndex color)
  {
    uint8_t ch = channel;
    if (us) {
      new DynamicNumber<int16_t>(
          this, r, [=] { return PPM_CH_CENTER(ch) + channelOutputs[ch] / 2; },
          color, FONT(XS) | RIGHT, "", STR_US);
    } else if (g_eeGeneral.ppmunit == PPM_PERCENT_PREC1) {
      new DynamicNumber<int16_t>(
          this, r, [=] { return calcRESXto1000(channelOutputs[ch]); },
          color, FONT(XS) | RIGHT | PREC1, "", "%");
    } else {
      new DynamicNumber<int16_t>(
          this, r, [=] { return calcRESXto100(channelOutputs[ch]); },
          color, FONT(XS) | RIGHT, "", "%");
    }
  }

#if defined(OVERRIDE_CHANNEL_FUNCTION)
  StaticIcon* overrideIcon = nullptr;

  void checkEvents() override
  {
    Window::checkEvents();
    overrideIcon->show(safetyCh[channel] != OVERRIDE_CHANNEL_UNDEFINED);
  }
#endif
};

//-----------------------------------------------------------------------------

class ChannelsViewPage : public PageGroupItem
{
 public:
  explicit ChannelsViewPage(uint8_t startChan, int rows, int cols, const char* title) :
      PageGroupItem(title), startChan(startChan), rows(rows), cols(cols)
  {
    icon = ICON_MONITOR;
  }

  static constexpr coord_t CHANS_H = 3 * ChannelBar::BAR_HEIGHT + PAD_THREE;

 protected:
  uint8_t startChan;
  int rows;
  int cols;

  void build(Window* window) override
  {
    window->padAll(PAD_ZERO);

#if PORTRAIT
    coord_t w = window->width() - (PAD_SMALL * 2);
#else
    coord_t w = window->width() / 2 - (PAD_SMALL * 2);
#endif

    // Channels bars
    for (uint8_t i = 0, j = 0; j < rows * cols; i += 1) {
      uint8_t chan = startChan + i;
      if (chan >= MAX_OUTPUT_CHANNELS) break;
      if (ALL_CHANNELS || isChannelUsed(chan)) {
#if PORTRAIT
        coord_t xPos = PAD_SMALL;
        coord_t h = (window->height() - PAD_LARGE * 3) / rows;
        coord_t yPos = j * h;
#else
        coord_t xPos = (j & 1) ? w + (PAD_SMALL * 2) : PAD_SMALL;
        coord_t h = (window->height() - ChannelsViewFooter::FOOTER_H) / rows;
        coord_t yPos = (j / cols) * h;
#endif
        new ChannelCard(window, {xPos, yPos, w, (coord_t)(h - PAD_SMALL)}, chan);

        j += 1;
      }
    }

    // Footer
    new ChannelsViewFooter(window);
  }
};

//-----------------------------------------------------------------------------

ChannelsViewMenu::ChannelsViewMenu() :
    TabsGroup(ICON_MONITOR, STR_MAIN_MENU_CHANNEL_MONITOR)
{
  QuickMenu::setCurrentPage(QM_TOOLS_CHAN_MON);

#if PORTRAIT
    int cols = 1;
    int rows = 8;
#else
    int cols = 2;
    int rows = (LCD_H - EdgeTxStyles::MENU_HEADER_HEIGHT - ChannelsViewFooter::FOOTER_H) / ChannelsViewPage::CHANS_H;
#endif

  int pages = 0;
  int chansPerPage = rows * cols;

  char s[50];

  for (int i = 0; i < MAX_OUTPUT_CHANNELS;) {
    int start = i;
    while (!ALL_CHANNELS && !isChannelUsed(start)) {
      start += 1;
      if (start >= MAX_OUTPUT_CHANNELS) break;
    }
    if (start >= MAX_OUTPUT_CHANNELS) break;
    int count = 1;
    int last = start;
    int end = start + 1;
    while (end < MAX_OUTPUT_CHANNELS && count < chansPerPage) {
      if (ALL_CHANNELS || isChannelUsed(end)) {
        count += 1;
        last = end;
      }
      end += 1;
    }
    sprintf(s, STR_MONITOR_CHANNELS, start + 1, last + 1);
    addTab(new ChannelsViewPage(start, rows, cols, s));
    pages += 1;
    i = end;
  }

#if VERSION_MAJOR == 2
  addTab(new LogicalSwitchesViewPage());
#endif

  if (pages < 2) hidePageButtons();
}
