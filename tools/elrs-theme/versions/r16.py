"""Patch for ExpressLRS elrsV3.lua, Lua r16. Drawing and touch code only."""
SHA256 = "1d0fc4411f356b5ca27d7eafa36f59281b7bc3b3c09884f17e4436c0651a4d50"  # with LF line ends


def patch(ui, sub, func, at, cut):
    sub("---- # License GPLv2: http://www.gnu.org/licenses/gpl-2.0.html               #\n",
        "---- # License GPLv2: http://www.gnu.org/licenses/gpl-2.0.html               #\n"
        "---- # Modified for KHARMA FPV, December 2026: new look and touch control.   #\n"
        "---- # The module communication is unchanged. Not an official ELRS script.   #\n")
    # Return the text instead of drawing it
    sub("  lcd.drawText(COL2, y, field.value .. field.unit, attr)\n", "  return field.value .. field.unit\n")
    sub("  lcd.drawText(COL2, y, string.format(field.fmt, field.value / field.prec), attr)\n",
        "  return string.format(field.fmt, field.value / field.prec)\n")
    func("fieldTextSelDisplay_color", 'local function fieldTextSelDisplay_color(field)\n'
         '  return (field.values[field.value+1] or "ERR") .. field.unit\nend\n')
    sub("  lcd.drawText(COL2, y, field.value, attr)\n", "  return field.value\n")
    sub('  lcd.drawText(COL1, y, "> " .. field.name, attr + BOLD)\n', "")
    sub('    lcd.drawText(10, y, "[" .. field.name .. "]", attr + BOLD)\n', "")

    sub("local lcd_title -- holds", ui + "local lcd_title -- holds")
    func("lcd_title_color", '''local function lcd_title_color()
  lcd.clear(COLOR_THEME_SECONDARY3)
  local ty = math.floor((UI_TOP - 8 - textSize) / 2)
  local tx = UI_PAD + uiS(56)
  uiBox(UI_PAD, uiS(8), uiS(44), uiS(40), uiS(12), COLOR_THEME_PRIMARY2) -- back, or exit in the first list
  uiArrow(UI_PAD + uiS(24), uiS(28), -1, COLOR_THEME_PRIMARY1)
  if titleShowWarn then
    lcd.drawText(tx, ty, elrsFlagsInfo, BOLD + COLOR_THEME_WARNING)
  else
    lcd.drawText(tx, ty, deviceName or "", BOLD + COLOR_THEME_PRIMARY1)
    local packets, state = string.match(goodBadPkt, "^(%S+)%s+(%S)")
    if packets then
      local on = state == "C"
      local left = uiPill(LCD_W - UI_PAD - 10, ty - 3, textSize + 6, on and "Connected" or "No link",
        on and COLOR_THEME_FOCUS or COLOR_THEME_SECONDARY2, on and COLOR_THEME_SECONDARY3 or COLOR_THEME_PRIMARY1, SMLSIZE)
      lcd.drawText(left - 14, ty, packets, RIGHT + COLOR_THEME_DISABLED)
    end
  end
  -- progress bar while the settings are loading
  if #loadQ > 0 and fields_count > 0 then
    local w = LCD_W - 2 * UI_PAD - 10
    uiBox(UI_PAD, UI_TOP - 11, w, 4, 2, COLOR_THEME_SECONDARY2)
    uiBox(UI_PAD, UI_TOP - 11, math.max(4, math.floor(w * (fields_count - #loadQ) / fields_count)), 4, 2, COLOR_THEME_FOCUS)
  end
end
''')
    func("lcd_warn", '''local function lcd_warn()
  local h = UI_SMALL and 38 or 48
  uiBox(uiS(150), uiY(130), LCD_W - 2 * uiS(150), uiS(220), 16, COLOR_THEME_PRIMARY2)
  lcd.drawText(LCD_W/2, uiY(154), "Error", CENTER + BOLD + COLOR_THEME_WARNING)
  lcd.drawText(LCD_W/2, uiY(204), elrsFlagsInfo, CENTER + COLOR_THEME_PRIMARY1)
  uiBox(LCD_W/2 - uiS(80), uiY(302) - h / 2, uiS(160), h, h / 2, COLOR_THEME_FOCUS)
  lcd.drawText(LCD_W/2, uiY(302) - math.floor(textSize / 2), "OK", CENTER + BOLD + COLOR_THEME_SECONDARY3)
end
''')
    func("touch2evt", '''local function touch2evt(event, touchState)
  local function inPage() -- keep the selection on a visible row
    lineIndex = math.max(pageOffset + 1, math.min(lineIndex, pageOffset + maxLineIndex))
    while lineIndex > pageOffset + 1 and not (getField(lineIndex) or {}).name do lineIndex = lineIndex - 1 end
  end
  local function rowAt(y)
    local row = math.floor((y - UI_TOP) / UI_PITCH) + 1
    local field = y >= UI_TOP and row <= maxLineIndex and getField(pageOffset + row)
    if field and field.name then return pageOffset + row, field end
  end
  touchState = touchState or {}
  local popup = fieldPopup or elrsFlags > 0x1F
  local down = uiEdit.down

  -- EdgeTX reports a tap only for a press under 0.25 s, so follow the finger from press to release instead
  if event == EVT_TOUCH_FIRST then
    uiEdit.down = { x = touchState.x, y = touchState.y, page = pageOffset, line = lineIndex }
    if not popup and not edit then lineIndex = rowAt(touchState.y) or lineIndex end -- show the press at once
    return
  end
  if not down then return end
  if event == EVT_TOUCH_SLIDE then
    local dx, dy = touchState.x - down.x, touchState.y - down.y
    if math.max(math.abs(dx), math.abs(dy)) > 20 then down.moved = true end
    if not down.moved or popup or edit then return end
    if dx < -100 and math.abs(dx) > 3 * math.abs(dy) then
      uiEdit.down = nil
      return EVT_VIRTUAL_EXIT
    end
    local count = 0
    while getField(count + 1) do count = count + 1 end
    pageOffset = math.max(0, math.min(down.page - math.floor(dy / UI_PITCH + 0.5), count - maxLineIndex))
    inPage()
    return
  end
  if event ~= EVT_TOUCH_BREAK and event ~= EVT_TOUCH_TAP then return end
  uiEdit.down = nil
  if down.moved then return end
  local x, y = down.x, down.y

  if popup then -- only the buttons
    if y < uiY(262) or y > uiY(346) or x < uiS(150) or x > LCD_W - uiS(150) then return end
    if not fieldPopup then return EVT_VIRTUAL_ENTER end
    return fieldPopup.status == 3 and x > LCD_W/2 and EVT_VIRTUAL_ENTER or EVT_VIRTUAL_EXIT
  end
  if y < UI_TOP then
    if x > uiS(90) then return end
    if edit then return EVT_VIRTUAL_EXIT end
    fieldBackExec(fields[#fields] or {})
    return
  end

  local index, field = rowAt(y)
  if not index then return end
  if edit then
    if index ~= lineIndex then return EVT_VIRTUAL_EXIT end -- leave without saving
    if x >= uiEdit.save - 5 then return EVT_VIRTUAL_ENTER end
    if x >= uiEdit.next - 8 then return EVT_VIRTUAL_NEXT end
    if x >= uiEdit.prev - 8 and x <= uiEdit.prev + UI_STEP + 8 then return EVT_VIRTUAL_PREV end
    return
  end
  lineIndex = index
  -- Commands (Bind, WiFi...) start with the second tap, so they do not run by accident
  local again = uiEdit.tapped == field and down.line == index
  uiEdit.tapped = not again and field or nil
  if field.type == 13 and not again then return end
  return EVT_VIRTUAL_ENTER
end
''')
    a = at("        local attr = lineIndex == (pageOffset+y)\n"); b = at("      end\n    end\n  end\nend\n\nlocal function popupCompat")
    cut(a, b, '''        local display = functions[field.type+1].display
        uiRow(field, y, lineIndex == (pageOffset+y), display and display(field))
''')
    sub("      end\n    end\n  end\nend\n\nlocal function popupCompat",
        "      end\n    end\n    local count = 0\n    while getField(count + 1) do count = count + 1 end\n"
        "    uiScroll(count)\n  end\nend\n\nlocal function popupCompat")
    sub("    maxLineIndex = math.floor(((LCD_H - barHeight - textYoffset) / textSize)) - 1\n",
        "    maxLineIndex = math.floor((LCD_H - UI_TOP + UI_PITCH - UI_ROW) / UI_PITCH)\n")
    a = at('  lcd.clear()\n  local y = 0\n  lcd.drawText(2, y, "  No ExpressLRS"'); b = at("  return 0\nend\n\n-- Init")
    cut(a, b, '''  lcd.clear(COLOR_THEME_SECONDARY3)
  local left = UI_SMALL and 20 or 110
  uiBox(left, uiY(90), LCD_W - 2 * left, uiS(300), 16, COLOR_THEME_PRIMARY2)
  lcd.drawText(LCD_W/2, uiY(122), "No ExpressLRS", CENTER + MIDSIZE + COLOR_THEME_PRIMARY1)
  local msgs = {
    "Enable a CRSF Internal or External module",
    "in Model Settings.",
    "",
    "If the module is internal, also set",
    "Internal RF to CRSF in Radio Settings, Hardware.",
  }
  for i, msg in ipairs(msgs) do
    lcd.drawText(LCD_W/2, uiY(176 + i * 30), msg, CENTER + (UI_SMALL and SMLSIZE or 0) + COLOR_THEME_DISABLED)
  end

''')
    sub("    for y = 1, maxLineIndex+1 do\n", "    for y = 1, maxLineIndex do\n")
    sub("    popupCompat = popupConfirmation\n", "    popupCompat = lcd.RGB and uiPopup or popupConfirmation\n")
