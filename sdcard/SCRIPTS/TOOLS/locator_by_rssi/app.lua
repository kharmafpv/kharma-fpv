---- TNS|Model Locator by RSSI|TNE
---- #########################################################################
---- #                                                                       #
---- # Telemetry Widget script for FrSky Horus/Radio Master TX16s            #
---- # Copyright (C) EdgeTX                                                  #
-----#                                                                       #
---- # License GPLv2: http://www.gnu.org/licenses/gpl-2.0.html               #
---- #                                                                       #
---- # This program is free software; you can redistribute it and/or modify  #
---- # it under the terms of the GNU General Public License version 2 as     #
---- # published by the Free Software Foundation.                            #
---- #                                                                       #
---- # This program is distributed in the hope that it will be useful        #
---- # but WITHOUT ANY WARRANTY; without even the implied warranty of        #
---- # MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the         #
---- # GNU General Public License for more details.                          #
---- #                                                                       #
---- #########################################################################

-- Model Locator by RSSI
-- Offer Shmuely (based on code from Scott Bauer 6/21/2015)
-- Date: 2022-2026
local app_ver = "1.12"

-- This widget help to find a lost/crashed model based on the RSSI (if still available)
-- The widget produce audio representation (vario-meter style) of the RSSI from the lost model
-- The widget also  display the RSSI in a visible colorized bar (0-100%)

-- There are two way to use it
-- 1. The simple way:
--    walk toward the quad/plane that crashed,
--    as you get closer to your model the beeps will become more frequent with higher pitch (and a visual bar graph as well)
--    until you get close enough to find it visually

-- 2. the more accurate way:
--    turn the antenna straight away (i.e. to point from you, straight away)
--    try to find the weakest signal! (not the highest), i.e. the lowest RSSI you can find, this is the direction to the model.
--    now walk to the side (not toward the model), find again the weakest signal, this is also the direction to your model
--    triangulate the two lines, and it will be :-)

local delayMillis = 100
local targetTXPower1 = 10
local targetTXPower2 = 25
local nextPlayTime = getTime()

local script_folder = "/SCRIPTS/TOOLS/locator_by_rssi"

local signalValue, signalMin, signalMax, txPower
local signalPercent = 0
local signalPercentColor = GREY
local is_elrs = false
local is_beep = true
local useHaptic = false

local SIGNAL_NONE = 1
local SIGNAL_RSSI = 2
local SIGNAL_1RSS = 3
local SIGNAL_2RSS = 4
local signalType = SIGNAL_NONE


-- better font size names
local FS={FONT_38=XXLSIZE,FONT_16=DBLSIZE,FONT_12=MIDSIZE,FONT_8=0,FONT_6=SMLSIZE}
local lvSCALE = lvgl.LCD_SCALE or 1
local is800 = (LCD_W==800)

--------------------------------------------------------------
local function log(fmt, ...)
    -- print("[locator] ".. string.format(fmt, ...))
end
--------------------------------------------------------------

-- This function returns green at gvalue, red at rvalue and graduate in between
local function getRangeColor(value, red_value, green_value)
    local r,g
    local range = math.abs(green_value - red_value)
    if range == 0 then
        return lcd.RGB(0, 0xdf, 0)
    end
    if value == nil then
        return lcd.RGB(0, 0xdf, 0)
    end

    if green_value > red_value then
        if value > green_value then
            return lcd.RGB(0, 0xdf, 0)
        end
        if value < red_value then
            return lcd.RGB(0xdf, 0, 0)
        end
        g = math.floor(0xdf * (value - red_value) / range)
        r = 0xdf - g
        return lcd.RGB(r, g, 0)
    else
        if value > green_value then
            return lcd.RGB(0, 0xdf, 0)
        end
        if value < red_value then
            return lcd.RGB(0xdf, 0, 0)
        end
        r = math.floor(0xdf * (value - green_value) / range)
        g = 0xdf - r
        return lcd.RGB(r, g, 0)
    end
end

local function detectSignalType()
    -- try regular Frsky RSSI
    local fieldinfoRssi = getFieldInfo("RSSI")
    if fieldinfoRssi ~= nil then
        signalType = SIGNAL_RSSI
        return
    end

    -- try expressLRS

    -- try to get transmitter power
    local txPowerFieldTpwr = getFieldInfo("TPWR")
    if txPowerFieldTpwr == nil  then
        signalType = SIGNAL_NONE
        return
    end

    local fieldinfo1 = getFieldInfo("1RSS")
    if fieldinfo1 ~= nil then
        signalType = SIGNAL_1RSS
        return
    end

    local fieldinfo2 = getFieldInfo("2RSS")
    if fieldinfo2 ~= nil then
        signalType = SIGNAL_2RSS
        return
    end

    signalType = SIGNAL_NONE -- no signal
    return
end


local function updateSignalValues()
    if signalType == SIGNAL_NONE then
        signalValue = 1
        detectSignalType()
    end

    if signalType == SIGNAL_NONE then
        is_elrs = false
        signalValue = nil
        signalMin = 0
        signalMax = 0
        txPower = nil
        return
    end

    -- Frsky RSSI
    if signalType == SIGNAL_RSSI then
        local fieldinfo = getFieldInfo("RSSI")
        is_elrs = false
        signalMin = 0
        signalMax = 100
        txPower = nil
        if fieldinfo then
            local v = getValue("RSSI")
            log("RSSI: " .. v)
            signalValue = v
        else
            signalValue = 0
        end
        return
    end

    -- expressLRS
    is_elrs = true
    signalMin = -115
    signalMax = -20

    -- try to get transmitter power
    local txPowerField = getFieldInfo("TPWR")
    if txPowerField then
        txPower = getValue("TPWR")
    else
        txPower = nil
    end

    local fieldinfo = nil
    local v = nil
    if signalType == SIGNAL_1RSS then
        v = getValue("1RSS")
        log("1RSS: " .. v)
    end

    if signalType == SIGNAL_2RSS then
        v = getValue("2RSS")
        log("2RSS: " .. v)
    end

    if v == 0 or v == nil then
        v = signalMin
    end

    signalValue = v
    signalValue = math.max(signalValue, signalMin)
    signalValue = math.min(signalValue, signalMax)
    return

end

-- Screen design changed by KHARMA FPV, 2026-12-25: EdgeTX theme colors, rounded cards.
-- The signal, beep and haptic code is unchanged.
local function build_ui()
    local BG, CARD, TRACK = COLOR_THEME_SECONDARY3, COLOR_THEME_PRIMARY2, COLOR_THEME_SECONDARY2
    local TEXT, DIM, ALERT = COLOR_THEME_PRIMARY1, COLOR_THEME_DISABLED, COLOR_THEME_WARNING
    -- laid out for 800x480; the boxes must not overlap the controls, or they take the touches
    local function X(n) return math.floor(n * LCD_W / 800) end
    local function Y(n) return math.floor(n * LCD_H / 480) end

    local TOGGLE_X = is800 and 300 or X(372) - 52 -- a toggle is 52 wide on small screens

    local function hasSignal() return getRSSI() ~= 0 end
    local function noSignal() return getRSSI() == 0 end
    local function card(x, y, w, h)
        return {type="rectangle", x=X(x), y=Y(y), w=X(w), h=Y(h), color=CARD, filled=true, rounded=X(20)}
    end
    local function row(y, text)
        return {type="label", x=X(36), y=Y(y), text=text, color=TEXT, font=FS.FONT_8}
    end
    local function value(y, fn)
        return {type="label", x=X(200), y=Y(y), w=X(164), align=RIGHT, text=fn, color=TEXT, font=FS.FONT_8 + BOLD}
    end

    -- 480x272: more room between the switches
    local S = LCD_H < 300 and 1 or 0

    lvgl.clear()
    lvgl.build({
        {type="rectangle", x=0, y=0, w=LCD_W, h=LCD_H, color=BG, filled=true},
        {type="label", x=X(16), y=Y(20), text="Model Locator", color=TEXT, font=FS.FONT_8 + BOLD},
        {type="label", x=X(600), y=Y(22), w=X(180), align=RIGHT, text="v" .. app_ver, color=DIM, font=FS.FONT_6},

        -- signal exist
        {type="box", x=0, y=0, w=LCD_W, h=LCD_H, visible=hasSignal,
            children={
                -- settings
                card(16, 64, 372, 196 + 16*S),
                row(88, "Signal"),
                {type="choice", x=X(168), y=Y(80), w=X(204), title="Signal",
                    values={"Auto detect", "FrSky RSSI", "ELRS antenna 1", "ELRS antenna 2"},
                    get=function() return signalType end,
                    set=function(i)
                        signalType = i
                        is_elrs = (signalType == 3 or signalType == 4) and true or false
                    end,
                },
                row(148 + 7*S, "Beep"),
                {type="toggle", x=TOGGLE_X, y=Y(140 + 7*S),
                    get=(function() return is_beep end),
                    set=(function(val) is_beep = (val==1) end)
                },
                row(208 + 14*S, "Haptic"),
                {type="toggle", x=TOGGLE_X, y=Y(200 + 14*S),
                    get=(function() return useHaptic end),
                    set=(function(val) useHaptic = (val==1) end)
                },

                -- values
                card(16, 276 + 14*S, 372, 188 - 14*S),
                row(296 + 8*S, "Raw value"),
                value(296 + 8*S, function() return string.format("%s dB", signalValue) end),
                {type="box", x=0, y=Y(328 + 4*S), w=X(388), h=Y(48), visible=function() return is_elrs==true end,
                    children={
                        row(8, "TX power"),
                        value(8, function()
                            if txPower == nil then
                                txPower = "N/A "
                            end
                            return string.format("%s mW", txPower)
                        end),
                    },
                },
                {type="box", x=0, y=Y(376 - 2*S), w=X(388), h=Y(80),
                    children={
                        {type="label", x=X(36), y=Y(8), text="Set TX power to 25 mW", color=ALERT, font=FS.FONT_8},
                        {type="label", x=X(36), y=Y(40), text="Turn dynamic power off", color=ALERT, font=FS.FONT_8},
                    },
                    visible=function()
                        return is_elrs==true and txPower ~= targetTXPower1 and txPower ~= targetTXPower2
                    end,
                },

                -- gauge
                card(404, 64, 380, 400),
                {type="arc", x=X(594), y=Y(272), radius=X(150), thickness=X(26),
                    startAngle=120, endAngle=function() return 120+(300*signalPercent/100) end, opacity=255,
                    bgStartAngle=120, bgEndAngle=60, bgColor=TRACK, bgOpacity=255,
                    color=COLOR_THEME_FOCUS,
                    rounded=true
                },
                {type="label", x=X(494), y=Y(214), w=X(200), align=CENTER, color=TEXT, font=FS.FONT_38,
                    text=function() return signalPercent end,
                },
                {type="label", x=X(494), y=Y(322) + (LCD_H < 300 and 6 or 0), w=X(200), align=CENTER, color=DIM, font=FS.FONT_8, text="% signal"},
            },
        },

        -- no signal
        {type="box", x=0, y=0, w=LCD_W, h=LCD_H, visible=noSignal,
            children={
                card(16, 64, 768, 400),
                {type="arc", x=X(400), y=Y(196), radius=X(64), thickness=X(12),
                    startAngle=120, endAngle=120, opacity=0,
                    bgStartAngle=120, bgEndAngle=60, bgColor=TRACK, bgOpacity=255, color=TRACK},
                {type="label", x=X(300), y=Y(172), w=X(200), align=CENTER, text="--", color=DIM, font=FS.FONT_12},
                {type="label", x=X(16), y=Y(296), w=X(768), align=CENTER, text="No signal", color=ALERT, font=FS.FONT_12},
                {type="label", x=X(16), y=Y(352), w=X(768), align=CENTER, text="Waiting for RSSI, 1RSS or 2RSS", color=DIM, font=FS.FONT_8},
            },
        },
    })

    return 0
end

-- init_func is called once when model is loaded
local function init()
    log("init()")
    build_ui()
    return 0
end


local function main(event, touchState)

    updateSignalValues()

    log("signalValue: %s, signalMin: %s, signalMax: %s, txPower: %s", signalValue, signalMin, signalMax, txPower)
    -- log("getRSSI(): %s", getRSSI())

    if signalValue == nil or signalMax == signalMin then
        signalPercent = 0
    else
        signalPercent = math.floor(100 * ((signalValue - signalMin) / (signalMax - signalMin)))
    end
    signalPercentColor = getRangeColor(signalPercent, 0, 100)
    log("signalPercent: %s, signalPercentColor: %s", signalPercent, signalPercentColor)
    -- log("signalValue: %s, signalMin: %s, signalMax: %s, txPower: %s, line1: %s", signalValue, signalMin, signalMax, txPower, line1)
    -- -- log(signalValue)

    -- beep
    if getRSSI() ~= 0 and getTime() >= nextPlayTime then
        log("is_beep: %s, useHaptic: %s", is_beep, useHaptic)
        if is_beep == true then
            playFile(script_folder .. "/locator.wav")
        end
        if useHaptic == true then
            playHaptic(7, 0, 1)
        end
        nextPlayTime = getTime() + delayMillis - signalPercent
    end

    return 0
end

return { init=init, run=main }

