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

#include <functional>
#include <initializer_list>
#include <vector>

#include "button.h"

// A row of buttons, one of them selected. Nothing is selected when get() does
// not return the number of a button.
class Segments : public Window
{
 public:
  Segments(Window* parent, const rect_t& rect, std::initializer_list<const char*> names,
           std::function<int()> get, std::function<void(int)> set) :
      Window(parent, {rect.x, rect.y, rect.w, EdgeTxStyles::UI_ELEMENT_HEIGHT}), get(get)
  {
    padAll(PAD_ZERO);
    // The focus ring is drawn around the buttons
    lv_obj_add_flag(lvobj, LV_OBJ_FLAG_OVERFLOW_VISIBLE);
    int count = names.size();
    coord_t w = (rect.w - PAD_SMALL * (count - 1)) / count;
    int i = 0;
    for (auto name : names) {
      buttons.push_back(new TextButton(
          this, {(coord_t)(i * (w + PAD_SMALL)), 0, w, EdgeTxStyles::UI_ELEMENT_HEIGHT}, name,
          [=]() -> uint8_t {
            set(i);
            update();
            return this->get() == i;
          }));
      etx_bg_color(buttons.back()->getLvObj(), COLOR_THEME_SECONDARY2_INDEX);
      i += 1;
    }
    update();
  }

  void update()
  {
    int current = get();
    for (int i = 0; i < (int)buttons.size(); i += 1) buttons[i]->check(i == current);
  }

 protected:
  std::function<int()> get;
  std::vector<TextButton*> buttons;
};
