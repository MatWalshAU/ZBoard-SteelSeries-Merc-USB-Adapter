# Merc Adapter with LCD and Rotary Encoder (v1.2)

This is the **Teensy 4.1 LCD/encoder firmware** for the SteelSeries Merc USB compatibility adapter. It includes the verified keyboard translation features and adds menu-driven profile selection.

> **Compatibility note:** This firmware has been tested with an
> original Ideazon Merc keyboard (VID `0x1038`, PID `0x0210`).
> Compatibility with later SteelSeries-branded versions has not
> yet been verified. See the main project README for details.

## Features

- Regular keyboard passthrough, all 34 gaming-pad mappings, Num Lock keypad behaviour and media controls.
- Status and Details LCD tabs, plus a scrollable Profiles list.
- Rotary encoder navigation and a 15-second inactivity return to Status.
- Protected Default profile and compile-time custom profile definitions.
- Key remapping across Keyboard and Consumer Control HID collections, including modifier combinations.
- Startup Serial validation diagnostics and red highlighting for invalid profiles.

The supplied custom profiles **FPS Gaming**, **MMORPG**, **Strategy** and **Racing** have no overrides by default. They inherit Default behaviour until you edit `Profiles.h` and recompile.

## Build

Keep `Merc_Adapter_LCD_Encoder.ino` and all supplied `.h` and `.cpp` files together in this sketch folder. Open the `.ino` in Arduino IDE, select **Teensy 4.1**, **600 MHz** and **Serial + Keyboard + Mouse + Joystick**, then compile and upload.

This variant requires the DFRobot DFR0995 ST7789V3 LCD and Core Electronics CE09436 encoder, plus the Adafruit ST7735/ST7789, Adafruit GFX and Adafruit BusIO libraries.

See the [firmware README](../README.md) for wiring, installation, operation, tests and limitations.

## LCD Menu Walkthrough

The screenshots below show the v1.2 menu as operated with the rotary encoder. Click a screenshot for the full-size image.

### 1. Status and adapter information

| Status with Default active | Details |
|---|---|
| <a href="../../images/lcd_status_defaults.jpg"><img src="../../images/lcd_status_defaults.jpg" alt="Connected keyboard and Default profile on Status" width="220"></a> | <a href="../../images/lcd_details.jpg"><img src="../../images/lcd_details.jpg" alt="Details screen displaying Teensy 4.1 and firmware v1.2" width="220"></a> |

The Status tab shows the Merc connection, active profile and Num/Caps/Scroll indicators. Details shows adapter and firmware information.

### 2. Browse and activate profiles

| Profile list | FPS Gaming selected | Activate menu |
|---|---|---|
| <a href="../../images/lcd_profiles_defaults.jpg"><img src="../../images/lcd_profiles_defaults.jpg" alt="Profile list with Default active" width="220"></a> | <a href="../../images/lcd_profiles_scrolled.jpg"><img src="../../images/lcd_profiles_scrolled.jpg" alt="FPS Gaming selected with yellow highlight" width="220"></a> | <a href="../../images/lcd_profile_activate.jpg"><img src="../../images/lcd_profile_activate.jpg" alt="FPS Gaming activation action selected" width="220"></a> |

Rotate to select a profile and press the encoder to open its actions. Choose **Activate** to switch profiles. The yellow row is the current selection, not necessarily the active profile.

| FPS Gaming marked active | Back option | Updated Status |
|---|---|---|
| <a href="../../images/lcd_profile_active.jpg"><img src="../../images/lcd_profile_active.jpg" alt="FPS Gaming with active asterisk" width="220"></a> | <a href="../../images/lcd_profiles_back.jpg"><img src="../../images/lcd_profiles_back.jpg" alt="Back entry at end of scrollable profile list" width="220"></a> | <a href="../../images/lcd_status_fps.jpg"><img src="../../images/lcd_status_fps.jpg" alt="Status showing FPS Gaming active" width="220"></a> |

A green asterisk identifies the active profile. The list scrolls when there are more entries than fit on screen. Select **Back** to return to tab navigation. After about **15 seconds** without encoder input, the display returns to Status without changing the active profile.

### 3. Invalid profile feedback

<a href="../../images/lcd_profile_invalid.jpg"><img src="../../images/lcd_profile_invalid.jpg" alt="Invalid FPS Gaming profile shown with red background" width="220"></a>

An invalid profile appears with a **red background**, even when not selected. It cannot be activated. Startup Serial diagnostics report the validation failure. This screenshot deliberately demonstrates an invalid configuration; the release's supplied profiles are valid.

## Configure Profiles

Edit `Profiles.h` to define custom names and overrides. Default is protected, and unspecified keys inherit its mappings. Invalid profiles cannot be activated.

See the [profile format and HID mapping guide](../PROFILE_FORMAT.md) for syntax, all 34 source inputs, modifier masks and validation rules.

## License

See the repository [GPL-3.0 license](../../LICENSE).
