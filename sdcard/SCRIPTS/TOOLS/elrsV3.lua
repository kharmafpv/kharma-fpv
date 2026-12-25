-- TNS|ExpressLRS|TNE
---- #########################################################################
---- #                                                                       #
---- # Copyright (C) OpenTX, adapted for ExpressLRS                          #
-----#                                                                       #
---- # License GPLv2: http://www.gnu.org/licenses/gpl-2.0.html               #
---- # Modified for KHARMA FPV, December 2026: new look and touch control.   #
---- # Sends the same frames as Lua r18; mixed replies are read again.       #
---- # Not an official ELRS script.                                          #
---- #                                                                       #
---- #########################################################################
local EXITVER = "-- EXIT (Lua r18) --"
local deviceId = 0xEE
local handsetId = 0xEA
local deviceName = nil
local lineIndex = 1
local pageOffset = 0
local edit = nil
local fieldPopup
local fieldTimeout = 0
local loadQ = {}
local fieldChunk = 0
local fieldData = nil
local fields = {}
local devices = {}
local goodBadPkt = ""
local elrsFlags = 0
local elrsFlagsInfo = ""
local fields_count = 0
local devicesRefreshTimeout = 50
local currentFolderId = nil
local currentFolderName = nil
local commandRunningIndicator = 1
local expectChunksRemain = -1
local deviceIsELRS_TX = nil
local linkstatTimeout = 100
local titleShowWarn = nil
local titleShowWarnTimeout = 100
local exitscript = 0

local COL1
local COL2
local maxLineIndex
local textYoffset
local textSize
local barTextSpacing

local function allocateFields()
  -- fields table is real fields, then the Other Devices item, then devices, then Exit/Back
  fields = {}
  for i=1, fields_count do
    fields[i] = { }
  end
  fields[#fields+1] = {id=fields_count+1, name="Other Devices", parent=255, type=16}
  fields[#fields+1] = {name=EXITVER, type=14}
end

local function createDeviceFields() -- put other devices in the field list
  -- move back button to the end of the list, so it will always show up at the bottom.
  fields[fields_count + #devices + 2] = fields[#fields]
  for i=1, #devices do
    local parent = (devices[i].id == deviceId) and 255 or (fields_count+1)
    fields[fields_count + 1 + i] = {id=devices[i].id, name=devices[i].name, parent=parent, type=15}
  end
end

local function reloadAllField()
  fieldTimeout = 0
  fieldChunk = 0
  fieldData = nil
  -- loadQ is actually a stack
  loadQ = {}
  for fieldId = fields_count, 1, -1 do
    loadQ[#loadQ+1] = fieldId
  end
end

local function getField(line)
  local counter = 1
  for i = 1, #fields do
    local field = fields[i]
    if currentFolderId == field.parent and not field.hidden then
      if counter < line then
        counter = counter + 1
      else
        return field
      end
    end
  end
end

local function incrField(step)
  local field = getField(lineIndex)
  local min, max = 0, 0
  if field.type <= 8 then
    min = field.min or 0
    max = field.max or 0
    step = (field.step or 1) * step
  elseif field.type == 9 then
    min = 0
    max = #field.values - 1
  end

  local newval = field.value
  if type(newval) ~= "number" then edit = nil return end -- the list changed while it loads
  repeat
    newval = newval + step
    if newval < min then
      newval = min
    elseif newval > max then
      newval = max
    end

    -- keep looping until a non-blank selection value is found
    if field.values == nil or #field.values[newval+1] ~= 0 then
      field.value = newval
      return
    end
  until (newval == min or newval == max)
end

-- Select the next or previous editable field
local function selectField(step)
  local newLineIndex = lineIndex
  local field
  repeat
    newLineIndex = newLineIndex + step
    if newLineIndex <= 0 then
      newLineIndex = #fields
    elseif newLineIndex == 1 + #fields then
      newLineIndex = 1
      pageOffset = 0
    end
    field = getField(newLineIndex)
  until newLineIndex == lineIndex or (field and field.name)
  lineIndex = newLineIndex
  if lineIndex > maxLineIndex + pageOffset then
    pageOffset = lineIndex - maxLineIndex
  elseif lineIndex <= pageOffset then
    pageOffset = lineIndex - 1
  end
end

local function fieldGetStrOrOpts(data, offset, last, isOpts)
  -- For isOpts: Split a table of byte values (string) with ; separator into a table
  -- Else just read a string until the first null byte
  local r = last or (isOpts and {})
  local opt = ''
  local vcnt = 0
  repeat
    local b = data[offset] or error("incomplete")
    offset = offset + 1

    if not last then
      if r and (b == 59 or b == 0) then -- ';'
        r[#r+1] = opt
        if opt ~= '' then
          vcnt = vcnt + 1
          opt = ''
        end
      elseif b ~= 0 then
        -- On firmwares that have constants defined for the arrow chars, use them in place of
        -- the \xc0 \xc1 chars (which are OpenTX-en)
        -- Use the table to convert the char, else use string.char if not in the table
        opt = opt .. (({
          [192] = CHAR_UP or (__opentx and __opentx.CHAR_UP),
          [193] = CHAR_DOWN or (__opentx and __opentx.CHAR_DOWN)
        })[b] or string.char(b))
      end
    end
  until b == 0

  return (r or opt), offset, vcnt, collectgarbage("collect")
end

local function getDevice(id)
  for _, device in ipairs(devices) do
    if device.id == id then
      return device
    end
  end
end

local function fieldGetValue(data, offset, size)
  local result = 0
  for i=0, size-1 do
    result = bit32.lshift(result, 8) + data[offset + i]
  end
  return result
end

local function reloadCurField()
  local field = getField(lineIndex)
  fieldTimeout = 0
  fieldChunk = 0
  fieldData = nil
  loadQ[#loadQ+1] = field.id
end

-- UINT8/INT8/UINT16/INT16 + FLOAT + TEXTSELECT
local function fieldUnsignedLoad(field, data, offset, size, unitoffset)
  field.value = fieldGetValue(data, offset, size)
  field.min = fieldGetValue(data, offset+size, size)
  field.max = fieldGetValue(data, offset+2*size, size)
  --field.default = fieldGetValue(data, offset+3*size, size)
  field.unit = fieldGetStrOrOpts(data, offset+(unitoffset or (4*size)), field.unit)
  -- Only store the size if it isn't 1 (covers most fields / selection)
  if size ~= 1 then
    field.size = size
  end
end

local function fieldUnsignedToSigned(field, size)
  local bandval = bit32.lshift(0x80, (size-1)*8)
  field.value = field.value - bit32.band(field.value, bandval) * 2
  field.min = field.min - bit32.band(field.min, bandval) * 2
  field.max = field.max - bit32.band(field.max, bandval) * 2
  --field.default = field.default - bit32.band(field.default, bandval) * 2
end

local function fieldSignedLoad(field, data, offset, size, unitoffset)
  fieldUnsignedLoad(field, data, offset, size, unitoffset)
  fieldUnsignedToSigned(field, size)
  -- signed ints are INTdicated by a negative size
  field.size = -size
end

local function fieldIntLoad(field, data, offset)
  -- Type is U8/I8/U16/I16, use that to determine the size and signedness
  local loadFn = (field.type % 2 == 0) and fieldUnsignedLoad or fieldSignedLoad
  loadFn(field, data, offset, math.floor(field.type / 2) + 1)
end

local function fieldIntSave(field)
  local value = field.value
  local size = field.size or 1
  -- Convert signed to 2s complement
  if size < 0 then
    size = -size
    if value < 0 then
      value = bit32.lshift(0x100, (size-1)*8) + value
    end
  end

  local frame = { deviceId, handsetId, field.id }
  for i = size-1, 0, -1 do
    frame[#frame + 1] = bit32.rshift(value, 8*i) % 256
  end
  crossfireTelemetryPush(0x2D, frame)
end

local function fieldIntDisplay(field, y, attr)
  return field.value .. field.unit
end

-- -- FLOAT
local function fieldFloatLoad(field, data, offset)
  fieldSignedLoad(field, data, offset, 4, 21)
  field.prec = data[offset+16]
  if field.prec > 3 then
    field.prec = 3
  end
  field.step = fieldGetValue(data, offset+17, 4)

  -- precompute the format string to preserve the precision
  field.fmt = "%." .. tostring(field.prec) .. "f" .. field.unit
  -- Convert precision to a divider
  field.prec = 10 ^ field.prec
end

local function fieldFloatDisplay(field, y, attr)
  return string.format(field.fmt, field.value / field.prec)
end

-- TEXT SELECTION
local function fieldTextSelLoad(field, data, offset)
  local vcnt
  local cached = field.nc == nil and field.values
  field.values, offset, vcnt = fieldGetStrOrOpts(data, offset, cached, true)
  -- 'Disable' the line if values only has one option in the list
  if not cached then
    field.grey = vcnt <= 1
  end
  field.value = data[offset]
  -- min max and default (offset+1 to 3) are not used on selections
  -- units never uses cache
  field.unit = fieldGetStrOrOpts(data, offset+4)
  field.nc = nil -- use cache next time
end

local function fieldTextSelDisplay_color(field)
  return (field.values[field.value+1] or "ERR") .. field.unit
end

local function fieldTextSelDisplay_bw(field, y, attr)
  lcd.drawText(COL2, y, field.values[field.value+1] or "ERR", attr)
  lcd.drawText(lcd.getLastPos(), y, field.unit, 0)
end

-- STRING
local function fieldStringLoad(field, data, offset)
  field.value, offset = fieldGetStrOrOpts(data, offset)
  if #data >= offset then
    field.maxlen = data[offset]
  end
end

local function fieldStringDisplay(field, y, attr)
  return field.value
end

local function fieldFolderOpen(field)
  currentFolderId = field.id
  currentFolderName = string.match(field.name, "^(.-)%s*%(.*%)$") or field.name

  local backFld = fields[#fields]
  backFld.name = "----BACK----"
  -- Store the lineIndex and pageOffset to return to in the backFld
  backFld.li = lineIndex
  backFld.po = pageOffset
  backFld.parent = currentFolderId
  backFld.grandParent = fields[currentFolderId].parent

  lineIndex = 1
  pageOffset = 0
end

local function fieldFolderDeviceOpen(field)
  -- crossfireTelemetryPush(0x28, { 0x00, 0xEA }) --broadcast with standard handset ID to get all node respond correctly
  -- Make sure device fields are in the folder when it opens
  createDeviceFields()
  return fieldFolderOpen(field)
end

local function fieldFolderDisplay(field,y ,attr)
end

local function fieldCommandLoad(field, data, offset)
  field.status = data[offset]
  field.timeout = data[offset+1]
  field.info = fieldGetStrOrOpts(data, offset+2)
  if field.status == 0 then
    fieldPopup = nil
  end
end

local function fieldCommandSave(field)
  reloadCurField()

  if field.status ~= nil then
    if field.status < 4 then
      field.status = 1
      crossfireTelemetryPush(0x2D, { deviceId, handsetId, field.id, field.status })
      fieldPopup = field
      fieldPopup.lastStatus = 0
      fieldTimeout = getTime() + field.timeout
    end
  end
end

local function fieldCommandDisplay(field, y, attr)
end

local function fieldBackExec(field)
  if field.grandParent then -- Back from Sub-menu
    fieldFolderOpen(fields[field.grandParent])
  elseif field.parent then
    lineIndex = field.li or 1
    pageOffset = field.po or 0

    field.name = EXITVER
    field.parent = nil
    field.li = nil
    field.po = nil
    currentFolderId = nil
    currentFolderName = nil
  else -- Executing EXIT
    exitscript = 1
  end
end

local function changeDeviceId(devId) --change to selected device ID
  local device = getDevice(devId)
  if deviceId == devId and fields_count == device.fldcnt then return end

  deviceId = devId
  elrsFlags = 0
  currentFolderId = nil
  currentFolderName = nil
  deviceName = device.name
  fields_count = device.fldcnt
  deviceIsELRS_TX = device.isElrs and devId == 0xEE or nil -- ELRS and ID is TX module

  allocateFields()
  reloadAllField()
end

local function fieldDeviceIdSelect(field)
  return changeDeviceId(field.id)
end

local function parseDeviceInfoMessage(data)
  local id = data[2]
  local newName, offset = fieldGetStrOrOpts(data, 3)
  local device = getDevice(id)
  if device == nil then
    device = { id = id }
    devices[#devices + 1] = device
  end
  device.name = newName
  device.fldcnt = data[offset + 12]
  device.isElrs = fieldGetValue(data, offset, 4) == 0x454C5253 -- SerialNumber = 'E L R S'

  if deviceId == id then
    changeDeviceId(id)
  end
  -- DeviceList change while in Other Devices, refresh list
  if currentFolderId == fields_count + 1 then
    createDeviceFields()
  end
end

local functions = {
  { load=fieldIntLoad, save=fieldIntSave, display=fieldIntDisplay }, --1 UINT8(0)
  { load=fieldIntLoad, save=fieldIntSave, display=fieldIntDisplay }, --2 INT8(1)
  { load=fieldIntLoad, save=fieldIntSave, display=fieldIntDisplay }, --3 UINT16(2)
  { load=fieldIntLoad, save=fieldIntSave, display=fieldIntDisplay }, --4 INT16(3)
  nil,
  nil,
  nil,
  nil,
  { load=fieldFloatLoad, save=fieldIntSave, display=fieldFloatDisplay },  --9 FLOAT(8)
  { load=fieldTextSelLoad, save=fieldIntSave, display=nil }, --10 SELECT(9)
  { load=fieldStringLoad, save=nil, display=fieldStringDisplay }, --11 STRING(10) editing NOTIMPL
  { load=nil, save=fieldFolderOpen, display=fieldFolderDisplay }, --12 FOLDER(11)
  { load=fieldStringLoad, save=nil, display=fieldStringDisplay }, --13 INFO(12)
  { load=fieldCommandLoad, save=fieldCommandSave, display=fieldCommandDisplay }, --14 COMMAND(13)
  { load=nil, save=fieldBackExec, display=fieldCommandDisplay }, --15 back/exit(14)
  { load=nil, save=fieldDeviceIdSelect, display=fieldCommandDisplay }, --16 device(15)
  { load=nil, save=fieldFolderDeviceOpen, display=fieldFolderDisplay }, --17 deviceFOLDER(16)
}

local function parseParameterInfoMessage(data)
  local fieldId = (fieldPopup and fieldPopup.id) or loadQ[#loadQ]
  if data[2] ~= deviceId or data[3] ~= fieldId then
    fieldData = nil
    fieldChunk = 0
    return
  end
  local field = fields[fieldId]
  local chunksRemain = data[4]
  -- If no field or the chunksremain changed when we have data, don't continue
  if not field or (fieldData and chunksRemain ~= expectChunksRemain) then
    return
  end

  local offset
  -- If data is chunked, copy it to persistent buffer
  if chunksRemain > 0 or fieldChunk > 0 then
    fieldData = fieldData or {}
    for i=5, #data do
      fieldData[#fieldData + 1] = data[i]
      data[i] = nil
    end
    offset = 1
  else
    -- All data arrived in one chunk, operate directly on data
    fieldData = data
    offset = 5
  end

  if chunksRemain > 0 then
    fieldChunk = fieldChunk + 1
    expectChunksRemain = chunksRemain - 1
  else
    -- Field data stream is now complete, process into a field
    loadQ[#loadQ] = nil

    if #fieldData > (offset + 2) then
      field.id = fieldId
      field.parent = (fieldData[offset] ~= 0) and fieldData[offset] or nil
      field.type = bit32.band(fieldData[offset+1], 0x7f)
      field.hidden = bit32.btest(fieldData[offset+1], 0x80) or nil
      field.name, offset = fieldGetStrOrOpts(fieldData, offset+2, field.name)
      if functions[field.type+1].load then
        functions[field.type+1].load(field, fieldData, offset)
      end
      if field.min == 0 then field.min = nil end
      if field.max == 0 then field.max = nil end
    end

    fieldChunk = 0
    fieldData = nil

    -- Return value is if the screen should be updated
    -- If deviceId is TX module, then the Bad/Good drives the update; for other
    -- devices update each new item. and always update when the queue empties
    return deviceId ~= 0xEE or #loadQ == 0
  end
end

-- Read an incomplete or mixed reply again instead of stopping the script
local parseReply = parseParameterInfoMessage
local function parseParameterInfoMessage(data)
  local id = (fieldPopup and fieldPopup.id) or loadQ[#loadQ]
  local field = fields[id]
  local parent, hidden
  if field then parent, hidden = field.parent, field.hidden end
  local ok, redraw = pcall(parseReply, data)
  if ok then return redraw end
  fieldData, fieldChunk = nil, 0
  if fieldPopup then return end -- its state is asked for again
  if not field then return end
  field.parent, field.hidden = parent, hidden
  if edit and getField(lineIndex) == field then edit = nil end
  field.name, field.values, field.nc = nil, nil, true
  field.retry = (field.retry or 0) + 1
  if field.retry < 10 then loadQ[#loadQ+1] = id end
end

local function parseElrsInfoMessage(data)
  if data[2] ~= deviceId then
    fieldData = nil
    fieldChunk = 0
    return
  end

  local badPkt = data[3]
  local goodPkt = (data[4]*256) + data[5]
  local newFlags = data[6]
  -- If flags are changing, reset the warning timeout to display/hide message immediately
  if newFlags ~= elrsFlags then
    elrsFlags = newFlags
    titleShowWarnTimeout = 0
  end
  elrsFlagsInfo = fieldGetStrOrOpts(data, 7)

  local state = (bit32.btest(elrsFlags, 1) and "C") or "-"
  goodBadPkt = string.format("%u/%u   %s", badPkt, goodPkt, state)
end

local function parseElrsV1Message(data)
  if (data[1] ~= 0xEA) or (data[2] ~= 0xEE) then
    return
  end

  -- local badPkt = data[9]
  -- local goodPkt = (data[10]*256) + data[11]
  -- goodBadPkt = string.format("%u/%u   X", badPkt, goodPkt)
  fieldPopup = {id = 0, status = 2, timeout = 0xFF, info = "ERROR: 1.x firmware"}
  fieldTimeout = getTime() + 0xFFFF
end

local function refreshNext(skipPush)
  local command, data, forceRedraw
  repeat
    command, data = crossfireTelemetryPop()
    if command == 0x29 then
      parseDeviceInfoMessage(data)
    elseif command == 0x2B then
      if parseParameterInfoMessage(data) then
        forceRedraw = true
      end
      if #loadQ > 0 then
        fieldTimeout = 0 -- request next chunk immediately
      elseif fieldPopup then
        fieldTimeout = getTime() + fieldPopup.timeout
      end
    elseif command == 0x2D then
      parseElrsV1Message(data)
    elseif command == 0x2E then
      parseElrsInfoMessage(data)
      forceRedraw = true
    end
  until command == nil

  -- Don't even bother with return value, skipPush implies redraw
  if skipPush then return end

  local time = getTime()
  if fieldPopup then
    if time > fieldTimeout and fieldPopup.status ~= 3 then
      crossfireTelemetryPush(0x2D, { deviceId, handsetId, fieldPopup.id, 6 }) -- lcsQuery
      fieldTimeout = time + fieldPopup.timeout
    end
  elseif time > devicesRefreshTimeout and #devices == 0 then
    forceRedraw = true -- handles initial screen draw
    devicesRefreshTimeout = time + 100 -- 1s
    crossfireTelemetryPush(0x28, { 0x00, 0xEA })
  elseif time > linkstatTimeout then
    if deviceIsELRS_TX then
      crossfireTelemetryPush(0x2D, { deviceId, handsetId, 0x0, 0x0 }) --request linkstat
    else
      goodBadPkt = ""
    end
    linkstatTimeout = time + 100
  elseif time > fieldTimeout and fields_count ~= 0 then
    if #loadQ > 0 then
      crossfireTelemetryPush(0x2C, { deviceId, handsetId, loadQ[#loadQ], fieldChunk })
      fieldTimeout = time + (deviceIsELRS_TX and 50 or 500) -- 0.5s for local / 5s for remote devices
    end
  end

  if time > titleShowWarnTimeout then
    -- if elrsFlags bit set is bit higher than bit 0 and bit 1, it is warning flags
    titleShowWarn = (elrsFlags > 3 and not titleShowWarn) or nil
    titleShowWarnTimeout = time + 100
    forceRedraw = true
  end

  return forceRedraw
end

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

local lcd_title -- holds function that is color/bw version
local function lcd_title_color()
  lcd.clear(COLOR_THEME_SECONDARY3)
  local ty = math.floor((UI_TOP - 8 - textSize) / 2)
  local tx = UI_PAD + uiS(56)
  uiBox(UI_PAD, uiS(8), uiS(44), uiS(40), uiS(12), COLOR_THEME_PRIMARY2) -- back, or exit in the first list
  uiArrow(UI_PAD + uiS(24), uiS(28), -1, COLOR_THEME_PRIMARY1)
  if titleShowWarn then
    lcd.drawText(tx, ty, elrsFlagsInfo, BOLD + COLOR_THEME_WARNING)
  else
    lcd.drawText(tx, ty, currentFolderName or deviceName or "", BOLD + COLOR_THEME_PRIMARY1)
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

local function lcd_title_bw()
  lcd.clear()
  -- B&W screen
  local barHeight = 9
  if not titleShowWarn then
    lcd.drawText(LCD_W - 1, 1, goodBadPkt, RIGHT)
    lcd.drawLine(LCD_W - 10, 0, LCD_W - 10, barHeight-1, SOLID, INVERS)
  end

  if #loadQ > 0 and fields_count > 0 then
    lcd.drawFilledRectangle(COL2, 0, LCD_W, barHeight, GREY_DEFAULT)
    lcd.drawGauge(0, 0, COL2, barHeight, fields_count - #loadQ, fields_count, 0)
  else
    lcd.drawFilledRectangle(0, 0, LCD_W, barHeight, GREY_DEFAULT)
    if titleShowWarn then
      lcd.drawText(COL1, 1, elrsFlagsInfo, INVERS)
    else
      -- Due to space, show the folder name, or if top level, deviceName
      lcd.drawText(COL1, 1, currentFolderName or deviceName, INVERS)
    end
  end
end

local function lcd_warn()
  local h = UI_SMALL and 38 or 48
  uiBox(uiS(150), uiY(130), LCD_W - 2 * uiS(150), uiS(220), 16, COLOR_THEME_PRIMARY2)
  lcd.drawText(LCD_W/2, uiY(154), "Error", CENTER + BOLD + COLOR_THEME_WARNING)
  lcd.drawText(LCD_W/2, uiY(204), elrsFlagsInfo, CENTER + COLOR_THEME_PRIMARY1)
  uiBox(LCD_W/2 - uiS(80), uiY(302) - h / 2, uiS(160), h, h / 2, COLOR_THEME_FOCUS)
  lcd.drawText(LCD_W/2, uiY(302) - math.floor(textSize / 2), "OK", CENTER + BOLD + COLOR_THEME_SECONDARY3)
end

local function reloadRelatedFields(field)
  local loading = loadQ[#loadQ]
  -- Reload the parent folder to update the description
  if field.parent then
    loadQ[#loadQ+1] = field.parent
    fields[field.parent].name = nil
  end

  -- Reload all editable fields at the same level as well as the parent item
  for fieldId = fields_count, 1, -1 do
    -- Skip this field, will be added to end
    local fldTest = fields[fieldId]
    local fldType = fldTest.type or 99 -- type could be nil if still loading
    if fieldId ~= field.id
      and fldTest.parent == field.parent
      and (fldType < 11 or fldType == 12 or fldType == 13) then -- ignores FOLDER/devices/EXIT
      fldTest.nc = true -- "no cache" the options
      loadQ[#loadQ+1] = fieldId
    end
  end

  -- Reload this field
  if loading ~= field.id then fieldData, fieldChunk = nil, 0 end
  loadQ[#loadQ+1] = field.id
  -- with a short delay to allow the module EEPROM to commit
  fieldTimeout = getTime() + 20
  -- Also push the next bad/good update further out
  linkstatTimeout = fieldTimeout + 100
end

local function handleDevicePageEvent(event)
  if #fields == 0 then --if there is no field yet
    return
  else
    if fields[#fields].name == nil then --if back button is not assigned yet, means there is no field yet.
      return
    end
  end

  if event == EVT_VIRTUAL_EXIT then -- Cancel edit / go up a folder / reload all
    if edit then
      edit = nil
      reloadCurField()
    else
      if currentFolderId == nil and #loadQ == 0 then -- only do reload if we're in the root folder and finished loading
        if deviceId ~= 0xEE then
          changeDeviceId(0xEE)
        else
          reloadAllField()
        end
        crossfireTelemetryPush(0x28, { 0x00, 0xEA })
      else
        fieldBackExec(fields[#fields])
      end
    end
  elseif event == EVT_VIRTUAL_ENTER then -- toggle editing/selecting current field
    if elrsFlags > 0x1F then
      elrsFlags = 0
      crossfireTelemetryPush(0x2D, { deviceId, handsetId, 0x2E, 0x00 })
    else
      local field = getField(lineIndex)
      if field and field.name then
        -- Editable fields
        if not field.grey and field.type < 10 then
          edit = not edit
          if not edit then
            reloadRelatedFields(field)
          end
        end
        if not edit then
          if functions[field.type+1].save then
            functions[field.type+1].save(field)
          end
        end
      end
    end
  elseif edit then
    if event == EVT_VIRTUAL_NEXT then
      incrField(1)
    elseif event == EVT_VIRTUAL_PREV then
      incrField(-1)
    end
  else
    if event == EVT_VIRTUAL_NEXT then
      selectField(1)
    elseif event == EVT_VIRTUAL_PREV then
      selectField(-1)
    end
  end
end

-- Main
local function runDevicePage(event)
  handleDevicePageEvent(event)

  lcd_title()

  if #devices > 1 then -- show other device folder
    fields[fields_count+1].parent = nil
  end
  if elrsFlags > 0x1F then
    lcd_warn()
  else
    for y = 1, maxLineIndex do
      local field = getField(pageOffset+y)
      if not field then
        break
      elseif field.name ~= nil then
        local display = functions[field.type+1].display
        uiRow(field, y, lineIndex == (pageOffset+y), display and display(field))
      end
    end
    local count = 0
    while getField(count + 1) do count = count + 1 end
    uiScroll(count)
  end
end

local function popupCompat(t, m, e)
  -- Only use 2 of 3 arguments for older platforms
  return popupConfirmation(t, e)
end

local function runPopupPage(event)
  if event == EVT_VIRTUAL_EXIT then
    crossfireTelemetryPush(0x2D, { deviceId, handsetId, fieldPopup.id, 5 }) -- lcsCancel
    fieldTimeout = getTime() + 200 -- 2s
  end

  if fieldPopup.status == 0 and fieldPopup.lastStatus ~= 0 then -- stopped
      popupCompat(fieldPopup.info, "Stopped!", event)
      reloadAllField()
      fieldPopup = nil
  elseif fieldPopup.status == 3 then -- confirmation required
    local result = popupCompat(fieldPopup.info, "PRESS [OK] to confirm", event)
    fieldPopup.lastStatus = fieldPopup.status
    if result == "OK" then
      crossfireTelemetryPush(0x2D, { deviceId, handsetId, fieldPopup.id, 4 }) -- lcsConfirmed
      fieldTimeout = getTime() + fieldPopup.timeout -- we are expecting an immediate response
      fieldPopup.status = 4
    elseif result == "CANCEL" then
      fieldPopup = nil
    end
  elseif fieldPopup.status == 2 then -- running
    if fieldChunk == 0 then
      commandRunningIndicator = (commandRunningIndicator % 4) + 1
    end
    local result = popupCompat(fieldPopup.info .. " [" .. string.sub("|/-\\", commandRunningIndicator, commandRunningIndicator) .. "]", "Press [RTN] to exit", event)
    fieldPopup.lastStatus = fieldPopup.status
    if result == "CANCEL" then
      crossfireTelemetryPush(0x2D, { deviceId, handsetId, fieldPopup.id, 5 }) -- lcsCancel
      fieldTimeout = getTime() + fieldPopup.timeout -- we are expecting an immediate response
      fieldPopup = nil
    end
  end
end

local function touch2evt(event, touchState)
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

local function setLCDvar()
  -- Set the title function depending on if LCD is color, and free the other function and
  -- set textselection unit function, use GetLastPost or sizeText
  if (lcd.RGB ~= nil) then
    lcd_title = lcd_title_color
    functions[10].display = fieldTextSelDisplay_color
  else
    lcd_title = lcd_title_bw
    functions[10].display = fieldTextSelDisplay_bw
    touch2evt = nil
  end
  lcd_title_color = nil
  lcd_title_bw = nil
  fieldTextSelDisplay_bw = nil
  fieldTextSelDisplay_color = nil
  -- Determine if popupConfirmation takes 3 arguments or 2
  -- if pcall(popupConfirmation, "", "", EVT_VIRTUAL_EXIT) then
  -- major 1 is assumed to be FreedomTX
  local _, _, major = getVersion()
  if major ~= 1 then
    popupCompat = lcd.RGB and uiPopup or popupConfirmation
  end

  if (lcd.RGB ~= nil) then
    local ver, radio, maj, minor, rev, osname = getVersion()

    if osname ~= nil and osname == "EdgeTX" then
      textWidth, textSize = lcd.sizeText("Qg") -- determine standard font height for EdgeTX
    else
      textSize = 21                            -- use this for OpenTX
    end

    COL1 = 3
    COL2 = LCD_W/2
    barTextSpacing = 4
    barHeight = textSize + barTextSpacing + barTextSpacing
    textYoffset = 2 * barTextSpacing + 2
    maxLineIndex = math.floor((LCD_H - UI_TOP + UI_PITCH - UI_ROW) / UI_PITCH)
  else
    if LCD_W == 212 then
      COL2 = 110
    else
      COL2 = 70
    end
    if LCD_H == 96 then
      maxLineIndex = 9
    else
      maxLineIndex = 6
    end
    COL1 = 0
    textYoffset = 3
    textSize = 8
  end
end

local function setMock()
  -- Setup fields to display if running in Simulator
  local _, rv = getVersion()
  if string.sub(rv, -5) ~= "-simu" then return end
  local mock = loadScript("mockup/elrsmock.lua")
  if mock == nil then return end
  fields, goodBadPkt, deviceName = mock()
  fields_count = #fields - 1
  loadQ = { fields_count }
  deviceIsELRS_TX = true
end

local function checkCrsfModule()
  -- Loop through the modules and look for one set to CRSF (5)
  for modIdx = 0, 1 do
    local mod = model.getModule(modIdx)
    if mod and (mod.Type == nil or mod.Type == 5) then
      -- CRSF found, put module type in Loading message
      local modDescrip = (mod.Type == nil) and " awaiting" or (modIdx == 0) and " Internal" or " External"
      -- Prefix with "Lua rXXX" from between EXITVER parens
      deviceName = string.match(EXITVER, "%((.*)%)") .. modDescrip .. " TX..."
      checkCrsfModule = nil
      return 0
    end
  end

  -- No CRSF module found, save an error message for run()
  lcd.clear(COLOR_THEME_SECONDARY3)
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

  return 0
end

-- Init
local function init()
  setLCDvar()
  setMock()
  setLCDvar = nil
  setMock = nil
end

-- Main
local function run(event, touchState)
  if event == nil then return 2 end
  if checkCrsfModule then return checkCrsfModule() end

  event = (touch2evt and touch2evt(event, touchState)) or event
  -- If ENTER pressed, skip any pushing this loop to reserve queue for the save command
  local forceRedraw = refreshNext(event == EVT_VIRTUAL_ENTER)

  if fieldPopup ~= nil then
    runPopupPage(event)
  elseif event ~= 0 or forceRedraw or edit then
    runDevicePage(event)
  end

  return exitscript
end

return { init=init, run=run }
