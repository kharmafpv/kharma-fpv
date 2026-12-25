-- KHARMA FPV look and touch for color radios. Nothing here talks to the module.
-- Laid out for 800 wide screens, smaller on 480x320 and 480x272
local UI_SMALL = LCD_W < 800
local UI_TOP, UI_ROW, UI_PITCH, UI_PAD = 64, 41, 46, 14
if UI_SMALL then UI_TOP, UI_ROW, UI_PITCH, UI_PAD = 42, 32, 36, 8 end
local function uiS(n) return UI_SMALL and math.floor(n * 0.6 + 0.5) or n end
local function uiY(y) return math.floor(LCD_H / 2) + uiS(y - 240) end -- around the middle of the screen
local uiCorner = {} -- anti-aliased corner per radius: full inset and edge pixels of each line

local function uiGetCorner(r)
  if not uiCorner[r] then
    local c = {}
    for i = 0, r - 1 do
      local line = { r }
      for x = r - 1, 0, -1 do
        local hit = 0
        for sy = 0, 3 do
          for sx = 0, 3 do
            local dx, dy = r - x - (sx + 0.5) / 4, r - i - (sy + 0.5) / 4
            if dx * dx + dy * dy <= r * r then hit = hit + 1 end
          end
        end
        if hit == 16 then
          line[1] = x
        elseif hit > 0 then
          line[#line + 1] = x
          line[#line + 1] = math.floor(15 - hit * 15 / 16)
        end
      end
      c[i] = line
    end
    uiCorner[r] = c
  end
  return uiCorner[r]
end

local function uiBox(x, y, w, h, r, color)
  local c = uiGetCorner(r)
  if h > 2 * r then lcd.drawFilledRectangle(x, y + r, w, h - 2 * r, color) end
  for i = 0, r - 1 do
    local line = c[i]
    local y1, y2 = y + i, y + h - 1 - i
    lcd.drawFilledRectangle(x + line[1], y1, w - 2 * line[1], 1, color)
    lcd.drawFilledRectangle(x + line[1], y2, w - 2 * line[1], 1, color)
    for k = 2, #line, 2 do
      local px, op = line[k], line[k + 1]
      lcd.drawFilledRectangle(x + px, y1, 1, 1, color, op)
      lcd.drawFilledRectangle(x + w - 1 - px, y1, 1, 1, color, op)
      lcd.drawFilledRectangle(x + px, y2, 1, 1, color, op)
      lcd.drawFilledRectangle(x + w - 1 - px, y2, 1, 1, color, op)
    end
  end
end

local function uiArrow(x, y, dir, color) -- dir: 1 = right, -1 = left
  for i = 0, 1 do
    lcd.drawLine(x + i, y - 5, x + i + 5 * dir, y, SOLID, color)
    lcd.drawLine(x + i, y + 5, x + i + 5 * dir, y, SOLID, color)
  end
end

local function uiPill(right, y, h, text, bg, fg, flags) -- right aligned, returns its left edge
  local w, th = lcd.sizeText(text, flags)
  w = w + 24
  uiBox(right - w, y, w, h, math.floor(h / 2), bg)
  lcd.drawText(right - w + 12, y + math.floor((h - th) / 2), text, flags + fg)
  return right - w
end

local UI_STEP = uiS(56) -- width of the < and > buttons
local uiEdit = { prev = 0, next = 0, save = 0 } -- left edges of the buttons in the edited row

local function uiRow(field, row, selected, value)
  local y = UI_TOP + (row - 1) * UI_PITCH
  local editing = selected and edit
  local hot = selected and not editing
  local x, w, mid = UI_PAD, LCD_W - 2 * UI_PAD - 10, y + math.floor(UI_ROW / 2)
  local right = x + w - 16
  local ty = y + math.floor((UI_ROW - textSize) / 2)
  local fg = hot and COLOR_THEME_SECONDARY3 or COLOR_THEME_PRIMARY1
  local sub = hot and COLOR_THEME_SECONDARY3 or COLOR_THEME_DISABLED
  uiBox(x, y, w, UI_ROW, 10, hot and COLOR_THEME_FOCUS or COLOR_THEME_PRIMARY2)

  local name = field.name
  if field.type == 14 then -- back/exit
    uiArrow(x + 22, mid, -1, fg)
    lcd.drawText(x + 36, ty, field.parent and "Back" or "Exit", fg)
    if not field.parent then -- "-- EXIT (Lua r18) --"
      lcd.drawText(right, ty, string.match(name, "%((.*)%)") or "", RIGHT + sub)
    end
  elseif field.type == 13 then -- command
    lcd.drawText(x + 16, ty, name, fg)
    uiPill(right, y + 7, UI_ROW - 14, hot and uiEdit.tapped == field and "Tap again" or "Run", hot and COLOR_THEME_SECONDARY3 or COLOR_THEME_SECONDARY2,
      hot and COLOR_THEME_FOCUS or COLOR_THEME_PRIMARY1, SMLSIZE)
  elseif field.type == 11 or field.type >= 15 then -- folder, device
    local head, info = string.match(name, "^(.-)%s*%((.*)%)$") -- "TX Power (100mW)"
    lcd.drawText(x + 16, ty, head or name, fg)
    uiArrow(right - 6, mid, 1, sub)
    if info then lcd.drawText(right - 20, ty, info, RIGHT + sub) end
  else
    lcd.drawText(x + 16, ty, name, field.grey and sub or fg)
    if editing then -- "<" value ">" and Save
      local h = UI_ROW - 6
      uiEdit.save = uiPill(right + 10, y + 3, h, "Save", COLOR_THEME_FOCUS, COLOR_THEME_SECONDARY3, 0)
      uiEdit.next = uiEdit.save - 10 - UI_STEP
      uiBox(uiEdit.next, y + 3, UI_STEP, h, 10, COLOR_THEME_SECONDARY2)
      uiArrow(uiEdit.next + math.floor(UI_STEP / 2) - 3, mid, 1, COLOR_THEME_PRIMARY1)
      local w = lcd.sizeText(value)
      lcd.drawText(uiEdit.next - 14, ty, value, RIGHT + BOLD + fg)
      uiEdit.prev = uiEdit.next - 32 - w - UI_STEP
      uiBox(uiEdit.prev, y + 3, UI_STEP, h, 10, COLOR_THEME_SECONDARY2)
      uiArrow(uiEdit.prev + math.floor(UI_STEP / 2) + 2, mid, -1, COLOR_THEME_PRIMARY1)
    else
      lcd.drawText(right, ty, value or "", RIGHT + (field.grey and sub or fg))
    end
  end
end

local function uiScroll(count) -- position in a list longer than the screen
  local rows = maxLineIndex
  if count <= rows then return end
  local h = rows * UI_PITCH - (UI_PITCH - UI_ROW)
  uiBox(LCD_W - 14, UI_TOP, 4, h, 2, COLOR_THEME_SECONDARY2)
  uiBox(LCD_W - 14, UI_TOP + math.floor(h * math.min(pageOffset, count - rows) / count), 4, math.floor(h * rows / count), 2, COLOR_THEME_PRIMARY1)
end

-- Same answers as popupConfirmation: "OK" for ENTER, "CANCEL" for EXIT
local function uiPopup(title, message, event)
  local text = string.gsub(title, " %[.%]$", "")
  local running = text ~= title
  local function button(x, label, bg, fg)
    local h = UI_SMALL and 38 or 52
    uiBox(x, uiY(304) - h / 2, uiS(160), h, h / 2, bg)
    lcd.drawText(x + uiS(80), uiY(304) - math.floor(textSize / 2), label, CENTER + BOLD + fg)
  end
  lcd.clear(COLOR_THEME_SECONDARY3)
  uiBox(uiS(150), uiY(120), LCD_W - 2 * uiS(150), uiS(240), 16, COLOR_THEME_PRIMARY2)
  lcd.drawText(LCD_W/2, uiY(148), text, CENTER + BOLD + COLOR_THEME_PRIMARY1)
  if running then
    for i = 1, 4 do
      uiBox(LCD_W/2 - 51 + i * 18, uiY(214), 12, 12, 6, i == commandRunningIndicator and COLOR_THEME_FOCUS or COLOR_THEME_SECONDARY2)
    end
    button(LCD_W/2 - uiS(80), "Cancel", COLOR_THEME_SECONDARY2, COLOR_THEME_PRIMARY1)
  else
    lcd.drawText(LCD_W/2, uiY(204), message, CENTER + COLOR_THEME_DISABLED)
    button(LCD_W/2 - uiS(170), "Cancel", COLOR_THEME_SECONDARY2, COLOR_THEME_PRIMARY1)
    button(LCD_W/2 + uiS(10), "OK", COLOR_THEME_FOCUS, COLOR_THEME_SECONDARY3)
  end
  return (event == EVT_VIRTUAL_ENTER and "OK") or (event == EVT_VIRTUAL_EXIT and "CANCEL") or nil
end

