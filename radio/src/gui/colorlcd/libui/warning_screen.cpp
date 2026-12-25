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

#include "warning_screen.h"

#if defined(WARNING_SCREEN)

#include <ctype.h>

#include <algorithm>
#include <vector>

#include "edgetx.h"
#include "etx_lv_theme.h"
#include "sdcard.h"

extern "C" {
LV_FONT_DECLARE(lv_font_warning_S)    // "ALERT" only
LV_FONT_DECLARE(lv_font_warning_M)    // switch positions, with arrows
LV_FONT_DECLARE(lv_font_warning_L)    // digits and capitals
LV_FONT_DECLARE(lv_font_warning_XXL)  // "WARNING" only
}

#define WARNING_STYLE_FILE RADIO_PATH PATH_SEPARATOR "warning.txt"

// Fixed colors: an alert looks the same in the Dark and White themes
static const lv_color_t RED_ = LV_COLOR_MAKE(230, 40, 44);
static const lv_color_t MID_RED = LV_COLOR_MAKE(140, 26, 32);
static const lv_color_t DARK_RED = LV_COLOR_MAKE(74, 16, 20);
static const lv_color_t INK = LV_COLOR_MAKE(12, 10, 10);
static const lv_color_t CELL = LV_COLOR_MAKE(30, 10, 12);
static const lv_color_t PAPER = LV_COLOR_MAKE(239, 239, 239);

lv_color_t warningRed() { return RED_; }

// Everything below is laid out on 800 x 480 and scaled to fit the screen. The
// background covers what is left on the sides or at the top and bottom.
static constexpr bool FIT_HEIGHT = LCD_H * 800 < LCD_W * 480;
static constexpr int SCALE_NUM = FIT_HEIGHT ? LCD_H : LCD_W;
static constexpr int SCALE_DEN = FIT_HEIGHT ? 480 : 800;
static constexpr int OFS_X = (LCD_W - 800 * SCALE_NUM / SCALE_DEN) / 2;
static constexpr int OFS_Y = (LCD_H - 480 * SCALE_NUM / SCALE_DEN) / 2;

static constexpr int VIEW_X1 = -(OFS_X * SCALE_DEN + SCALE_NUM - 1) / SCALE_NUM, VIEW_X2 = 800 - VIEW_X1 + (OFS_X > 0);
static constexpr int VIEW_Y1 = -(OFS_Y * SCALE_DEN + SCALE_NUM - 1) / SCALE_NUM, VIEW_Y2 = 480 - VIEW_Y1 + (OFS_Y > 0);

static constexpr lv_coord_t scale(int v) { return (v * SCALE_NUM + (v < 0 ? -SCALE_DEN : SCALE_DEN) / 2) / SCALE_DEN; }
static constexpr lv_coord_t sx(int x) { return scale(x) + OFS_X; }
static constexpr lv_coord_t sy(int y) { return scale(y) + OFS_Y; }
static constexpr lv_coord_t thick(int v) { return scale(v) < 1 ? 1 : scale(v); }

WarningStyle loadWarningStyle()
{
  FIL file;
  char c = 'A';
  UINT n = 0;
  if (sdMounted() && f_open(&file, WARNING_STYLE_FILE, FA_READ) == FR_OK) {
    if (f_read(&file, &c, 1, &n) != FR_OK || n != 1) c = 'A';
    f_close(&file);
  }
  return c == 'B' ? WARNING_STYLE_B : WARNING_STYLE_A;
}

void saveWarningStyle(WarningStyle style)
{
  FIL file;
  UINT n;
  if (sdMounted() && f_open(&file, WARNING_STYLE_FILE, FA_CREATE_ALWAYS | FA_WRITE) == FR_OK) {
    f_write(&file, style == WARNING_STYLE_B ? "B\n" : "A\n", 2, &n);
    f_close(&file);
  }
}

static constexpr WarningLayout LAYOUTS[] = {
    {{144, 252, 655, 346}, {240, 352, 559, 395}, true},
    {{402, 248, 759, 350}, {402, 360, 759, 411}, false},
};

static lv_area_t toScreen(const lv_area_t& a)
{
  return {sx(a.x1), sy(a.y1), (lv_coord_t)(sx(a.x2 + 1) - 1), (lv_coord_t)(sy(a.y2 + 1) - 1)};
}

WarningLayout warningLayout(WarningStyle style)
{
  auto& l = LAYOUTS[style];
  return {toScreen(l.message), toScreen(l.button), l.centered};
}

//-----------------------------------------------------------------------------

static void fillRect(lv_draw_ctx_t* ctx, int x, int y, int w, int h, lv_color_t color)
{
  lv_draw_rect_dsc_t dsc;
  lv_draw_rect_dsc_init(&dsc);
  dsc.bg_color = color;
  lv_area_t area = {sx(x), sy(y), (lv_coord_t)(sx(x) + thick(w) - 1), (lv_coord_t)(sy(y) + thick(h) - 1)};
  // Blocks end where the next one starts
  if (w > 10) area.x2 = sx(x + w) - 1;
  if (h > 10) area.y2 = sy(y + h) - 1;
  lv_draw_rect(ctx, &dsc, &area);
}

static void line(lv_draw_ctx_t* ctx, int x1, int y1, int x2, int y2, lv_color_t color,
                 int width, bool rounded = false)
{
  lv_draw_line_dsc_t dsc;
  lv_draw_line_dsc_init(&dsc);
  dsc.color = color;
  dsc.width = thick(width);
  dsc.round_start = dsc.round_end = rounded;
  lv_point_t a = {sx(x1), sy(y1)}, b = {sx(x2), sy(y2)};
  lv_draw_line(ctx, &dsc, &a, &b);
}

static void fillPolygon(lv_draw_ctx_t* ctx, const lv_point_t* pts, int count, lv_color_t color)
{
  lv_draw_rect_dsc_t dsc;
  lv_draw_rect_dsc_init(&dsc);
  dsc.bg_color = color;
  lv_point_t p[8];
  for (int i = 0; i < count; i++) p[i] = {sx(pts[i].x), sy(pts[i].y)};
  lv_draw_polygon(ctx, &dsc, p, count);
}

static void outline(lv_draw_ctx_t* ctx, const lv_point_t* pts, int count, lv_color_t color,
                    int width)
{
  for (int i = 0; i < count; i++) {
    const lv_point_t& a = pts[i];
    const lv_point_t& b = pts[(i + 1) % count];
    line(ctx, a.x, a.y, b.x, b.y, color, width, true);
  }
}

// Text centered on cy; x is the center or the left edge
static void text(lv_draw_ctx_t* ctx, int x, int cy, const char* str, const lv_font_t* font,
                 lv_color_t color, bool centered, int maxWidth = 800)
{
  lv_point_t size;
  lv_txt_get_size(&size, str, font, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
  int w = std::min<int>(size.x, scale(maxWidth));
  lv_draw_label_dsc_t dsc;
  lv_draw_label_dsc_init(&dsc);
  dsc.font = font;
  dsc.color = color;
  dsc.flag = LV_TEXT_FLAG_EXPAND;
  lv_area_t area;
  area.x1 = centered ? sx(x) - w / 2 : sx(x);
  area.x2 = area.x1 + w;
  area.y1 = sy(cy) - size.y / 2;
  area.y2 = area.y1 + size.y - 1;
  lv_draw_label(ctx, &dsc, &area, str, nullptr);
}

// The narrow font has capitals and digits only: other languages use the normal font
static void title(lv_draw_ctx_t* ctx, int x, int cy, const char* str, lv_color_t color,
                  bool centered, int maxWidth)
{
  std::string s(str);
  bool ascii = true;
  for (auto& c : s) {
    c = toupper((unsigned char)c);
    if (!isupper((unsigned char)c) && !isdigit((unsigned char)c) && c != ' ' && c != '-')
      ascii = false;
  }
  if (ascii)
    text(ctx, x, cy, s.c_str(), &lv_font_warning_L, color, centered, maxWidth);
  else
    text(ctx, x, cy, str, getFont(FONT(L)), color, centered, maxWidth);
}

//-----------------------------------------------------------------------------

static bool visible(lv_draw_ctx_t* ctx, int x1, int y1, int x2, int y2)
{
  const lv_area_t* clip = ctx->clip_area;
  return sx(x2) >= clip->x1 && sx(x1) <= clip->x2 && sy(y2) >= clip->y1 && sy(y1) <= clip->y2;
}

static void stripes(lv_draw_ctx_t* ctx, int y, int h)
{
  if (!visible(ctx, VIEW_X1, y, VIEW_X2, y + h)) return;
  fillRect(ctx, VIEW_X1, y, VIEW_X2 - VIEW_X1, h, INK);
  for (int x = VIEW_X1 ? -84 : -40; x < VIEW_X2; x += 44) {
    const lv_point_t pts[] = {{(lv_coord_t)(x + h), (lv_coord_t)y},
                              {(lv_coord_t)(x + h + 22), (lv_coord_t)y},
                              {(lv_coord_t)(x + 22), (lv_coord_t)(y + h)},
                              {(lv_coord_t)x, (lv_coord_t)(y + h)}};
    fillPolygon(ctx, pts, 4, RED_);
  }
}

static void drawStyleA(lv_draw_ctx_t* ctx, const char* name)
{
  // Hexagons, only where the panel does not cover them
  static const int8_t lit[][2] = {{0, 1}, {0, 2}, {1, 1}, {1, 3}, {9, 2}, {10, 1}, {10, 3}};
  fillRect(ctx, VIEW_X1, VIEW_Y1, VIEW_X2 - VIEW_X1, VIEW_Y2 - VIEW_Y1, LV_COLOR_MAKE(16, 8, 8));
  for (int i = -1; i < 13; i++) {
    for (int j = -1; j < 7; j++) {
      int x = i * 69 + 10;
      int y = (j * 7967 + (i % 2 ? 3984 : 0)) / 100 + 26;
      if (!visible(ctx, x - 44, y - 38, x + 44, y + 38)) continue;
      if (x - 43 > 124 && x + 43 < 676 && y - 37 > 66 && y + 37 < 414) continue;
      const lv_point_t pts[] = {
          {(lv_coord_t)(x - 21), (lv_coord_t)(y - 37)}, {(lv_coord_t)(x + 21), (lv_coord_t)(y - 37)},
          {(lv_coord_t)(x + 43), (lv_coord_t)y},        {(lv_coord_t)(x + 21), (lv_coord_t)(y + 37)},
          {(lv_coord_t)(x - 21), (lv_coord_t)(y + 37)}, {(lv_coord_t)(x - 43), (lv_coord_t)y}};
      bool on = false;
      for (auto& l : lit) on = on || (l[0] == i && l[1] == j);
      fillPolygon(ctx, pts, 6, on ? MID_RED : CELL);
      outline(ctx, pts, 6, on ? RED_ : DARK_RED, on ? 2 : 1);
      if (on) text(ctx, x, y, "ALERT", &lv_font_warning_S, INK, true);
    }
  }
  stripes(ctx, VIEW_Y1, 30);
  stripes(ctx, VIEW_Y2 - 30, 30);

  const lv_point_t panel[] = {{150, 66}, {650, 66}, {676, 92}, {676, 388},
                              {650, 414}, {150, 414}, {124, 388}, {124, 92}};
  fillPolygon(ctx, panel, 8, INK);
  outline(ctx, panel, 8, RED_, 3);
  fillRect(ctx, 140, 82, 520, 104, RED_);
  text(ctx, 400, 134, "WARNING", &lv_font_warning_XXL, INK, true);
  title(ctx, 400, 222, name, RED_, true, 500);
  lv_point_t size;
  lv_txt_get_size(&size, name, &lv_font_warning_L, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
  if (size.x < scale(220)) {
    fillRect(ctx, 170, 220, 110, 2, RED_);
    fillRect(ctx, 520, 220, 110, 2, RED_);
  }
}

static constexpr int RING_X = 196;
static constexpr int RING_Y = 236;

static void arc(lv_draw_ctx_t* ctx, int radius, int start, int end, lv_color_t color, int width)
{
  lv_draw_arc_dsc_t dsc;
  lv_draw_arc_dsc_init(&dsc);
  dsc.color = color;
  dsc.width = thick(width);
  lv_point_t center = {sx(RING_X), sy(RING_Y)};
  lv_draw_arc(ctx, &dsc, &center, scale(radius), start, end);
}

static void drawStyleB(lv_draw_ctx_t* ctx, const char* name, bool hasButton)
{
  constexpr int W = VIEW_X2 - VIEW_X1, H = VIEW_Y2 - VIEW_Y1;
  fillRect(ctx, VIEW_X1, VIEW_Y1, W, H, LV_COLOR_MAKE(16, 16, 16));
  for (int x = VIEW_X1 ? 0 : 40; x < VIEW_X2; x += 40) fillRect(ctx, x, VIEW_Y1, 1, H, LV_COLOR_MAKE(24, 24, 24));
  for (int y = VIEW_Y1 ? 0 : 40; y < VIEW_Y2; y += 40) fillRect(ctx, VIEW_X1, y, W, 1, LV_COLOR_MAKE(24, 24, 24));

  if (visible(ctx, RING_X - 176, RING_Y - 176, RING_X + 176, RING_Y + 176)) {
    arc(ctx, 150, 0, 70, MID_RED, 2);
    arc(ctx, 150, 80, 160, MID_RED, 2);
    arc(ctx, 150, 175, 250, MID_RED, 2);
    arc(ctx, 150, 262, 350, MID_RED, 2);
    arc(ctx, 134, 20, 110, RED_, 10);
    arc(ctx, 134, 200, 290, RED_, 10);
    arc(ctx, 114, 0, 360, DARK_RED, 1);
    arc(ctx, 100, 130, 190, RED_, 4);
    arc(ctx, 100, 310, 10, RED_, 4);
    for (int a = 0; a < 360; a += 6) {
      int c = lv_trigo_cos(a), s = lv_trigo_sin(a), r = a % 30 ? 166 : 174;
      line(ctx, RING_X + c * 158 / LV_TRIGO_SIN_MAX, RING_Y + s * 158 / LV_TRIGO_SIN_MAX,
           RING_X + c * r / LV_TRIGO_SIN_MAX, RING_Y + s * r / LV_TRIGO_SIN_MAX, MID_RED, 1);
    }
    const lv_point_t tri[] = {{RING_X, RING_Y - 62}, {RING_X + 64, RING_Y + 46},
                              {RING_X - 64, RING_Y + 46}};
    outline(ctx, tri, 3, RED_, 6);
    fillRect(ctx, RING_X - 5, RING_Y - 24, 10, 38, RED_);
    fillRect(ctx, RING_X - 5, RING_Y + 22, 10, 10, RED_);
  }

  // Corners
  for (int right = 0; right < 2; right++) {
    for (int bottom = 0; bottom < 2; bottom++) {
      fillRect(ctx, right ? VIEW_X2 - 54 : VIEW_X1 + 18, bottom ? VIEW_Y2 - 21 : VIEW_Y1 + 18, 36, 3, RED_);
      fillRect(ctx, right ? VIEW_X2 - 21 : VIEW_X1 + 18, bottom ? VIEW_Y2 - 54 : VIEW_Y1 + 18, 3, 36, RED_);
    }
  }

  fillRect(ctx, 330, 70, 430, 1, MID_RED);
  text(ctx, 400, 116, "WARNING", &lv_font_warning_XXL, RED_, false);
  title(ctx, 402, 206, name, PAPER, false, 358);
  fillRect(ctx, 402, 238, 358, 1, MID_RED);
  if (hasButton) fillRect(ctx, 402, 360, 8, 52, RED_);
  for (int i = 0; i < 24; i++) fillRect(ctx, 402 + i * 15, 432, 10, 5, i < 15 ? RED_ : DARK_RED);
}

void drawWarningBackground(lv_draw_ctx_t* ctx, WarningStyle style, const char* name,
                           bool hasButton)
{
  if (style == WARNING_STYLE_B)
    drawStyleB(ctx, name, hasButton);
  else
    drawStyleA(ctx, name);
}

// One block for each switch or control that is in the wrong position
void drawWarningChips(lv_draw_ctx_t* ctx, WarningStyle style, const std::string& str)
{
  std::vector<std::string> items;
  size_t pos = 0;
  while ((pos = str.find_first_not_of(" \n", pos)) != std::string::npos) {
    size_t end = str.find_first_of(" \n", pos);
    items.push_back(str.substr(pos, end - pos));
    pos = end;
  }

  const WarningLayout& layout = LAYOUTS[style];
  int areaW = lv_area_get_width(&layout.message);
  bool big = (int)items.size() <= (areaW + 14) / 118;
  int w = big ? 104 : 66, h = big ? 50 : 30, gap = big ? 14 : 6;
  int perRow = (areaW + gap) / (w + gap);
  int max = perRow * 3;
  if ((int)items.size() > max) {
    std::string more = "+" + std::to_string(items.size() - max + 1);
    items.resize(max);
    items.back() = more;
  }

  int count = items.size();
  int y = layout.message.y1 + (big ? 10 : 0);
  for (int i = 0; i < count; i++) {
    int row = i / perRow, inRow = std::min(perRow, count - row * perRow);
    int rowW = inRow * (w + gap) - gap;
    int x = layout.message.x1 + (layout.centered ? (areaW - rowW) / 2 : 0) + (i % perRow) * (w + gap);
    int top = y + row * (h + gap);
    fillRect(ctx, x, top, w, h, RED_);
    text(ctx, x + w / 2, top + h / 2, items[i].c_str(), big ? &lv_font_warning_M : getFont(FONT(BOLD)), INK,
         true, w);
  }
}

#endif
