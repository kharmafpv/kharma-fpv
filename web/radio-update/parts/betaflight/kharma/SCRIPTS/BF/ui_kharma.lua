-- KHARMA FPV look and touch for the color screens (800x480, 480x320, 480x272)
-- Copyright (C) 2026 KHARMA FPV. License GPL-3.0, like the Betaflight TX Lua Scripts it belongs to.
-- Added December 2026. Not an official Betaflight script. Only draws and reads the touch screen:
-- everything that is sent to the flight controller stays in ui.lua and the PAGES.
local BIG = LCD_W >= 800
local TOP, ROW, GAP, PAD, HEAD = 42, 32, 4, 8, 22
if BIG then TOP, ROW, GAP, PAD, HEAD = 64, 42, 5, 14, 30 end
local BAR = ROW + 4 * GAP -- height of the edit bar

local BG, CARD, FILL = COLOR_THEME_SECONDARY3, COLOR_THEME_PRIMARY2, COLOR_THEME_SECONDARY2
local TEXT, DIM, HOT = COLOR_THEME_PRIMARY1, COLOR_THEME_DISABLED, COLOR_THEME_FOCUS
local ON_HOT = COLOR_THEME_SECONDARY3

local K = { dirty = false }
local _, textH = lcd.sizeText("Qg")
local first = 1        -- first visible row
local lastList, lastSel -- to follow the selection only when it moves
local hits, hitCount = {}, 0
local down
local lastRowCount, lastFit = 0, 0
local rowsOf, rows, cols, colOf, labelW

local corners = {} -- anti-aliased corners: full inset and edge pixels of each line
local function corner(r)
    if corners[r] then return corners[r] end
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
    corners[r] = c
    return c
end

local function box(x, y, w, h, r, color)
    local c = corner(r)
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

local function arrow(x, y, dir, color) -- dir: 1 = right, -1 = left
    for i = 0, 1 do
        lcd.drawLine(x + i, y - 5, x + i + 5 * dir, y, SOLID, color)
        lcd.drawLine(x + i, y + 5, x + i + 5 * dir, y, SOLID, color)
    end
end

local function middle(y, h) return y + math.floor((h - textH) / 2) end

local function hit(id, x, y, w, h)
    hitCount = hitCount + 1
    local t = hits[hitCount] or {}
    t.id, t.x, t.y, t.w, t.h = id, x, y, w, h
    hits[hitCount] = t
end

-- Right aligned button in the header, returns its left edge
local function pill(id, right, text, bg, fg)
    local w = lcd.sizeText(text) + 28
    local h = TOP - 2 * PAD
    box(right - w, PAD, w, h, math.floor(h / 2), bg)
    lcd.drawText(right - w + 14, middle(PAD, h), text, fg)
    if id then hit(id, right - w - 4, 0, w + 8, TOP) end
    return right - w - 8
end

-- Starts a new screen: clears it and draws the header
local function header(title, menu)
    hitCount = 0
    lcd.clear(BG)
    local h = TOP - 2 * PAD
    box(PAD, PAD, h + 6, h, math.floor(h / 3), CARD)
    arrow(PAD + math.floor(h / 2) + 5, PAD + math.floor(h / 2), -1, TEXT)
    hit("back", 0, 0, PAD + h + 20, TOP)
    lcd.drawText(PAD + h + 20, middle(PAD, h), title, BOLD + TEXT)
    local right = LCD_W - PAD
    if menu then
        right = pill("menu", right, "Menu", FILL, TEXT)
        if K.dirty then right = pill("save", right, "Save", HOT, ON_HOT) end
    end
    if getRSSI() == 0 then
        lcd.drawText(right - 4, middle(PAD, h), "No link", RIGHT + COLOR_THEME_WARNING)
    end
end

local function rowH(row) return row.head and HEAD or ROW end

-- Moves the list so that the selected row can be seen, only after the selection moved
local function follow(list, id, sel, bottom)
    if lastList ~= id then first, lastSel, lastList = 1, nil, id end
    lastRowCount = #list
    if lastSel ~= sel * 1000 + bottom then
        lastSel = sel * 1000 + bottom
        if sel < first then first = sel end
        while first > 1 and list[first - 1].head do first = first - 1 end
        local y = TOP
        for i = first, sel do y = y + rowH(list[i]) + GAP end
        while y - GAP > bottom and first < sel do
            y = y - rowH(list[first]) - GAP
            first = first + 1
        end
    end
end

local function scrollbar(count, shown)
    lastFit = shown
    if shown >= count then return end
    local h = LCD_H - TOP - PAD
    box(LCD_W - PAD, TOP, 4, h, 2, FILL)
    box(LCD_W - PAD, TOP + math.floor(h * (first - 1) / count), 4, math.max(8, math.floor(h * shown / count)), 2, TEXT)
end

local plain = {} -- rows without headings
local function list(id, items, active, text)
    for i = #plain + 1, #items do plain[i] = { } end
    for i = #items + 1, #plain do plain[i] = nil end
    follow(plain, id, active, LCD_H - GAP)
    local x, w, y, shown = PAD, LCD_W - 2 * PAD - 8, TOP, 0
    for i = first, #items do
        if y + ROW > LCD_H then break end
        local hot = i == active
        box(x, y, w, ROW, 10, hot and HOT or CARD)
        lcd.drawText(x + 16, middle(y, ROW), text(items[i], i), hot and ON_HOT or TEXT)
        arrow(x + w - 22, y + math.floor(ROW / 2), 1, hot and ON_HOT or DIM)
        hit(i, x, y, w, ROW + GAP)
        y = y + ROW + GAP
        shown = shown + 1
    end
    scrollbar(#items, shown)
end

local function titleOf(item) return item.title end
function K.menu(files, active)
    header("Betaflight setup", true)
    list("main", files, active, titleOf)
end

local names = {
    ["save page"] = "Save this page", reload = "Read again", reboot = "Restart the flight controller",
    ["acc cal"] = "Calibrate the accelerometer", ["vtx tables"] = "Download the VTX table",
    ["board info"] = "Download the board info",
}
function K.popup(items, active, armed)
    header("Menu")
    list(items, items, active, function(item, i)
        return armed == i and "Tap again to restart" or names[item.t] or item.t
    end)
end

-- Puts the labels and fields of a page into rows. A page places them with x and y for each screen size;
-- here only their order and their columns are used.
local function build(page)
    local byY, xs = {}, {}
    rows, cols, colOf, labelW = {}, {}, {}, 0
    local function at(y)
        if not byY[y] then
            byY[y] = { y = y, labels = {}, fields = {}, head = true }
            rows[#rows + 1] = byY[y]
        end
        return byY[y]
    end
    for i, f in ipairs(page.fields) do
        if not (f.ro and f.value == "") then
            local row = at(f.y)
            row.fields[#row.fields + 1] = i
            row.head = false
            if not f.t and not xs[f.x] then
                xs[f.x] = true
                cols[#cols + 1] = f.x
            end
        end
    end
    for _, l in ipairs(page.labels) do
        local row = at(l.y)
        row.labels[#row.labels + 1] = l
        if not row.head and not xs[l.x] then labelW = math.max(labelW, (lcd.sizeText(l.t))) end
    end
    table.sort(rows, function(a, b) return a.y < b.y end)
    table.sort(cols)
    for i, x in ipairs(cols) do colOf[x] = i end
    rowsOf = page
end

local function format(f, value)
    if value == nil then return "---" end
    if f.table and f.table[value] then return f.table[value] end
    if type(value) ~= "number" then return tostring(value) end
    local scale = f.scale or 1
    return string.format(scale >= 100 and "%.2f" or scale >= 10 and "%.1f" or scale > 1 and "%.2f" or "%d",
        scale > 1 and value or math.floor(value + 0.5))
end

local function colX(i) -- middle of a column of values
    local left = PAD + 16 + labelW + 10
    local w = (LCD_W - 2 * PAD - 16 - left + PAD) / #cols
    return math.floor(left + (i - 0.5) * w), math.floor(w)
end

local function editBar(page, index, value)
    local y = LCD_H - BAR
    lcd.drawFilledRectangle(0, y - GAP, LCD_W, BAR + GAP, BG)
    box(PAD, y, LCD_W - 2 * PAD, BAR - GAP, 12, CARD)
    local by, h, w = y + GAP, BAR - 3 * GAP, BIG and 96 or 60
    local right = LCD_W - PAD - 6
    box(right - w, by, w, h, 10, HOT)
    lcd.drawText(right - math.floor(w / 2), middle(by, h), "OK", CENTER + BOLD + ON_HOT)
    hit("ok", right - w - 4, y, w + 14, BAR)
    right = right - w - 10
    box(right - w, by, w, h, 10, FILL)
    arrow(right - math.floor(w / 2) - 3, by + math.floor(h / 2), 1, TEXT)
    hit("inc", right - w - 4, y, w + 8, BAR)
    right = right - w - 10
    local vw = BIG and 130 or 84
    lcd.drawText(right - math.floor(vw / 2), middle(by, h), value, CENTER + BOLD + TEXT)
    right = right - vw - 10
    box(right - w, by, w, h, 10, FILL)
    arrow(right - math.floor(w / 2) + 2, by + math.floor(h / 2), -1, TEXT)
    hit("dec", right - w - 4, y, w + 8, BAR)
    -- name of the value: its own, or the row and the column in a table
    local f = page.fields[index]
    local name = f.t
    if not name then
        local a, b = "", ""
        for _, l in ipairs(page.labels) do
            if l.y == f.y and l.x < f.x then a = l.t end
            if l.x == f.x and l.y < f.y then b = b == "" and l.t or b .. " " .. l.t end
        end
        name = a .. " " .. b
    end
    local room = right - w - 10 - PAD - 14
    lcd.drawText(PAD + 14, middle(by, h), name, (lcd.sizeText(name) > room and SMLSIZE or 0) + DIM)
end

local values = {}
function K.page(page, current, editing)
    if rowsOf ~= page or page.fields ~= K.fields then
        build(page)
        K.fields = page.fields
    end
    header(page.title, true)
    for i, f in ipairs(page.fields) do -- in the order of the fields, like the original
        if f.value and f.upd and page.values then f.upd(page) end
        values[i] = format(f, f.value)
    end
    local sel = 1
    for r, row in ipairs(rows) do
        for _, i in ipairs(row.fields) do if i == current then sel = r end end
    end
    if #rows == 0 then return end
    local bottom = LCD_H - (editing and BAR + GAP or 0)
    follow(rows, page, sel, bottom - GAP)
    local x, w, y, shown = PAD, LCD_W - 2 * PAD - 8, TOP, 0
    for r = first, #rows do
        local row = rows[r]
        local h = rowH(row)
        if y + h > bottom then break end
        local ty = middle(y, h)
        if row.head then
            for _, l in ipairs(row.labels) do
                if colOf[l.x] then
                    lcd.drawText(colX(colOf[l.x]), ty, l.t, CENTER + DIM)
                else
                    lcd.drawText(x + 4, ty, l.t, BOLD + TEXT)
                end
            end
        else
            local f = page.fields[row.fields[1]]
            local hot = f.t and r == sel
            box(x, y, w, h, 10, hot and HOT or CARD)
            for _, l in ipairs(row.labels) do
                if colOf[l.x] then
                    lcd.drawText(colX(colOf[l.x]), ty, l.t, CENTER + DIM)
                else
                    lcd.drawText(x + 16, ty, l.t, TEXT)
                end
            end
            for _, i in ipairs(row.fields) do
                f = page.fields[i]
                if f.t then
                    lcd.drawText(x + 16, ty, f.t, hot and ON_HOT or TEXT)
                    lcd.drawText(x + w - 16, ty, values[i], RIGHT + (hot and ON_HOT or f.ro and DIM or TEXT))
                    if not editing then hit(i, x, y, w, h + GAP) end
                else
                    local cx, cw = colX(colOf[f.x])
                    local on = i == current
                    if on then
                        local bw = math.min(cw - 6, BIG and 110 or 76)
                        box(cx - math.floor(bw / 2), y + 3, bw, h - 6, 8, HOT)
                    end
                    lcd.drawText(cx, ty, values[i], CENTER + (on and ON_HOT or TEXT))
                    if not editing then hit(i, cx - math.floor(cw / 2), y, cw, h + GAP) end
                end
            end
        end
        y = y + h + GAP
        shown = shown + 1
    end
    if editing then editBar(page, current, values[current]) else scrollbar(#rows, shown) end
end

local function card(h)
    local w = BIG and 560 or 380
    local x, y = math.floor((LCD_W - w) / 2), math.floor((LCD_H + TOP - h) / 2)
    box(x, y, w, h, 16, CARD)
    return x, y, w
end

function K.message(title, text, keep) -- keep: over the page that is already there
    if not keep then header(title) else hitCount = 0 end
    local h = BIG and 120 or 80
    local _, y = card(h)
    lcd.drawText(LCD_W / 2, middle(y, h), text, CENTER + BOLD + TEXT)
end

function K.confirm(page)
    header(page.title)
    local line, bh = textH + 6, BIG and 52 or 38
    local h = #page.labels * line + bh + (BIG and 70 or 40)
    local x, y, w = card(h)
    for i, l in ipairs(page.labels) do
        lcd.drawText(LCD_W / 2, y + (BIG and 24 or 14) + (i - 1) * line, l.t, CENTER + TEXT)
    end
    local by, bw = y + h - bh - 14, math.floor((w - 48) / 2)
    box(x + 16, by, bw, bh, math.floor(bh / 2), FILL)
    lcd.drawText(x + 16 + math.floor(bw / 2), middle(by, bh), "Cancel", CENTER + BOLD + TEXT)
    hit("back", x + 16, by, bw, bh)
    box(x + 32 + bw, by, bw, bh, math.floor(bh / 2), HOT)
    lcd.drawText(x + 32 + bw + math.floor(bw / 2), middle(by, bh), "OK", CENTER + BOLD + ON_HOT)
    hit("ok", x + 32 + bw, by, bw, bh)
end

-- Follows the finger from press to release. Returns what was pressed: a row, or the name of a button.
function K.touch(event, ts)
    if event == EVT_TOUCH_FIRST and ts then
        down = { x = ts.x, y = ts.y, first = first }
    elseif event == EVT_TOUCH_SLIDE and down and ts then
        local dy = ts.y - down.y
        if math.abs(dy) > 20 or math.abs(ts.x - down.x) > 20 then down.moved = true end
        if down.moved then
            first = math.max(1, math.min(down.first - math.floor(dy / (ROW + GAP) + 0.5), lastRowCount - lastFit + 1))
        end
    elseif (event == EVT_TOUCH_BREAK or event == EVT_TOUCH_TAP) and down then
        local d = down
        down = nil
        if d.moved then return end
        for i = 1, hitCount do
            local t = hits[i]
            if d.x >= t.x and d.x < t.x + t.w and d.y >= t.y and d.y < t.y + t.h then return t.id end
        end
    end
end

return K
