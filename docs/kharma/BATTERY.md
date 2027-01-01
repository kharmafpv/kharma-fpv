# Battery and signal

**English** | [한국어](BATTERY.ko.md) | [Guide contents](GUIDE.md)

The aircraft battery, the signal and the radio battery are shown in green, yellow and red. The battery type sets the voltages where the color changes.

- [Colors](#colors)
- [Open the settings](#open-the-settings)
- [Battery type](#battery-type)
- [Signal](#signal)
- [Voice alerts](#voice-alerts)
- [Radio battery](#radio-battery)

![Normal, low and critical](images/battery/levels.png)

## Colors

| Color | Aircraft battery | Signal | Radio battery |
|---|---|---|---|
| Green | Normal | Normal | Normal |
| Yellow | `Low`: at or below *Low* | `Weak`: at or below *Low* | Up to 0.3 V above *Radio battery low* |
| Red | `Very low`: at or below *Critical* | `Very weak`: at or below *Critical* | At or below *Radio battery low* |

The colors are used for the bars of Glance, the signal and battery icons of the top bar and the radio voltage. The large numbers turn red only at the critical level.

## Open the settings

**MDL** button › **Telemetry** tab (antenna icon) › **Battery and signal**

![Button on the Telemetry page, and the settings](images/battery/settings.png)

The aircraft battery, signal and voice alerts are saved **for each model**. The radio battery is one setting for the whole radio.

## Battery type

| Battery type | Full | Low | Critical |
|---|---|---|---|
| **LiPo** (default) | 4.20 V | 3.50 V | 3.30 V |
| **LiHV** | 4.35 V | 3.50 V | 3.30 V |
| **Li-ion** | 4.20 V | 3.20 V | 3.00 V |
| **Custom** | Your value | Your value | Your value |

- The values are for one cell. If you change one, the type becomes **Custom**.
- **Cells:** `Auto` finds the number of cells from the voltage when the battery is connected. Set the number yourself if you often connect batteries that are not full.

## Signal

The defaults are 70% for *Low* and 50% for *Critical*. They apply to the `RQly` sensor (link quality in %). Receivers without it use the RSSI alarm
values of the Telemetry page.

## Voice alerts

*Voice alerts* is **off by default**. When it is on:

| State | Alert |
|---|---|
| Aircraft battery at or below *Low* for more than 3 seconds | Warning sound and voltage every 30 seconds |
| Aircraft battery at or below *Critical* | Warning sound and voltage every 10 seconds |
| Signal at or below *Low* or *Critical* | Signal alert every 10 seconds, in place of the RSSI alarms of the Telemetry page |

If you already made the same alerts with Special Functions, use only one of them.

## Radio battery

| Radio battery | Range shown | Radio battery low |
|---|---|---|
| **Default** (TX16S MK3, GX15 Max, GX15) | 7.0 to 8.6 V | 7.4 V |
| **Default** (TX16S MK2, MK1) | 6.7 to 8.3 V | 6.6 V |
| **Li-ion 2S** | 6.2 to 8.4 V | 6.8 V |
| **LiPo 2S** | 7.0 to 8.4 V | 7.2 V |

*Radio battery low* is the voltage of the low battery alarm of the radio. It is the same value as in **Radio Settings**, and you can change it here too.
