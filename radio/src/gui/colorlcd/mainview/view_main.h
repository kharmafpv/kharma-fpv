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

// Modified by KHARMA FPV, 2027-01-02: endless screens and screen indicator

#pragma once

#include "screen_indicator.h"
#include "topbar.h"
#include "window.h"

class QuickMenu;
class TopBar;

class ViewMain : public NavWindow
{
  // singleton
  explicit ViewMain();

 public:
  ~ViewMain() override;

  static ViewMain* instance();

#if defined(DEBUG_WINDOWS)
  std::string getName() const override { return "ViewMain"; }
#endif

  void addMainView(WidgetsContainer* view, uint32_t viewId);

  void updateTopbarVisibility();
  void enableWidgetSelect(bool enable);

  // Get the available space in the middle of the screen
  // (without topbar)
  rect_t getMainZone(rect_t zone, bool hasTopbar) const;

  unsigned getMainViewsCount() const;
  unsigned getCurrentMainView() const;
  void setCurrentMainView(unsigned view);
  void arrangeTiles();

  // While the screens are moved with a finger, and after that
  void onScroll();
  void onScrollEnd();

  void showExitHint(bool on) { on ? indicator.showExitHint() : indicator.hide(); }

  void nextMainView();
  void previousMainView();

  TopBar* getTopbar();

  void onClicked() override;
  void onCancel() override;
  void openMenu();
  bool onLongPress() override;

  void show(bool visible = true) override;
  void showTopBarEdgeTxButton();
  void hideTopBarEdgeTxButton();

  bool hasTopbar();
  bool hasTopbar(unsigned view);
  bool isAppMode();
  bool isAppMode(unsigned view);

  void refreshWidgetSelectTimer();

  static void refreshWidgets();

 protected:
  static ViewMain* _instance;

  bool isVisible = true;
  lv_obj_t* tile_view = nullptr;
  TopBar* topbar = nullptr;
  ScreenIndicator indicator;

  // The screens are a ring, unless that is turned off: the tiles are placed so
  // that there is always another one on both sides of the current screen
  unsigned mainView = 0;
  unsigned firstView = 0;     // view in the leftmost place
  bool endless = true;
  bool otherOnLeft = false;   // with two screens: place of the other one
  bool arranging = false;

  unsigned viewAt(int place) const;
  bool widget_select = false;
  tmr10ms_t widgetSelectCancelTime = 0;
  QuickMenu* viewMainMenu = nullptr;

  void deleteLater(bool detach = true, bool trash = true) override;

  // Set topbar visibility [0.0 -> 1.0]
  void setTopbarVisible(float visible);
  void setEdgeTxButtonVisible(float visible);

  void _refreshWidgets();

#if defined(HARDWARE_KEYS)
  void doKeyShortcut(event_t event);
  void onPressSYS() override;
  void onLongPressSYS() override;
  void onPressMDL() override;
  void onLongPressMDL() override;
  void onPressTELE() override;
  void onLongPressTELE() override;
  void onPressPGUP() override;
  void onPressPGDN() override;
#endif
};
