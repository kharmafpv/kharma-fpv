local toolName = "TNS|Betaflight setup|TNE"
-- Modified by KHARMA FPV, December 2026: message without a telemetry protocol (GPL-3.0). Not an official Betaflight script.
chdir("/SCRIPTS/BF")

apiVersion = 0
mcuId = nil

local run = nil
local scriptsCompiled = assert(loadScript("COMPILE/scripts_compiled.lua"))()

if scriptsCompiled then
    local ok, found = pcall(assert(loadScript("protocols.lua")))
    if not ok then -- the original closes without a word
        return { run = function(event)
            lcd.clear()
            lcd.drawText(LCD_W / 2, LCD_H / 2 - 30, "No telemetry protocol", CENTER)
            lcd.drawText(LCD_W / 2, LCD_H / 2, "Turn on the ExpressLRS / CRSF module first", CENTER)
            return (event == EVT_VIRTUAL_EXIT or event == EVT_TOUCH_BREAK) and 2 or 0
        end }
    end
    protocol = found
    radio = assert(loadScript("radios.lua"))().msp
    assert(loadScript(protocol.mspTransport))()
    assert(loadScript("MSP/common.lua"))()
    features = assert(loadScript("features.lua"))()
    run = assert(loadScript("ui.lua"))()
else
    run = assert(loadScript("COMPILE/compile.lua"))()
end

return { run=run }
